#!/usr/bin/env python3
"""bench/leaf_cabi/win64_unwind_live.py -- live Windows x64 unwind gate for Win64 leaf exports.

docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6 gates Win64 Tier-2 framed bailout leaves on the real Windows unwinder
(`RtlVirtualUnwind`) recovering the caller frame at every prologue and epilogue PC. This script is that gate.
It is an optional live runner: the build and the CI gates never need it, and its receipt is
bench/leaf_cabi/win64_unwind_results.json.

Subcommands:
  plan  <obj> <header.h> --out <spec.json> [--objdump <tool>]   any host with llvm-objdump or GNU objdump
        Reads the `.alienlf` leaf records of an `x86-64-pc-windows-msvc --lib` COFF object, decodes every
        `xa_lf_fast_<c-sym>` body, classifies its prologue, raw-argument saves, epilogues and bailout stub (reloads
        included), and writes a call spec whose arguments sweep each export's C prototype (edge integers, NULL /
        valid / wild pointers, position-distinct floats), marking calls whose inputs may legitimately fault. The
        prototypes come from the header the compiler emitted with the object (`--emit-header`): exactly one per leaf
        export, every type one the runner can marshal.
  run   <obj> <spec.json> --out <result.json> [--dll <dll> <text-rva-hex>] [--jmp-encoding e9|ff25|rexff25]
        64-bit Windows 10/11, Python 3 standard library only. The image is either the COFF object mapped in-process
        (imports resolved against the system DLLs, `.pdata` registered with RtlAddFunctionTable) or, with `--dll`, a
        DLL linked from the same object and loaded by the Windows loader (the object's `.text` at <text-rva-hex>;
        for example `lld-link /dll /noentry /nodefaultlib /machine:x64 x.obj kernel32.lib ws2_32.lib /export:...`
        with import libraries made by `llvm-lib /def:`, and the RVA read from its `/map`).
        `alien_lib_init` runs, then every planned call goes through a stub that loads sentinels into rbx/rbp/rsi/rdi/
        r12..r15, rewrites the return address and sets EFLAGS.TF, so a vectored handler single-steps every
        instruction of the frameless `c-sym` entry and the fast body. At EVERY executed PC it unwinds a copy of the
        live CONTEXT with the real RtlLookupFunctionEntry + RtlVirtualUnwind (frameless PCs: the documented leaf
        rule) and requires the caller's Rip, Rsp, the eight sentinels and unchanged xmm6..xmm15.
        On each fast return it checks the live registers (Rsp, sentinels, all 128 bits of xmm6..xmm15), the caller's
        shadow space and stack arguments, LastError (read from the TEB) and zero TlsGetValue calls (COFF mode counts
        them through an import thunk). On entry to `xa_lf_slow_<c-sym>` after a bailout it checks Rsp, the sentinels,
        every raw register argument back in its Win64 position, the shadow space, LastError and TlsGetValue, then
        returns a marker instead of running the slow path.
        Phase 2 re-enters every epilogue and bailout stub of every framed body from the live state just after the
        raw-argument saves (rsp is constant from there to every epilogue and each save slot holds its argument), so
        stubs and epilogues that no input reaches are single-stepped for real too.
        Phase 3 replays calls that faulted inside a framed fast body without the sentinel stub, so the OS dispatches
        the access violation through the leaf's `.pdata` to ctypes' own __try/__except and RtlUnwindEx unwinds the
        leaf frame; RtlVirtualUnwind from the exact faulting context is checked too. Divide/overflow faults, NULL-page
        accesses and any fault on a call not planned as possibly faulting are failures.
        Native parity runs last: every export for real (bailouts run the slow path on the Windows runtime) against a
        direct call of `xa_lf_slow_<c-sym>`, requiring equal return values and buffer bytes.
        `--jmp-encoding` re-encodes every bailout `jmp rel32` with enough fill after it as `FF 25` or `48 FF 25` (via a slot), to
        qualify the memory-indirect epilogue forms on the same build.
  check <spec.json> <result.json>                                 any host
        Requires: a result produced from this exact object and plan (digests); one traced result per planned
        call; zero failures; every decoded PC of every framed fast body unwound (executed, or probed from the live post-save state); per-input native parity for every eligible call
        and slow-path fault parity for every traced fault, with zero mismatches; exactly the scheduled structured-
        exception replays (the first three faulting inputs of each framed export), each reproducing its traced fault;
        in DLL mode a binding of every fast body's bytes and every fast and slow `.pdata`/`UNWIND_INFO` record to the
        object; and at least one re-encoded jump in an alternate-encoding mode with bailout jumps. Exit 0 on PASS.
  receipt <out.json> [--meta <meta.json>] ([--mode <name>] (<name> <spec.json> <result.json>)...)...   any host
        The same check over several objects, grouped by mode with per-mode totals and the `--meta` fields merged in
        (the layout of win64_unwind_results.json). A name starting with `!` is a negative control: it passes only
        when its own object ran with full coverage and the check reported failures (or, in DLL mode, a DLL binding
        mismatch).
  mutate <obj> <out.obj> <export> end+1|alloc+8                    any host
        Negative controls: `end+1` moves the fast record's EndAddress past the bailout jump target (the jump no
        longer leaves the function, so the unwinder must stop treating the stub as an epilogue); `alloc+8` grows its
        UWOP_ALLOC_SMALL or UWOP_ALLOC_LARGE by 8 bytes. A correct gate reports unwind failures on both.
"""
import json
import re
import struct
import subprocess
import sys

# ---------------------------------------------------------------------------------------------------------------
# COFF and `.alienlf` readers (shared)
# ---------------------------------------------------------------------------------------------------------------

def coff_sections(b):
    mach, nsec, _ts, symptr, nsym, optsz, _ch = struct.unpack_from('<HHIIIHH', b, 0)
    if mach != 0x8664:
        raise SystemExit('not an AMD64 COFF object')
    secs = []
    for i in range(nsec):
        o = 20 + optsz + 40 * i
        name = b[o:o + 8].rstrip(b'\0').decode()
        vsize, _va, rawsz, rawptr, relptr, _ln, nrel, _nln, ch = struct.unpack_from('<IIIIIIHHI', b, o + 8)
        secs.append(dict(name=name, vsize=vsize, rawsz=rawsz, rawptr=rawptr, relptr=relptr, nrel=nrel, ch=ch))
    return secs, symptr, nsym


def parse_alienlf(d):
    """`ALNLEAF1` payload: 16-byte header, 40-byte records, NUL-terminated name table (src/xa_be_leaf_meta.aln)."""
    if d[:8] != b'ALNLEAF1':
        raise SystemExit('bad .alienlf magic')
    _v, n = struct.unpack_from('<II', d, 8)
    sb = 16 + 40 * n
    out = []
    for i in range(n):
        f = struct.unpack_from('<10I', d, 16 + 40 * i)
        e = d.index(b'\0', sb + f[0])
        out.append(dict(name=d[sb + f[0]:e].decode(), tier=f[1], c_off=f[4], c_len=f[5], fast_off=f[6], fast_len=f[7],
                        slow_off=f[8], slow_len=f[9]))
    return out


def leaf_records(b):
    secs, _, _ = coff_sections(b)
    for s in secs:
        if s['name'] == '.alienlf':
            return parse_alienlf(b[s['rawptr']:s['rawptr'] + s['rawsz']])
    return []


def sha256(b):
    import hashlib
    return hashlib.sha256(b).hexdigest()


def plan_digest(spec):
    """Digest of a call spec (canonical JSON), recorded by `run` and required by `check`."""
    return sha256(json.dumps(spec, sort_keys=True, separators=(',', ':')).encode())

# ---------------------------------------------------------------------------------------------------------------
# plan
# ---------------------------------------------------------------------------------------------------------------

C_TYPES = {'int64_t': 'i64', 'uint64_t': 'u64', 'int32_t': 'i32', 'uint32_t': 'u32', 'int16_t': 'i16',
           'uint16_t': 'u16', 'int8_t': 'i8', 'uint8_t': 'u8', 'bool': 'bool', 'double': 'f64', 'float': 'f32',
           'void*': 'c-ptr', 'void': 'void'}


def strip_c_comments(txt):
    """C header text without `/* */` and `//` comments."""
    return re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', '', txt, flags=re.S))


def c_type(t, name):
    """Leaf type of one C prototype type (`int64_t`, `void *`, ...), refusing anything the runner cannot marshal."""
    k = re.sub(r'\s+', '', t)
    if k not in C_TYPES:
        raise SystemExit('plan: unsupported C type %r in the prototype of %s' % (t.strip(), name))
    return C_TYPES[k]


SIGNED = [0, 1, 7, -1, -3, 255, 256, 65535, 2**31 - 1, 2**31, -2**31, -2**31 - 1, 2**32, 2**60 - 1, -2**60, 2**60,
          2**62, 2**63 - 1, -2**63]
UNSIGNED = [0, 1, 7, 255, 256, 65535, 2**31, 2**32 - 1, 2**32, 2**60 - 1, 2**60, 2**63, 2**64 - 1]
FLOATS = [0.0, 1.5, -2.25, 1e300]


def arg_values(t):
    if t in ('f64', 'f32'):
        return [['f', v] for v in FLOATS]
    if t == 'c-ptr':
        return [['p', 0], ['p', 64], ['i', 0], ['p', -8]]
    if t.startswith('u'):
        return [['i', v] for v in UNSIGNED]
    return [['i', v] for v in SIGNED]


def arg_default(t, pos=0):
    # Floats differ by position, so a bailout that restores an f64 into the wrong register changes the result.
    return ['f', 1.5 + 0.25 * pos] if t in ('f64', 'f32') else (['p', 0] if t == 'c-ptr' else ['i', 7])


def export_calls(name, types, ret):
    rk = 'f' if ret in ('f64', 'f32') else 'i'
    out, seen = [], set()
    has_ptr = 'c-ptr' in types

    def add(args):
        k = json.dumps(args)
        if k not in seen:
            seen.add(k)
            # Inputs that may legitimately fault: a wild pointer, or an integer that can act as an offset outside the
            # 64 KiB buffer. Any fault on any other call is a failure.
            wild = has_ptr and (any(k == 'p' and v < 0 for k, v in args) or any(
                k == 'i' and (v < 0 or v >= 65528) for k, v in args))
            out.append(dict(export=name, args=args, ret=rk, types=types, ret_type=ret, may_fault=wild))
    add([arg_default(t, p) for p, t in enumerate(types)])
    for i, t in enumerate(types):
        for v in arg_values(t):
            a = [arg_default(u, p) for p, u in enumerate(types)]
            a[i] = v
            add(a)
    n = max([len(arg_values(t)) for t in types] + [1])
    for k in range(n):
        add([arg_values(t)[(k + p) % len(arg_values(t))] for p, t in enumerate(types)])
    return out


def decode(objdump, obj, lo, hi):
    out = subprocess.run([objdump, '-d', '--no-show-raw-insn', '--start-address=%d' % lo, '--stop-address=%d' % hi,
                          '-j', '.text', obj], capture_output=True, text=True, check=True).stdout
    res = []
    for ln in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+(.*)$', ln)
        if m:
            txt = re.sub(r'\s*#.*$', '', m.group(2)).strip()  # drop comments such as `# imm = 0x288`
            res.append((int(m.group(1), 16), norm_insn(re.sub(r'\s+', ' ', txt))))
    return res


def is_push(t): return t.startswith('push')
def is_pop(t): return re.fullmatch(r'pop[q]? %r\w+', t) is not None  # a 64-bit register pop only
def is_add_rsp(t): return re.match(r'add[q]? \$0x[0-9a-f]+,\s*%rsp$', t) is not None
def is_sub_rsp(t): return re.match(r'sub[q]? \$0x[0-9a-f]+,\s*%rsp$', t) is not None
def is_mov_rbp(t): return re.match(r'mov[q]? %rsp,\s*%rbp$', t) is not None
PREFIXES = ('rep', 'repe', 'repz', 'repne', 'repnz', 'bnd', 'notrack', 'lock', 'data16', 'data32', 'addr16', 'addr32',
            'cs', 'ds', 'es', 'fs', 'gs', 'ss', 'xacquire', 'xrelease')


def norm_insn(t):
    """Instruction text without legacy prefixes (`rep ret`, `bnd jmp`, ...)."""
    w = t.split(' ')
    while w and (w[0] in PREFIXES or re.fullmatch(r'rex(\.[WRXB]+)?|\{\w+\}', w[0])):
        w = w[1:]
    return ' '.join(w)


def is_term(t): return t.startswith('ret') or t.startswith('jmp')
STACK_MN = ('push', 'pop', 'pushf', 'popf', 'call', 'lcall', 'ljmp', 'enter', 'leave', 'ret', 'lret', 'iret', 'syscall',
            'sysenter', 'int', 'int3', 'into')
def is_rbp_store(t): return re.match(r'mov(q|sd)? %\w+,\s*-0x[0-9a-f]+\(%rbp\)$', t) is not None
def is_rbp_load(t): return re.match(r'mov(q|sd)? -0x[0-9a-f]+\(%rbp\),\s*%\w+$', t) is not None


def classify_fast(ins, fast_off):
    """Prologue / epilogue PCs (offsets from fast_off) of a framed fast body, or None for a frameless one."""
    if not ins or not (is_push(ins[0][1]) and '%rbp' in ins[0][1]):
        return None
    pro, epi, starts = [], [], []
    i = 0
    while i < len(ins) and (is_push(ins[i][1]) or is_mov_rbp(ins[i][1]) or is_sub_rsp(ins[i][1])):
        pro.append(ins[i][0] - fast_off)
        i += 1
    if i >= len(ins):
        raise SystemExit('fast body at %#x is all prologue' % fast_off)
    pro_end = ins[i][0] - fast_off
    # Tier-2 raw-argument saves (`mov %reg, -d(%rbp)` / `movsd %xmm, -d(%rbp)`) directly after the prologue; the first
    # PC after them is the re-entry source, where every save slot already holds its raw argument.
    q = i
    while q < len(ins) and is_rbp_store(ins[q][1]):
        q += 1
    src = ins[q][0] - fast_off if q < len(ins) else pro_end
    stub = []
    for j, (a, t) in enumerate(ins):
        if not is_term(t):
            continue
        k = j
        while k > 0 and is_pop(ins[k - 1][1]):
            k -= 1
        if k > 0 and is_add_rsp(ins[k - 1][1]):
            k -= 1
        if t.startswith('jmp'):
            tm = re.match(r'jmp[q]? (?:0x)?([0-9a-f]+)\b', t)
            if not tm:
                raise SystemExit('fast body at %#x has an indirect jump at +%#x (%s)' % (fast_off, a - fast_off, t))
            tgt = int(tm.group(1), 16)
            if ins[0][0] <= tgt <= ins[-1][0]:
                continue  # an intra-body jump, not an epilogue
            if k == j:
                raise SystemExit('fast body at %#x leaves through a jump with no epilogue at +%#x' % (fast_off, a - fast_off))
        elif k == j or not is_pop(ins[j - 1][1]):
            raise SystemExit('fast body at %#x returns with no epilogue at +%#x' % (fast_off, a - fast_off))
        pops = [t2.split(' ')[1] for _, t2 in ins[k:j] if is_pop(t2)]
        pushes = [t2.split(' ')[1] for _, t2 in ins[:i] if is_push(t2)]
        if pops != list(reversed(pushes)):
            raise SystemExit('fast body at %#x: epilogue at +%#x pops %s, not the prologue pushes %s reversed'
                             % (fast_off, ins[k][0] - fast_off, pops, pushes))
        run = [x - fast_off for x, _ in ins[k:j + 1]]
        epi += run
        k2 = k
        if t.startswith('jmp'):  # the bailout stub: raw-argument reloads from the save slots precede its epilogue
            while k2 > 0 and is_rbp_load(ins[k2 - 1][1]):
                k2 -= 1
            stub += [x - fast_off for x, _ in ins[k2:k]]
        starts.append(ins[k2][0] - fast_off)
    # Re-entry and probing rely on rsp being constant between the raw-argument saves and every epilogue: no other
    # instruction of the body may write rsp, push, pop or call.
    special = set(pro) | set(epi) | set(stub)
    for a, t in ins[q:]:
        mn = t.split(' ')[0]
        base_mn = mn[:-1] if mn[-1:] in ('q', 'l', 'w') and mn[:-1] in STACK_MN else mn
        if (a - fast_off) not in special and (re.search(r'%(rsp|esp|sp|spl)\b', t) or base_mn in STACK_MN):
            raise SystemExit('fast body at %#x moves rsp in its body at +%#x (%s)' % (fast_off, a - fast_off, t))
    return dict(pro=pro, pro_end=pro_end, reentry_src=src, epi=sorted(set(epi)), stub=sorted(set(stub)),
                epi_starts=sorted(set(starts)))


def cmd_plan(argv):
    objdump = 'llvm-objdump'
    if '--objdump' in argv:
        i = argv.index('--objdump'); objdump = argv[i + 1]; del argv[i:i + 2]
    i = argv.index('--out'); outp = argv[i + 1]; del argv[i:i + 2]
    obj, hdrp = argv[0], argv[1]
    b = open(obj, 'rb').read()
    recs = {r['name']: r for r in leaf_records(b)}
    exports = {}
    for name, r in recs.items():
        if r['tier'] == 0:
            continue
        ins = decode(objdump, obj, r['fast_off'], r['fast_off'] + r['fast_len'])
        c = classify_fast(ins, r['fast_off'])
        bail = []  # (offset, bytes of fill after it inside the fast range) of each `jmp xa_lf_slow_<c-sym>`
        for k, (a, t) in enumerate(ins):
            m = re.match(r'jmp[q]? (?:0x)?([0-9a-f]+)', t)
            if m and int(m.group(1), 16) == r['slow_off']:
                nxt = ins[k + 1][0] if k + 1 < len(ins) else r['fast_off'] + r['fast_len']
                bail.append([a - r['fast_off'], r['slow_off'] - nxt])
        exports[name] = dict(tier=r['tier'], framed=c is not None, all_pcs=[a - r['fast_off'] for a, _ in ins],
                             bail_jmps=bail, **(c or {}))
    # Signatures come from the compiler itself: the C header it emitted for this object (`--emit-header`), so the
    # planner never re-parses Alien source.
    hdr_raw = open(hdrp, 'rb').read()
    hdr = hdr_raw.decode()
    calls, seen_sig = [], {}
    for line in strip_c_comments(hdr).splitlines():
        m = re.match(r'\s*([A-Za-z_][A-Za-z0-9_ ]*?\s*\**)\s*([A-Za-z_][A-Za-z0-9_]*)\s*\(([^()]*)\)\s*;\s*$', line)
        if not m or m.group(2) not in exports:
            continue
        name = m.group(2)
        ret = c_type(m.group(1), name)
        params = [] if m.group(3).strip() in ('', 'void') else [c_type(re.sub(r'\s*[A-Za-z_][A-Za-z0-9_]*\s*$', '', p), name)
                                                                for p in m.group(3).split(',')]
        seen_sig[name] = seen_sig.get(name, 0) + 1
        calls += export_calls(name, params, ret)
    dup = sorted(n for n, k in seen_sig.items() if k != 1)
    if dup:
        raise SystemExit('plan: more than one prototype in the header for: ' + ', '.join(dup))
    untested = sorted(set(exports) - {c['export'] for c in calls})
    if untested:  # every selected leaf export must have a resolved signature and calls
        raise SystemExit('plan: no header prototype for leaf exports: ' + ', '.join(untested))
    json.dump(dict(object_sha256=sha256(b), header_sha256=sha256(hdr_raw), exports=exports, calls=calls),
              open(outp, 'w'))
    print('plan: %d leaf exports (%d framed), %d calls' % (len(exports), sum(e['framed'] for e in exports.values()),
                                                            len(calls)))

# ---------------------------------------------------------------------------------------------------------------
# check
# ---------------------------------------------------------------------------------------------------------------

def check_one(spec, res, quiet=False):
    ok = res.get('object_sha256') == spec['object_sha256'] and res.get('plan_sha256') == plan_digest(spec)
    if not ok and not quiet:
        print('[FAIL] result was produced for a different object or plan')
    vis, fails, calls = {}, [], 0
    for r in res['results']:
        if 'skipped' in r:
            continue
        calls += 1
        fails += [(r['export'], f) for f in r['fails']]
        vis.setdefault(r['export'], set()).update(r['visited_fast'])
    tier2 = framed = pe_pcs = 0
    covered = True
    for name, e in sorted(spec['exports'].items()):
        if not e['framed']:
            continue
        framed += 1
        tier2 += e['tier'] == 2
        need = set(e['pro']) | set(e['epi']) | set(e.get('stub', [])) | set(e.get('all_pcs', []))
        pe_pcs += len(need)
        miss = sorted(need - vis.get(name, set()))
        if miss:
            covered = False
            if not quiet:
                print('[FAIL] %s: PCs never unwound: %s' % (name, ', '.join('+%#x' % m for m in miss)))
    if not quiet:
        for name, f in fails[:20]:
            print('[FAIL] %s: %s' % (name, f))
    par = res.get('parity', {})
    if par.get('mismatches'):
        if not quiet:
            for m in par['mismatches'][:10]:
                print('[FAIL] native parity %s %s: export %s vs xa_lf_slow %s' % (m['export'], m['args'], m['full'], m['slow']))
    traced = [r for r in res['results'] if not r.get('dispatch') and not r.get('redirect') and 'args' in r]
    # Every planned call has exactly one traced result (the same multiset of export and arguments).
    key = lambda r: (r['export'], json.dumps(r['args']))
    from collections import Counter
    calls_ok = (Counter(key(c) for c in spec['calls']) == Counter(key(r) for r in traced)
                and not any('skipped' in r for r in traced))
    if not calls_ok and not quiet:
        print('[FAIL] traced results do not match the planned calls one to one')
    # Parity evidence per input: every eligible traced call was compared, every traced fault was re-run on the slow path.
    elig = Counter(key(r) for r in traced if 'skipped' not in r and not r.get('fault')
                   and not any(k == 'p' and v < 0 for k, v in r['args']))
    faulted = Counter(key(r) for r in traced if r.get('fault'))
    par_ok = (isinstance(par.get('mismatches'), list)
              and Counter(tuple(x[:2]) for x in par.get('inputs', [])) == elig
              and Counter(tuple(x) for x in par.get('fault_inputs', [])) == faulted)
    if not par_ok and not quiet:
        print('[FAIL] parity evidence does not cover every eligible input and every traced fault')
    # Structured-exception replays: exactly the first three faulting inputs of each framed export, in traced order, each
    # dispatched and reproducing the original traced row's fault.
    sched, cnt = {}, {}
    for r in traced:
        if r.get('fault') and 'fast+' in str(r['fault']) and spec['exports'].get(r['export'], {}).get('framed'):
            if cnt.get(r['export'], 0) < 3:
                cnt[r['export']] = cnt.get(r['export'], 0) + 1
                sched[key(r)] = r['fault']
    rows = [r for r in res['results'] if r.get('dispatch')]
    good = [r for r in rows if key(r) in sched and r.get('dispatched') and r.get('fault') == sched[key(r)]
            and not r.get('fails')]
    seh_ok = len(rows) == len(sched) and len(good) == len(sched) and len({key(r) for r in good}) == len(sched)
    seh = dict(calls=len(rows), dispatched=len(good), expected=len(sched),
               faulting_inputs=sum(1 for r in traced if r.get('fault') and 'fast+' in str(r['fault'])
                                   and spec['exports'].get(r['export'], {}).get('framed')))
    if not seh_ok and not quiet:
        print('[FAIL] SEH dispatch: %d of %d scheduled replays valid' % (len(good), len(sched)))
    jenc = res.get('jmp_encoding', {})
    nbail = sum(len(e.get('bail_jmps', [])) for e in spec['exports'].values())
    jok = jenc.get('encoding', 'e9') == 'e9' or nbail == 0 or jenc.get('patched', 0) > 0
    if not jok and not quiet:
        print('[FAIL] --jmp-encoding %s patched no bailout jump' % jenc.get('encoding'))
    dllb = res.get('dll')
    image = str(res.get('image', ''))
    is_dll = image.startswith('linked DLL')
    want_records = sum(1 for e in spec['exports'].values() if e['tier'] > 0) + sum(
        1 for e in spec['exports'].values() if e['framed'])
    dok = image.startswith(('linked DLL', 'COFF object')) and (
        (dllb is None and not is_dll) or (is_dll and dllb is not None and dllb.get('mismatches') == []
                                          and dllb.get('sha256') and dllb.get('records_compared') == want_records))
    if not dok and not quiet:
        print('[FAIL] DLL does not match the planned object: %s' % (dllb or {}).get('mismatches'))
    ok = (ok and covered and not fails and not par.get('mismatches') and len(par.get('inputs', [])) > 0
          and calls_ok and par_ok and seh_ok and jok and dok)
    natural = {r['export'] for r in res['results'] if r.get('from_fast') and not r.get('redirect')}
    t2 = [n for n, e in spec['exports'].items() if e['framed'] and e['tier'] == 2]
    unwound = sum(len(r.get('visited_fast', [])) + len(r.get('visited_c', [])) for r in res['results'])
    return ok, dict(os=res.get('os'), object_sha256=spec['object_sha256'],
                    object_sha256_matches=res.get('object_sha256') == spec['object_sha256'],
                    plan_sha256_matches=res.get('plan_sha256') == plan_digest(spec), calls=calls,
                    framed_fast_bodies=framed,
                    tier2_framed_fast_bodies=tier2, required_pcs=pe_pcs, unwound_pcs_per_call_sum=unwound,
                    failures=len(fails), pc_coverage='full' if covered else 'incomplete',
                    native_parity_calls=len(par.get('inputs', [])), native_parity_mismatches=len(par.get('mismatches') or []),
                    native_parity_both_faulted=sum(1 for x in par.get('inputs', []) if len(x) > 2 and x[2]), fault_parity_calls=len(par.get('fault_inputs', [])),
                    image=res.get('image'), dll=dllb,
                    tls_get_value_counted=res.get('tls_counted', False),
                    tier2_bailouts_natural=len([n for n in t2 if n in natural]),
                    tier2_bailouts_reentry_only=sorted(n for n in t2 if n not in natural),
                    seh_dispatch_calls=seh['calls'], seh_dispatched=seh['dispatched'],
                    seh_faulting_inputs=seh['faulting_inputs'],
                    fast_returns_checked=sum(1 for r in res['results'] if r.get('returned')),
                    jmp_encoding=res.get('jmp_encoding', {}).get('encoding', 'e9'),
                    bail_jmps_reencoded=jenc.get('patched', 0), bail_jmps_not_reencoded=jenc.get('skipped', []))


def cmd_check(argv):
    ok, sm = check_one(json.load(open(argv[0])), json.load(open(argv[1])))
    print('%s %s: %d calls, %d framed fast bodies (%d Tier 2), failures %d, PC coverage %s, native parity %d/%d, '
          'SEH %d/%d, jmp %s (%d re-encoded, %d not)' % (
              '[PASS]' if ok else '[FAIL]', sm['os'], sm['calls'], sm['framed_fast_bodies'], sm['tier2_framed_fast_bodies'],
              sm['failures'], sm['pc_coverage'],
              sm['native_parity_calls'] - sm['native_parity_mismatches'], sm['native_parity_calls'],
              sm['seh_dispatched'], sm['seh_dispatch_calls'], sm['jmp_encoding'], sm['bail_jmps_reencoded'],
              len(sm['bail_jmps_not_reencoded'])))
    return 0 if ok else 1


def cmd_receipt(argv):
    """receipt <out.json> [--meta <meta.json>] [--mode <name>] (<name> <spec> <result>)... [--mode <name> ...]:
    one JSON receipt over several checked objects, grouped by mode, with per-mode totals; `meta.json` (host, compiler,
    flags, control descriptions) is merged in. A name starting with `!` is a negative control."""
    outp, rest = argv[0], argv[1:]
    meta = {}
    if '--meta' in rest:
        i = rest.index('--meta'); meta = json.load(open(rest[i + 1])); del rest[i:i + 2]
    modes, cur, k = {}, 'default', 0
    while k < len(rest):
        if rest[k] == '--mode':
            cur = rest[k + 1]; k += 2
            if cur not in ('e9', 'ff25', 'rexff25', 'dll'):
                raise SystemExit('receipt: unknown mode ' + cur)
            modes.setdefault(cur, {})
            continue
        if cur == 'default':
            raise SystemExit('receipt: name a --mode (e9, ff25, rexff25 or dll) before the first object')
        if rest[k].lstrip('!') in modes.get(cur, {}):
            raise SystemExit('receipt: duplicate object %s in mode %s' % (rest[k].lstrip('!'), cur))
        res = json.load(open(rest[k + 2]))
        ok, sm = check_one(json.load(open(rest[k + 1])), res, quiet=True)
        # A result counts only under the mode it really ran in (image kind and bailout jump encoding).
        want_mode = {'e9': ('COFF object', 'e9'), 'ff25': ('COFF object', 'ff25'), 'rexff25': ('COFF object', 'rexff25'),
                     'dll': ('linked DLL', 'e9')}.get(cur)
        if want_mode and not (str(res.get('image', '')).startswith(want_mode[0])
                              and res.get('jmp_encoding', {}).get('encoding') == want_mode[1]):
            ok = False
            sm['mode_mismatch'] = True
        neg = rest[k].startswith('!')
        sm['negative_control'] = neg
        # A negative control passes only when its own object ran with full coverage and the gate reported failures.
        # (In DLL mode a DLL linked from a different object, rejected by the binding, also counts.)
        sm['pass'] = ((sm['failures'] > 0 or bool((sm.get('dll') or {}).get('mismatches'))) and sm['object_sha256_matches']
                      and sm['plan_sha256_matches']
                      and sm['pc_coverage'] == 'full' and not sm.get('mode_mismatch')) if neg else ok
        modes.setdefault(cur, {})[rest[k].lstrip('!')] = sm
        k += 3
    keys = ['calls', 'framed_fast_bodies', 'tier2_framed_fast_bodies', 'required_pcs', 'failures', 'native_parity_calls',
            'native_parity_mismatches', 'native_parity_both_faulted', 'fault_parity_calls', 'seh_dispatch_calls',
            'seh_dispatched', 'seh_faulting_inputs', 'fast_returns_checked', 'tier2_bailouts_natural',
            'bail_jmps_reencoded']
    out = dict(meta)
    out['modes'], out['totals'] = {}, {}
    for m, objs in modes.items():
        pos = [v for v in objs.values() if not v['negative_control']]
        t = {kk: sum(v.get(kk, 0) for v in pos) for kk in keys}
        t['objects'] = len(pos)
        t['tier2_bailouts_reentry_only'] = sorted(sum((v['tier2_bailouts_reentry_only'] for v in pos), []))
        t['bail_jmps_not_reencoded'] = sum(len(v['bail_jmps_not_reencoded']) for v in pos)
        t['negative_controls_rejected'] = sum(1 for v in objs.values() if v['negative_control'] and v['pass'])
        out['modes'][m] = dict(objects=objs, all_pass=all(v['pass'] for v in objs.values()))
        out['totals'][m] = t
    if not modes or any(not [v for v in objs.values() if not v['negative_control']] for objs in modes.values()):
        raise SystemExit('receipt: no results (every --mode needs at least one positive object)')
    out['all_pass'] = all(m['all_pass'] for m in out['modes'].values())
    json.dump(out, open(outp, 'w'), indent=1, sort_keys=True)
    open(outp, 'a').write('\n')
    print('receipt: %s, all_pass=%s' % (', '.join('%s %d objects' % (m, len(o['objects'])) for m, o in out['modes'].items()),
                                       out['all_pass']))
    return 0 if out['all_pass'] else 1

# ---------------------------------------------------------------------------------------------------------------
# mutate
# ---------------------------------------------------------------------------------------------------------------

def cmd_mutate(argv):
    src, dst, name, mode = argv[:4]
    b = bytearray(open(src, 'rb').read())
    secs, _, _ = coff_sections(bytes(b))
    rec = [r for r in leaf_records(bytes(b)) if r['name'] == name][0]
    pd = [s for s in secs if s['name'] == '.pdata'][0]
    xd = [s for s in secs if s['name'] == '.xdata'][0]
    hit = None
    for i in range(pd['rawsz'] // 12):
        o = pd['rawptr'] + 12 * i
        beg, end, unw = struct.unpack_from('<III', b, o)  # ADDR32NB addends: section offsets
        if beg == rec['fast_off']:
            hit = (o, end, unw)
    if hit is None:
        raise SystemExit('no .pdata entry for the fast body of ' + name)
    o, end, unw = hit
    if mode == 'end+1':
        struct.pack_into('<I', b, o + 4, end + 1)
    elif mode == 'alloc+8':
        u = xd['rawptr'] + unw
        k, n, done = 0, b[u + 2], False
        while k < n and not done:
            op = b[u + 4 + 2 * k + 1]
            code, info = op & 15, op >> 4
            if code == 2 and info < 15:  # UWOP_ALLOC_SMALL: size = 8 * info + 8
                b[u + 4 + 2 * k + 1] = 2 | ((info + 1) << 4)
                done = True
            elif code == 1 and info == 0:  # UWOP_ALLOC_LARGE: size / 8 in the next slot
                v = struct.unpack_from('<H', b, u + 4 + 2 * (k + 1))[0]
                struct.pack_into('<H', b, u + 4 + 2 * (k + 1), v + 1)
                done = True
            # slot widths: ALLOC_LARGE 2 or 3, SAVE_NONVOL 2, SAVE_NONVOL_FAR 3, SAVE_XMM128 2, SAVE_XMM128_FAR 3
            k += {1: 2 if info == 0 else 3, 4: 2, 5: 3, 8: 2, 9: 3}.get(code, 1)
        if not done:
            raise SystemExit('no growable UWOP_ALLOC_SMALL / UWOP_ALLOC_LARGE in the fast UNWIND_INFO')
    else:
        raise SystemExit('unknown mutation ' + mode)
    open(dst, 'wb').write(bytes(b))
    print('mutated %s: %s' % (name, mode))

# ---------------------------------------------------------------------------------------------------------------
# run (Windows only)
# ---------------------------------------------------------------------------------------------------------------

def cmd_run(argv):
    import ctypes
    from ctypes import wintypes
    if ctypes.sizeof(ctypes.c_void_p) != 8 or sys.platform != 'win32':
        raise SystemExit('run: needs 64-bit Windows')
    i = argv.index('--out'); outp = argv[i + 1]; del argv[i:i + 2]
    jenc, dll, text_rva = 'e9', None, 0
    if '--dll' in argv:
        i = argv.index('--dll'); dll = argv[i + 1]; text_rva = int(argv[i + 2], 16); del argv[i:i + 3]
        import os
        dll = os.path.abspath(dll)
        if '--jmp-encoding' in argv:
            raise SystemExit('--jmp-encoding patches code in place and needs the in-process COFF loader, not --dll')
    if '--jmp-encoding' in argv:
        i = argv.index('--jmp-encoding'); jenc = argv[i + 1]; del argv[i:i + 2]
        if jenc not in ('e9', 'ff25', 'rexff25'):
            raise SystemExit('unknown --jmp-encoding ' + jenc)
    obj, specp = argv[0], argv[1]
    k32 = ctypes.WinDLL('kernel32', use_last_error=True)
    ntdll = ctypes.WinDLL('ntdll')
    k32.VirtualAlloc.restype = ctypes.c_void_p
    k32.VirtualAlloc.argtypes = [ctypes.c_void_p, ctypes.c_size_t, wintypes.DWORD, wintypes.DWORD]
    k32.LoadLibraryW.restype = ctypes.c_void_p
    k32.LoadLibraryW.argtypes = [wintypes.LPCWSTR]
    k32.GetProcAddress.restype = ctypes.c_void_p
    k32.GetProcAddress.argtypes = [ctypes.c_void_p, ctypes.c_char_p]
    ntdll.RtlAddFunctionTable.restype = ctypes.c_ubyte
    ntdll.RtlAddFunctionTable.argtypes = [ctypes.c_void_p, wintypes.DWORD, ctypes.c_uint64]
    ntdll.RtlLookupFunctionEntry.restype = ctypes.c_void_p
    ntdll.RtlLookupFunctionEntry.argtypes = [ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64), ctypes.c_void_p]
    ntdll.RtlVirtualUnwind.restype = ctypes.c_void_p
    ntdll.RtlVirtualUnwind.argtypes = [wintypes.DWORD, ctypes.c_uint64, ctypes.c_uint64, ctypes.c_void_p,
                                       ctypes.c_void_p, ctypes.POINTER(ctypes.c_void_p),
                                       ctypes.POINTER(ctypes.c_uint64), ctypes.c_void_p]
    VEH = ctypes.WINFUNCTYPE(ctypes.c_long, ctypes.c_void_p)
    # TEB of this thread (ThreadBasicInformation.TebBaseAddress); TEB+0x68 is LastErrorValue on x64.
    k32.GetCurrentThread.restype = ctypes.c_void_p
    tbi = ctypes.create_string_buffer(48)
    ntdll.NtQueryInformationThread.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p]
    if ntdll.NtQueryInformationThread(k32.GetCurrentThread(), 0, tbi, 48, None) != 0:
        raise SystemExit('NtQueryInformationThread failed')
    last_error = struct.unpack_from('<Q', tbi.raw, 8)[0] + 0x68
    LE_SENT = 0x1234ABCD
    k32.AddVectoredExceptionHandler.restype = ctypes.c_void_p
    k32.AddVectoredExceptionHandler.argtypes = [wintypes.ULONG, VEH]

    # x64 CONTEXT layout
    CTX_SIZE, OFF_EFLAGS, XMM6 = 1232, 68, 256 + 160 + 96
    REG = {'rax': 120, 'rcx': 128, 'rdx': 136, 'rbx': 144, 'rsp': 152, 'rbp': 160, 'rsi': 168, 'rdi': 176,
           'r8': 184, 'r9': 192, 'r12': 216, 'r13': 224, 'r14': 232, 'r15': 240, 'rip': 248}
    NUM = {'rax': 0, 'rbx': 3, 'rsp': 4, 'rbp': 5, 'rsi': 6, 'rdi': 7, 'r12': 12, 'r13': 13, 'r14': 14, 'r15': 15}
    NONVOL = ['rbx', 'rbp', 'rsi', 'rdi', 'r12', 'r13', 'r14', 'r15']
    SENT = {r: 0x5E000000000000A0 + 0x0101010101 * (k + 1) for k, r in enumerate(NONVOL)}

    def rd64(a): return ctypes.c_uint64.from_address(a).value
    def wr64(a, v): ctypes.c_uint64.from_address(a).value = v & 0xFFFFFFFFFFFFFFFF
    def creg(c, r): return rd64(c + REG[r])
    def cset(c, r, v): wr64(c + REG[r], v)
    def u32(a): return ctypes.c_uint32.from_address(a)

    # --- load the object -------------------------------------------------------------------------------------
    b = open(obj, 'rb').read()
    spec = json.load(open(specp))
    if spec['object_sha256'] != sha256(b):
        raise SystemExit('spec was planned for a different object')
    def load_coff_image():
        """Map the COFF object ourselves: sections, imports against the system DLLs, relocations, .pdata."""
        secs, symptr, nsym = coff_sections(b)
        strtab = symptr + 18 * nsym
        syms, k = [], 0
        while k < nsym:
            o = symptr + 18 * k
            if b[o:o + 4] == b'\0\0\0\0':
                so = struct.unpack_from('<I', b, o + 4)[0]
                nm = b[strtab + so:b.index(b'\0', strtab + so)].decode()
            else:
                nm = b[o:o + 8].rstrip(b'\0').decode()
            value, sec, _typ, cls, naux = struct.unpack_from('<IhHBB', b, o + 8)
            syms.append(dict(name=nm, value=value, sec=sec, cls=cls))
            syms += [None] * naux
            k += 1 + naux
        rva, lay = 0x1000, {}
        for si, s in enumerate(secs):
            if s['name'].startswith('.debug') or s['name'] == '.alienlf':
                continue
            lay[si] = rva
            rva = (rva + max(s['rawsz'], s['vsize'], 16) + 0xFFF) & ~0xFFF
        thunk_rva, stub_rva = rva, rva + 0x4000
        total = stub_rva + 0x2000
        base = k32.VirtualAlloc(None, total, 0x3000, 0x40)
        if not base:
            raise SystemExit('VirtualAlloc failed')
        ctypes.memset(base, 0, total)
        sb = base + stub_rva
        for si, r in lay.items():
            s = secs[si]
            if s['rawptr'] and s['rawsz']:
                ctypes.memmove(base + r, b[s['rawptr']:s['rawptr'] + s['rawsz']], s['rawsz'])
        trap = sb + 0x1F00
        ctypes.c_uint8.from_address(trap).value = 0xCC
        mods = [k32.LoadLibraryW(d) for d in ('kernel32', 'kernelbase', 'ntdll', 'bcrypt', 'ws2_32', 'advapi32')]
        unresolved, nthunk, saddr = [], [0], {}
        tls_count = sb + 0x1E00  # u64 counter of TlsGetValue calls made by the object

        def tls_counter(fn):  # lock inc qword [rip+count]; mov r11, fn; jmp r11
            at = sb + 0x1D00
            code = b'\xf0\x48\xff\x05' + struct.pack('<i', tls_count - (at + 8)) + b'\x49\xbb' + struct.pack('<Q', fn) + b'\x41\xff\xe3'
            ctypes.memmove(at, code, len(code))
            return at

        def resolve(nm):
            raw = nm[6:] if nm.startswith('__imp_') else nm
            for m in mods:
                a = k32.GetProcAddress(m, raw.encode()) if m else None
                if a:
                    return a
            unresolved.append(nm)  # a host-provided symbol: a leaf never reaches it (int3 if anything does)
            return trap
        for idx, s in enumerate(syms):
            if s is None:
                continue
            if s['sec'] > 0 and (s['sec'] - 1) in lay:
                saddr[idx] = base + lay[s['sec'] - 1] + s['value']
            elif s['sec'] == 0 and s['cls'] == 2:
                fn = resolve(s['name'])
                if s['name'] in ('TlsGetValue', '__imp_TlsGetValue'):
                    fn = tls_counter(fn)
                slot = base + thunk_rva + 16 * nthunk[0]
                nthunk[0] += 1
                if s['name'].startswith('__imp_'):
                    wr64(slot, fn)
                else:  # mov r11, imm64; jmp r11
                    ctypes.memmove(slot, b'\x49\xbb' + struct.pack('<Q', fn) + b'\x41\xff\xe3', 13)
                saddr[idx] = slot
        for si, r in lay.items():
            s = secs[si]
            for q in range(s['nrel']):
                va, symi, typ = struct.unpack_from('<IIH', b, s['relptr'] + 10 * q)
                p, tgt = base + r + va, saddr[symi]
                if typ == 1:  # ADDR64
                    wr64(p, tgt + rd64(p))
                elif typ == 3:  # ADDR32NB
                    u32(p).value = (tgt - base + u32(p).value) & 0xFFFFFFFF
                elif 4 <= typ <= 9:  # REL32, REL32_1..5
                    d = tgt + ctypes.c_int32.from_address(p).value - (p + 4 + (typ - 4))
                    if not -2**31 <= d < 2**31:
                        raise SystemExit('REL32 out of range')
                    ctypes.c_int32.from_address(p).value = d
                else:
                    raise SystemExit('unsupported COFF relocation type %d' % typ)
        text = [base + lay[si] for si in lay if secs[si]['name'] == '.text'][0]
        named = {}
        for idx, s in enumerate(syms):
            if s is not None and idx in saddr:
                named.setdefault(s['name'], saddr[idx])
        pdata = [si for si in lay if secs[si]['name'] == '.pdata']
        npdata = 0
        if pdata:
            npdata = secs[pdata[0]]['rawsz'] // 12
            if not ntdll.RtlAddFunctionTable(base + lay[pdata[0]], npdata, base):
                raise SystemExit('RtlAddFunctionTable failed')
        return base, text, named, npdata, sb, tls_count, unresolved

    def load_linked_dll():
        """Load a PE DLL linked from the same object with the real Windows loader (ASLR base relocation, loader-
        registered .pdata); the object's .text sits at text_rva."""
        base = k32.LoadLibraryW(dll)
        if not base:
            raise SystemExit('LoadLibraryW failed for ' + dll)
        text = base + text_rva
        named = {}
        for r in leaf_records(b):
            named['xa_lf_slow_' + r['name']] = text + r['slow_off']
        for nm in list(spec['exports']) + ['alien_lib_init']:
            a = k32.GetProcAddress(base, nm.encode())
            if a:
                named[nm] = a
            elif nm != 'alien_lib_init':
                raise SystemExit('DLL does not export ' + nm)
        # Bind the DLL to the planned object: every fast body's bytes (outside COFF relocation fields) must equal the
        # object's, and the loader's .pdata must hold a record starting at every framed fast body.
        secs2, _, _ = coff_sections(b)
        tx = [x for x in secs2 if x['name'] == '.text'][0]
        relpos = set()
        for q in range(tx['nrel']):
            va = struct.unpack_from('<I', b, tx['relptr'] + 10 * q)[0]
            relpos.update(range(va, va + 4))
        pd = [x for x in secs2 if x['name'] == '.pdata']
        xd = [x for x in secs2 if x['name'] == '.xdata']
        objrec = {}
        if pd and xd:
            for q in range(pd[0]['rawsz'] // 12):
                beg, end, unw = struct.unpack_from('<III', b, pd[0]['rawptr'] + 12 * q)  # ADDR32NB section offsets
                n = b[xd[0]['rawptr'] + unw + 2]
                ln = 4 + 2 * (n + (n & 1))
                objrec[beg] = (end, b[xd[0]['rawptr'] + unw:xd[0]['rawptr'] + unw + ln])

        def same_record(off, what, name):
            ib = ctypes.c_uint64(0)
            fe = ntdll.RtlLookupFunctionEntry(text + off, ctypes.byref(ib), None)
            if not fe or u32(fe).value + ib.value != text + off:
                dllbind['mismatches'].append([name, 'no loader .pdata record at ' + what])
                return
            want = objrec.get(off)
            end = u32(fe + 4).value + ib.value - text
            uw = ctypes.string_at(ib.value + u32(fe + 8).value, len(want[1])) if want else b''
            if want is None or end != want[0] or uw != want[1]:
                dllbind['mismatches'].append([name, 'loader record of ' + what + ' differs from the object'])
            dllbind['records_compared'] = dllbind.get('records_compared', 0) + 1
        for r in leaf_records(b):
            if r['tier'] == 0:
                continue
            same_record(r['slow_off'], 'xa_lf_slow', r['name'])
            for o in range(r['fast_off'], r['slow_off']):
                if o not in relpos and ctypes.c_uint8.from_address(text + o).value != b[tx['rawptr'] + o]:
                    dllbind['mismatches'].append([r['name'], o - r['fast_off']])
                    break
            if ctypes.c_uint8.from_address(text + r['fast_off']).value == 0x55:  # framed fast body
                same_record(r['fast_off'], 'xa_lf_fast', r['name'])
        dllbind['sha256'] = sha256(open(dll, 'rb').read())
        dllbind['text_rva'] = '%x' % text_rva
        sb = k32.VirtualAlloc(None, 0x2000, 0x3000, 0x40)
        ctypes.memset(sb, 0, 0x2000)
        return base, text, named, 0, sb, sb + 0x1E00, []

    dllbind = dict(mismatches=[])
    if dll is None:
        base, text, named, npdata, sb, tls_count, unresolved = load_coff_image()
    else:
        base, text, named, npdata, sb, tls_count, unresolved = load_linked_dll()
    trap = sb + 0x1F00
    recs = {r['name']: r for r in leaf_records(b)}
    # Optional re-encoding of every bailout `jmp rel32` as the memory-indirect forms the Microsoft epilogue grammar
    # names (`FF 25 disp32` or `48 FF 25 disp32` through a slot holding the xa_lf_slow address), written over the jump
    # and the fill after it, to qualify each encoding on this Windows build.
    reenc = dict(encoding=jenc, patched=0, skipped=[])
    if jenc != 'e9':
        slot_at = sb + 0x1800
        for name, e in spec['exports'].items():
            r = recs[name]
            for off, fill in e.get('bail_jmps', []):
                need = 1 if jenc == 'ff25' else 2
                if fill < need:
                    reenc['skipped'].append([name, off])
                    continue
                pc = text + r['fast_off'] + off
                wr64(slot_at, text + r['slow_off'])
                op = b'\xff\x25' if jenc == 'ff25' else b'\x48\xff\x25'
                ctypes.memmove(pc, op + struct.pack('<i', slot_at - (pc + len(op) + 4)), len(op) + 4)
                slot_at += 8
                reenc['patched'] += 1

    # --- sentinel single-step stub ---------------------------------------------------------------------------
    st = sb
    data = st + 0x1000
    orig, target = data + 64, data + 72

    def rex(r): return 0x48 | (4 if r >= 8 else 0)

    def emit(at, parts):
        code, pc = bytearray(), at
        for kind, *a in parts:
            if kind == 'raw':
                code += bytes(a[0])
            elif kind in ('st', 'ld', 'lea'):  # mov [rip+t], r / mov r, [rip+t] / lea r, [rip+t]
                r = NUM[a[0]]
                code += bytes([rex(r), {'st': 0x89, 'ld': 0x8B, 'lea': 0x8D}[kind], ((r & 7) << 3) | 5])
                code += struct.pack('<i', a[1] - (at + len(code) + 4))
            elif kind == 'movabs':
                r = NUM[a[0]]
                code += bytes([0x48 | (1 if r >= 8 else 0), 0xB8 + (r & 7)]) + struct.pack('<Q', a[1])
            elif kind == 'jmpm':
                code += b'\xff\x25' + struct.pack('<i', a[0] - (at + len(code) + 6))
        ctypes.memmove(at, bytes(code), len(code))
    stub_ret, marker = st + 0x400, st + 0x600
    emit(stub_ret, [('ld', r, data + 8 * q) for q, r in enumerate(NONVOL)] + [('jmpm', orig)])
    emit(marker, [('movabs', 'rax', 0x5EED5EED5EED5EED), ('raw', [0xC3])])
    tstub = st + 0x800  # trace-only entry: no sentinels, no return rewrite (for SEH dispatch through ctypes' frame)
    emit(tstub, [('raw', [0x9C, 0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, 0x9D]), ('jmpm', target)])
    emit(st, [('raw', [0x48, 0x8B, 0x04, 0x24]), ('st', 'rax', orig), ('lea', 'rax', stub_ret),
              ('raw', [0x48, 0x89, 0x04, 0x24])] + [('st', r, data + 8 * q) for q, r in enumerate(NONVOL)] +
         [('movabs', r, SENT[r]) for r in NONVOL] +
         [('raw', [0x9C, 0x81, 0x0C, 0x24, 0x00, 0x01, 0x00, 0x00, 0x9D]), ('jmpm', target)])

    # --- tracer ----------------------------------------------------------------------------------------------
    scratch = ctypes.create_string_buffer(CTX_SIZE + 16)
    cbuf = (ctypes.addressof(scratch) + 15) & ~15
    state = {'a': None}

    def unwind_check(ctx, a, pc):
        ctypes.memmove(cbuf, ctx, CTX_SIZE)
        ib = ctypes.c_uint64(0)
        fe = ntdll.RtlLookupFunctionEntry(pc, ctypes.byref(ib), None)
        in_fast = a['f0'] <= pc < a['f1']
        if fe:
            hd, est = ctypes.c_void_p(0), ctypes.c_uint64(0)
            ntdll.RtlVirtualUnwind(0, ib.value, pc, fe, cbuf, ctypes.byref(hd), ctypes.byref(est), None)
            if in_fast and u32(fe).value + ib.value != a['f0']:
                return 'the .pdata entry for a fast PC does not start at xa_lf_fast'
        else:
            if in_fast and a['framed']:
                return 'no .pdata entry for a PC of a framed fast body'
            rsp = creg(cbuf, 'rsp')
            cset(cbuf, 'rip', rd64(rsp))
            cset(cbuf, 'rsp', rsp + 8)
        e, bad = a['entry'], []
        if creg(cbuf, 'rip') != e['ret']:
            bad.append('rip %#x != caller %#x' % (creg(cbuf, 'rip'), e['ret']))
        if creg(cbuf, 'rsp') != e['rsp'] + 8:
            bad.append('rsp %#x != caller %#x' % (creg(cbuf, 'rsp'), e['rsp'] + 8))
        bad += ['%s %#x != caller value' % (r, creg(cbuf, r)) for r in NONVOL if creg(cbuf, r) != e['nv'][r]]
        if ctypes.string_at(cbuf + XMM6, 160) != e['xmm']:
            bad.append('xmm6..xmm15 changed')
        return '; '.join(bad) or None

    def u64v(addr): return rd64(addr)

    def where(a, pc):
        return ('fast+%#x' % (pc - a['f0'])) if a['f0'] <= pc < a['f1'] else ('c+%#x' % (pc - a['c0']))

    def on_exception(ptrs):
        a = state['a']
        try:
            ctx, code = rd64(ptrs + 8), u32(rd64(ptrs)).value
            if a is None:
                return 0
            pc = creg(ctx, 'rip')
            inside = a['c0'] <= pc < a['c1'] or a['f0'] <= pc < a['f1']
            if code in (0xC0000005, 0xC0000094, 0xC0000095) and inside and a['entry'] is not None and a['dispatch']:
                # Let the OS dispatch it: RtlDispatchException virtually unwinds from this exact faulting context
                # through the leaf's .pdata to ctypes' __except, then RtlUnwindEx unwinds the leaf frame.
                a['fault'] = '%#x at %s' % (code, where(a, pc))
                why = unwind_check(ctx, a, pc)
                if why:
                    a['fails'].append('%s (faulting context): %s' % (where(a, pc), why))
                u32(ctx + OFF_EFLAGS).value &= ~0x100
                return 0
            if code in (0xC0000005, 0xC0000094, 0xC0000095) and inside and a['entry'] is not None:
                # A wild input pointer: abandon this call cleanly (not an unwind result). A divide or overflow fault
                # is a code-generation failure (every division and overflow must bail or fold), so it is recorded.
                a['fault'] = '%#x at %s' % (code, where(a, pc))
                fault_addr = rd64(rd64(ptrs) + 40)  # ExceptionInformation[1]: the inaccessible address
                a['fault_addr'] = fault_addr
                if not a['may_fault']:
                    a['fails'].append('fault at %s on an input that must not fault' % where(a, pc))
                if code == 0xC0000005 and fault_addr < 0x10000:
                    a['fails'].append('NULL-page access at %s (address %#x)' % (where(a, pc), fault_addr))
                if code != 0xC0000005:
                    a['fails'].append('hardware %s fault at %s' % ('divide' if code == 0xC0000094 else 'overflow', where(a, pc)))
                cset(ctx, 'rip', marker)
                cset(ctx, 'rsp', a['entry']['rsp'])
                for r in NONVOL:
                    cset(ctx, r, SENT[r])
                u32(ctx + OFF_EFLAGS).value &= ~0x100
                return -1
            if code != 0x80000004:
                return 0
            if a['entry'] is None:
                rsp = creg(ctx, 'rsp')
                a['entry'] = dict(rsp=rsp, ret=rd64(rsp), xmm=ctypes.string_at(ctx + XMM6, 160),
                                  nv={r: creg(ctx, r) for r in NONVOL},
                                  args={r: creg(ctx, r) for r in ('rcx', 'rdx', 'r8', 'r9')},
                                  xa=ctypes.string_at(ctx + XMM6 - 96, 64),
                                  stk=ctypes.string_at(rsp + 8, a['stk_bytes']), tls=u64v(tls_count))
                u32(last_error).value = LE_SENT  # the fast path must leave the caller's LastError alone
                if pc != a['c0'] or (a['entry']['ret'] != stub_ret and not a['dispatch']):
                    a['fails'].append('first step is not the c-sym entry with the stub return address')
            keep = False
            if inside:
                keep = True
                why = unwind_check(ctx, a, pc)
                (a['vf'] if a['f0'] <= pc < a['f1'] else a['vc']).add(pc - (a['f0'] if a['f0'] <= pc < a['f1'] else a['c0']))
                if why:
                    a['fails'].append('%s: %s' % (where(a, pc), why))
                rd = a['redirect']
                if rd is not None and not a['redirected'] and pc == a['f0'] + rd[0]:
                    a['redirected'] = True
                    for off in (rd[2] if len(rd) > 2 else []):
                        # Body PC probe: rsp is constant between the end of the raw-argument saves and every
                        # epilogue, so this live state is the state at off; unwind it there without executing it.
                        why = unwind_check(ctx, a, a['f0'] + off)
                        a['vf'].add(off)
                        if why:
                            a['fails'].append('fast+%#x (probed): %s' % (off, why))
                    npc = a['f0'] + rd[1]
                    cset(ctx, 'rip', npc)
                    a['vf'].add(rd[1])
                    why = unwind_check(ctx, a, npc)
                    if why:
                        a['fails'].append('%s (re-entered): %s' % (where(a, npc), why))
            elif pc == a['f1']:
                a['bailed'] = True
                # The slow trampoline's own record must cover its entry and unwind to the same caller.
                ib = ctypes.c_uint64(0)
                fe = ntdll.RtlLookupFunctionEntry(pc, ctypes.byref(ib), None)
                if not fe or u32(fe).value + ib.value != a['f1']:
                    a['fails'].append('xa_lf_slow entry is not the start of its own .pdata record')
                else:
                    why = unwind_check(ctx, a, pc)
                    if why:
                        a['fails'].append('xa_lf_slow entry: %s' % why)
                a['from_fast'] = a['last'] is not None and a['f0'] <= a['last'] < a['f1']
                if creg(ctx, 'rsp') != a['entry']['rsp']:
                    a['fails'].append('xa_lf_slow entered with rsp %#x != entry rsp' % creg(ctx, 'rsp'))
                a['fails'] += ['xa_lf_slow entered with %s not restored' % r for r in NONVOL if creg(ctx, r) != a['entry']['nv'][r]]
                if a['from_fast']:
                    # The bailout restored every raw register argument in its Win64 position and left the caller's
                    # shadow space and stack arguments untouched.
                    for pos, kind in enumerate(a['kinds'][:4]):
                        if kind == 'f':
                            if ctypes.string_at(ctx + XMM6 - 96 + 16 * pos, 8) != a['entry']['xa'][16 * pos:16 * pos + 8]:
                                a['fails'].append('xa_lf_slow entered with xmm%d not restored' % pos)
                        else:
                            g = ('rcx', 'rdx', 'r8', 'r9')[pos]
                            if creg(ctx, g) != a['entry']['args'][g]:
                                a['fails'].append('xa_lf_slow entered with %s not restored' % g)
                if ctypes.string_at(a['entry']['rsp'] + 8, a['stk_bytes']) != a['entry']['stk']:
                    a['fails'].append('caller shadow space or stack arguments modified before xa_lf_slow')
                if a['from_fast'] and u32(last_error).value != LE_SENT:
                    a['fails'].append('LastError changed before xa_lf_slow')
                if a['from_fast'] and u64v(tls_count) != a['entry']['tls']:
                    a['fails'].append('fast body called TlsGetValue before bailing')
                cset(ctx, 'rip', marker)
            elif pc == stub_ret and a['last'] is not None and a['f0'] <= a['last'] < a['f1']:
                # Returned from the fast body: the leaf itself restored every nonvolatile (all 128 bits of xmm6..15).
                a['returned'] = True
                if creg(ctx, 'rsp') != a['entry']['rsp'] + 8:
                    a['fails'].append('returned with rsp %#x != entry rsp + 8' % creg(ctx, 'rsp'))
                a['fails'] += ['returned with %s clobbered' % r for r in NONVOL if creg(ctx, r) != a['entry']['nv'][r]]
                if ctypes.string_at(ctx + XMM6, 160) != a['entry']['xmm']:
                    a['fails'].append('returned with xmm6..xmm15 clobbered')
                if ctypes.string_at(a['entry']['rsp'] + 8, a['stk_bytes']) != a['entry']['stk']:
                    a['fails'].append('returned with caller shadow space or stack arguments modified')
                if u64v(tls_count) != a['entry']['tls']:
                    a['fails'].append('fast path called TlsGetValue')
                if u32(last_error).value != LE_SENT:
                    a['fails'].append('fast path changed LastError')
            elif pc != stub_ret and not a['dispatch']:
                a['fails'].append('left the leaf to %#x' % pc)
            a['last'] = pc
            fl = u32(ctx + OFF_EFLAGS)
            fl.value = (fl.value | 0x100) if keep else (fl.value & ~0x100)
            return -1
        except Exception as ex:
            import traceback
            traceback.print_exc()
            sys.stderr.flush()
            if a is not None:
                a['fails'].append('tracer exception: %r' % ex)
                if u32(rd64(ptrs)).value == 0x80000004:  # never leave a single-step trap unhandled
                    u32(rd64(ptrs + 8) + OFF_EFLAGS).value &= ~0x100
                    return -1
            return 0
    handler = VEH(on_exception)

    # A 64 KiB buffer committed in the middle of a 64 GiB reservation: wild offsets fault instead of corrupting the
    # interpreter; every call starts from the same zeroed buffer with a fixed 256-byte pattern.
    BUF_SIZE = 1 << 16
    res_buf = k32.VirtualAlloc(None, 64 << 30, 0x2000, 0x01)
    buf = k32.VirtualAlloc(res_buf + (32 << 30), BUF_SIZE, 0x1000, 0x04) if res_buf else None
    if not buf:
        raise SystemExit('buffer allocation failed')

    CT = {'i64': ctypes.c_int64, 'int': ctypes.c_int64, 'u64': ctypes.c_uint64, 'i32': ctypes.c_int32,
          'u32': ctypes.c_uint32, 'i16': ctypes.c_int16, 'u16': ctypes.c_uint16, 'i8': ctypes.c_int8,
          'u8': ctypes.c_uint8, 'bool': ctypes.c_bool, 'f64': ctypes.c_double, 'f32': ctypes.c_float,
          'c-ptr': ctypes.c_uint64}

    def marshal(c):
        """ctypes argument and return types with the declared C widths (pointers become buffer addresses)."""
        decl = c.get('types') or [None] * len(c['args'])
        types, vals = [], []
        for (kind, v), t in zip(c['args'], decl):
            ct = CT.get(t) or (ctypes.c_double if kind == 'f' else ctypes.c_uint64 if kind == 'p' else ctypes.c_int64)
            if kind == 'p':
                v = buf + int(v)
            elif ct in (ctypes.c_double, ctypes.c_float):
                v = float(v)
            elif ct is ctypes.c_bool:
                v = bool(int(v) & 0xFF)
            else:
                bits = 8 * ctypes.sizeof(ct)
                v = int(v) & ((1 << bits) - 1)
                if ct in (ctypes.c_int64, ctypes.c_int32, ctypes.c_int16, ctypes.c_int8) and v >= 1 << (bits - 1):
                    v -= 1 << bits
            types.append(ct); vals.append(v)
        if c.get('ret_type') == 'void':
            return types, vals, None
        rt = CT.get(c.get('ret_type')) or (ctypes.c_double if c.get('ret') == 'f' else ctypes.c_int64)
        if rt is ctypes.c_bool:
            rt = ctypes.c_uint8
        return types, vals, rt

    def norm_ret(r, rt):
        if rt is None:  # a void export: only its effects (the buffer) are compared
            return 0
        if rt is ctypes.c_double:
            return struct.unpack('<Q', struct.pack('<d', r))[0]
        if rt is ctypes.c_float:
            return struct.unpack('<I', struct.pack('<f', r))[0]
        return int(r)

    def call(c, redirect=None, dispatch=False):
        name = c['export']
        rec = recs.get(name)
        if rec is None or rec['tier'] == 0:
            return dict(export=name, args=c['args'], skipped='no fast clone')
        e = spec['exports'][name]
        ctypes.memset(buf, 0, BUF_SIZE)
        for q in range(256):
            ctypes.c_uint8.from_address(buf + q).value = (q * 37 + 11) & 255
        wr64(target, named[name])
        types, vals, rt = marshal(c)
        fn = ctypes.CFUNCTYPE(rt, *types)(tstub if dispatch else st)
        nstk = max(0, len(c['args']) - 4)
        # The c-sym entry runs up to xa_lf_fast, including any alignment fill in front of the 16-byte-aligned fast entry.
        a = dict(c0=text + rec['c_off'], c1=text + max(rec['c_off'] + rec['c_len'], rec['fast_off']), f0=text + rec['fast_off'],
                 f1=text + rec['slow_off'], framed=e['framed'], entry=None, vc=set(), vf=set(), fails=[], bailed=False,
                 from_fast=False, fault=None, last=None, redirect=redirect, redirected=False, dispatch=dispatch,
                 kinds=[k for k, _ in c['args']], stk_bytes=32 + 8 * nstk, returned=False,
                 may_fault=c.get('may_fault', False), orig=c.get('orig_fault'))
        state['a'] = a
        if dispatch:
            try:
                r = fn(*vals)
                a['fails'].append('expected a structured exception, the call returned')
            except OSError as ex:
                r = 0
                a['dispatched'] = str(ex)
            state['a'] = None
            if a['fault'] != c.get('orig_fault'):
                a['fails'].append('replayed fault %s differs from the original %s' % (a['fault'], c.get('orig_fault')))
            return dict(export=name, tier=rec['tier'], args=c['args'], dispatch=True, fault=a['fault'],
                        orig_fault=c.get('orig_fault'), dispatched=a.get('dispatched'), visited_fast=sorted(a['vf']),
                        visited_c=sorted(a['vc']), fails=a['fails'])
        r = fn(*vals)
        state['a'] = None
        if redirect is not None and not a['redirected']:
            a['fails'].append('re-entry source +%#x never executed' % redirect[0])
        return dict(export=name, tier=rec['tier'], args=c['args'], redirect=redirect, may_fault=a['may_fault'],
                    ret=norm_ret(r, rt), bailed=a['bailed'], from_fast=a['from_fast'],
                    fault=a['fault'], returned=a['returned'], visited_fast=sorted(a['vf']), visited_c=sorted(a['vc']),
                    fails=a['fails'])

    def native(c, addr):
        ctypes.memset(buf, 0, BUF_SIZE)
        for q in range(256):
            ctypes.c_uint8.from_address(buf + q).value = (q * 37 + 11) & 255
        types, vals, rt = marshal(c)
        try:
            r = ctypes.CFUNCTYPE(rt, *types)(addr)(*vals)
        except OSError as ex:  # a structured exception (wild input address) unwound through the real runtime
            return 'fault: %s' % ex, ctypes.string_at(buf, BUF_SIZE)
        return norm_ret(r, rt), ctypes.string_at(buf, BUF_SIZE)

    init = named.get('alien_lib_init')
    init_rc = ctypes.CFUNCTYPE(ctypes.c_int64)(init)() if init else None
    if not k32.AddVectoredExceptionHandler(1, handler):
        raise SystemExit('AddVectoredExceptionHandler failed')
    results = [call(c) for c in spec['calls']]
    # Phase 2: re-enter every epilogue of every framed fast body from a live post-prologue state.
    for name, e in sorted(spec['exports'].items()):
        if not e['framed']:
            continue
        src = e.get('reentry_src', e['pro_end'])
        donor = next((r for r in results if r.get('export') == name and src in r.get('visited_fast', [])
                      and not r.get('fault') and not r.get('redirect')), None)
        if donor is None:
            results.append(dict(export=name, fails=['no call reached the re-entry source PC'], visited_fast=[]))
            continue
        proto = next(c for c in spec['calls'] if c['export'] == name)
        base_c = dict(export=name, args=donor['args'], ret=proto['ret'], types=proto.get('types'),
                      ret_type=proto.get('ret_type'), may_fault=False)
        for s in e['epi_starts']:
            results.append(call(base_c, [src, s]))
        # Every decoded PC that no call executed (body arms no input reaches, alignment fill) is probed once.
        seen = set()
        for r in results:
            if r.get('export') == name:
                seen.update(r.get('visited_fast', []))
        probes = sorted(set(e['all_pcs']) - seen - {src})
        if probes:
            results.append(call(base_c, [src, e['epi_starts'][0], probes]))
    # Phase 3: asynchronous SEH through the leaf frame. Inputs whose traced run faulted inside a FRAMED fast body
    # (wild pointers) are replayed with no sentinel stub, so the access violation is dispatched by the OS to ctypes'
    # own __try/__except and RtlUnwindEx unwinds through the leaf frame; the process must survive and continue.
    seh = dict(calls=0, dispatched=0)
    done = {}
    for r in list(results):
        e = spec['exports'].get(r.get('export'))
        if not e or not e['framed'] or not r.get('fault') or 'fast+' not in r['fault'] or r.get('redirect'):
            continue
        if done.get(r['export'], 0) >= 3:
            continue
        done[r['export']] = done.get(r['export'], 0) + 1
        proto = next(c for c in spec['calls'] if c['export'] == r['export'])
        d = call(dict(export=r['export'], args=r['args'], ret=proto['ret'], types=proto.get('types'),
                      ret_type=proto.get('ret_type'), may_fault=True, orig_fault=r['fault']), dispatch=True)
        seh['calls'] += 1
        seh['dispatched'] += d.get('dispatched') is not None and not d['fails']
        results.append(d)
    # Parity runs last: a structured exception raised inside the slow path (a wild input) can leave the runtime's
    # per-call state behind, which would make later entry guards decline.
    # Native parity on the real Windows runtime (no tracing): the export itself (its bailouts now run the slow path
    # for real: rt_lib_enter, TlsGetValue, GetLastError/SetLastError, :on-error) against a direct call of
    # `xa_lf_slow_<c-sym>`, on a fresh buffer each, comparing the return value and every buffer byte. Calls whose
    # traced run faulted on a wild input pointer are skipped (the slow path would fault the same way).
    parity = dict(calls=0, mismatches=[])
    for r in results:
        if ('skipped' in r or r.get('fault') or r.get('redirect') or r.get('dispatch') or 'args' not in r
                or any(k == 'p' and v < 0 for k, v in r['args'])):
            continue
        proto = next(x for x in spec['calls'] if x['export'] == r['export'])
        c = dict(export=r['export'], args=r['args'], ret=proto['ret'], types=proto.get('types'), ret_type=proto.get('ret_type'))
        full, bfull = native(c, named[c['export']])
        slow, bslow = native(c, named['xa_lf_slow_' + c['export']])
        parity['calls'] += 1
        parity.setdefault('inputs', []).append([c['export'], json.dumps(c['args']), isinstance(full, str) and isinstance(slow, str)])
        if isinstance(full, str):
            parity['faults'] = parity.get('faults', 0) + 1
        traced_ok = r['bailed'] or r['ret'] == full
        if full != slow or bfull != bslow or not traced_ok:
            parity['mismatches'].append(dict(export=c['export'], args=c['args'], full=full, slow=slow,
                                             traced=r['ret'], buffers_equal=bfull == bslow))
    # Fault parity, last of all: every call whose fast path faulted on a wild input must fault on the slow path too.
    parity['fault_calls'] = 0
    for r in [x for x in results if x.get('fault') and not x.get('dispatch') and not x.get('redirect')]:
        proto = next(x for x in spec['calls'] if x['export'] == r['export'])
        c = dict(export=r['export'], args=r['args'], ret=proto['ret'], types=proto.get('types'), ret_type=proto.get('ret_type'))
        slow, _ = native(c, named['xa_lf_slow_' + c['export']])
        parity['fault_calls'] += 1
        parity.setdefault('fault_inputs', []).append([c['export'], json.dumps(c['args'])])
        if not (isinstance(slow, str) and 'access violation' in slow):
            parity['mismatches'].append(dict(export=c['export'], args=c['args'], full=r['fault'], slow=slow,
                                             traced=None, buffers_equal=None))
    ver = sys.getwindowsversion()
    out = dict(os='Windows %d.%d.%d' % (ver.major, ver.minor, ver.build), object_sha256=sha256(b),
               plan_sha256=plan_digest(spec), init_rc=init_rc,
               npdata=npdata, unresolved=unresolved, parity=parity, seh=seh, jmp_encoding=reenc,
               image='linked DLL (Windows loader)' if dll else 'COFF object (in-process loader)',
               tls_get_value_calls=u64v(tls_count), tls_counted=dll is None,
               dll=dllbind if dll else None, results=results)
    json.dump(out, open(outp, 'w'), indent=0)
    print('run: %s, %d calls, %d failures, native parity %d calls / %d mismatches, SEH dispatch %d/%d, jmp %s (%d patched)' % (
        out['os'], len(results), sum(len(r['fails']) for r in results), parity['calls'], len(parity['mismatches']),
        seh['dispatched'], seh['calls'], jenc, reenc['patched']))


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('plan', 'run', 'check', 'receipt', 'mutate'):
        print(__doc__)
        return 2
    cmd, argv = sys.argv[1], sys.argv[2:]
    return {'plan': cmd_plan, 'run': cmd_run, 'check': cmd_check, 'receipt': cmd_receipt,
            'mutate': cmd_mutate}[cmd](argv) or 0


if __name__ == '__main__':
    sys.exit(main())
