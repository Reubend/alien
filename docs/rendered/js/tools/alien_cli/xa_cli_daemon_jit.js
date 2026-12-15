// [Alien pure view (js) | 60 fns, 0 structs | 46 effectful]
// effects: sys-exec=30, io=3
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Read all compiler module files in order, inserting newline separators and verifying each exists. */
/** @param {string} dir @param {XacStrlist} mods @param {boolean} first @param {XacStrlist} accRev @caps (!fs-ro !try) @returns {XacResult<unknown>} */
function xacReadModulesLoop(dir, mods, first, accRev) {
  if ((mods === null)) {
    return cons(true, reverse(accRev));
  } else {
    const mfile = head(mods);
    const mpath = xacPathJoin(dir, mfile);
    if ((!al_truthy(xacRegularFileP(mpath)))) {
      return cons(null, ("missing compiler module: " + mpath));
    } else {
      const txt = readFile(mpath);
      const acc1 = (al_truthy(first) ? accRev : cons("\n", accRev));
      const acc2 = cons(txt, acc1);
      const rem = tail(mods);
      if ((rem === null)) {
        const n = al_len(txt);
        const acc3 = (((n > 0n) && (al_at(txt, -1n) === 10n)) ? acc2 : cons("\n", acc2));
        return cons(true, reverse(acc3));
      } else {
        return xacReadModulesLoop(dir, rem, null, acc2);
      }
    }
  }
}

/** Concatenate modular compiler sources and atomically publish xa_compiler_all.aln via temp-file rename. */
/** @param {string} dir @param {XacOpts} opts @param {boolean} emitOk @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoAssemble(dir, opts, emitOk, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "assemble", e, 1n, t0)),
    (parts(xacReadModulesLoop(dir, xacCompilerModules(), true, null)))(),
    (() => {
      const prog = bytesConcat(parts);
      const outPath = xacPathJoin(dir, "xa_compiler_all.aln");
      const script = ("set -eu; PATH=/usr/bin:/bin; " + xacShPortableFns() + "t=$(mktemp -- \"$1/.xa_compiler_all.XXXXXXXX\"); " + "trap 'rm -f -- \"$t\"' EXIT; cat > \"$t\"; chmod -- 644 \"$t\"; " + "mv_t \"$t\" \"$2\"");
      const run = sysExec(["/bin/sh", "-c", script, "_", dir, outPath], prog);
      if ((!(head(run) === 0n))) {
        return xacErrOpts(opts, "assemble", "failed to publish assembled compiler source", 1n, t0);
      } else {
        if (al_truthy(emitOk)) {
          const t1 = sysTimeNs();
          const ms = xacFormatMs((t1 - t0));
          if (al_truthy((opts.get("json") ?? null))) {
            print(
              bytesConcat(
                [
                  "{\"ok\":true,\"stage\":\"assemble\",\"out\":",
                  xacJsonStr(outPath),
                  ",\"bytes\":",
                  al_str(al_len(prog)),
                  ",\"ms\":",
                  ms,
                  "}"
                ]
              )
            );
          } else {
            print(("Assembled " + al_str(al_len(xacCompilerModules())) + " modules -> " + outPath + " (" + al_str(al_len(prog)) + " B) in " + ms + " ms"));
          }
        }
        return 0n;
      }
    })()
  );
}

/** Resolve and ownership/mode-verify (0700, non-symlink) the background compile daemon directory. */
/** @param {XacOpts} opts @param {boolean} createP @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacResolveDaemonDir(opts, createP) {
  const d = (opts.get("daemon-dir") ?? null);
  const xdg = ((d === null) ? xacGetenv("XDG_RUNTIME_DIR") : null);
  const xdgNe = (al_bool((!(xdg === null))) && al_bool((al_len(xdg) > 0n)));
  if (((!(d === null)) && ((al_len(d) === 0n) || al_truthy(xacHasBadPathCtrlP(d))))) {
    return cons(null, "invalid --daemon-dir path");
  } else if (((!(d === null)) && (!(xacPathSymlinkHit(d) === null)))) {
    return cons(null, ("Security error: refusing symlinked --daemon-dir path: " + xacPathSymlinkHit(d)));
  } else if ((al_truthy(xdgNe) && al_truthy(xacHasBadPathCtrlP(xdg)))) {
    return cons(null, "invalid XDG_RUNTIME_DIR path");
  } else if ((al_truthy(xdgNe) && (!(xacPathSymlinkHit(xdg) === null)))) {
    return cons(
      null,
      ("Security error: refusing symlinked daemon runtime directory: " + xacPathSymlinkHit(xdg))
    );
  } else {
    const shPfx = (xacShPortableFns() + "chk_pfx() { p=\"$1\"; " + "while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; " + "case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; " + "cur=\"/\"; p=\"${p#/}\"; " + "while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; " + "case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; " + "if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; " + "if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; " + "while [ \"${#d}\" -gt 1 ]; do case \"$d\" in */) d=\"${d%/}\";; *) break;; esac; done; " + "chk_pfx \"$d\" || exit 1; ");
    const shDef = "PATH=/usr/bin:/bin; d=\"${XDG_RUNTIME_DIR:-/tmp}/alien_daemon_$(id -u)\"";
    const shChk = (
      al_truthy(createP)
        ? (shPfx + "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); ow=$(st '%u' -- \"$d\" 2>/dev/null) || exit 1; [ \"$ow\" = \"$me\" ] || exit 1; else (umask 077 && mkdir -p -- \"$d\") || exit 1; chk_pfx \"$d\" || exit 1; [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; fi; cm_d 0700 \"$d\" || exit 1; [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$(id -u):700\" ] || exit 1; printf %s \"$d\"")
        : (shPfx + "if [ -e \"$d\" ] || [ -L \"$d\" ]; then [ -d \"$d\" ] && [ ! -L \"$d\" ] || exit 1; me=$(id -u); [ \"$(st '%u:%a' -- \"$d\" 2>/dev/null)\" = \"$me:700\" ] || exit 1; fi; printf %s \"$d\"")
    );
    const ex = (
      (d === null)
        ? sysExec(["/bin/sh", "-c", (shDef + "; " + shChk)], "")
        : sysExec(
          ["/bin/sh", "-c", ("PATH=/usr/bin:/bin; d=\"$1\"; [ -n \"$d\" ] || exit 1; " + shChk), "_", d],
          ""
        )
    );
    const rc = nth(0n, ex);
    const out = nth(1n, ex);
    if (((rc === 0n) && (al_len(out) > 0n))) {
      const cwd = (al_truthy(xacAbsPathP(out)) ? null : xacCurrentDir());
      if ((al_truthy(xacAbsPathP(out)) || al_truthy(cwd))) {
        return cons(true, xacCallerPath(cwd, out));
      } else {
        return cons(null, "could not resolve daemon directory");
      }
    } else {
      return cons(null, "untrusted or inaccessible daemon directory");
    }
  }
}

/** Classify the daemon AF_UNIX socket path as ok, missing, or untrusted based on owner and non-symlink checks. */
/** @param {string} ddir @param {string} sock @caps !exec @returns {string} */
function xacCheckDaemonSock(ddir, sock) {
  const shCmd = ("PATH=/usr/bin:/bin; " + xacShPortableFns() + "if [ -e \"$2\" ] || [ -L \"$2\" ]; then [ -d \"$1\" ] && [ ! -L \"$1\" ] && [ -S \"$2\" ] && [ ! -L \"$2\" ] || exit 2; me=$(id -u); owners=$(st '%u' -- \"$1\" \"$2\" 2>/dev/null) || exit 2; [ \"$owners\" = \"$me\n$me\" ] || exit 2; exit 0; fi; exit 1");
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", ddir, sock], "");
  const rc = nth(0n, ex);
  if ((rc === 0n)) {
    return "ok";
  } else if ((rc === 1n)) {
    return "missing";
  } else {
    return "untrusted";
  }
}

/** Resolve the client endpoint without a shell, keeping the managed start/stop path separate. */
// local
/** @param {XacOpts} opts @param {string} uid @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacDaemonClientDir(opts, uid) {
  const explicit = (opts.get("daemon-dir") ?? null);
  const xdg = (al_truthy(explicit) ? null : xacGetenv("XDG_RUNTIME_DIR"));
  const runtime = ((al_truthy(xdg) && (al_len(xdg) > 0n)) ? xdg : null);
  const raw = (
    al_truthy(explicit)
      ? explicit
      : xacPathJoin((al_truthy(runtime) ? runtime : "/tmp"), ("alien_daemon_" + uid))
  );
  if ((al_truthy(explicit) && ((al_len(explicit) === 0n) || al_truthy(xacHasBadPathCtrlP(explicit))))) {
    return cons(null, "invalid --daemon-dir path");
  } else if ((al_truthy(runtime) && al_truthy(xacHasBadPathCtrlP(runtime)))) {
    return cons(null, "invalid XDG_RUNTIME_DIR path");
  } else {
    const xdgLink = (al_truthy(runtime) ? xacPathSymlinkHit(runtime) : null);
    const link = (al_truthy(xdgLink) ? null : xacPathSymlinkHit(raw));
    const cwd = (al_truthy(xacAbsPathP(raw)) ? null : xacCurrentDir());
    if (al_truthy(xdgLink)) {
      return cons(null, ("Security error: refusing symlinked daemon runtime directory: " + xdgLink));
    } else if (al_truthy(link)) {
      return cons(
        null,
        (
          al_truthy(explicit)
            ? ("Security error: refusing symlinked --daemon-dir path: " + link)
            : "untrusted or inaccessible daemon directory"
        )
      );
    } else if ((al_truthy(cwd) || al_truthy(xacAbsPathP(raw)))) {
      return cons(true, xacCallerPath(cwd, xacStripTrailingSlashes(raw)));
    } else {
      return cons(null, "could not resolve daemon directory");
    }
  }
}

/**
 * Fetch ownership, socket mode and the compiler identity in one no-follow stat batch.
 * sys-lstat lacks uid/dev/ino; canonicalize only the compiler, never the endpoint entries.
 */
// local
/** @param {XacOpts} opts @param {unknown} compiler @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacDaemonClientEndpoint(opts, compiler) {
  const uid = al_or(
    xacProcEuid(),
    () => (() => {
      const r = sysExec(["/usr/bin/id", "-u"], "");
      if ((head(r) === 0n)) {
        return xacTrim(head(tail(r)));
      } else {
        return null;
      }
    })()
  );
  const comp = (al_truthy(compiler) ? xacRealpath(compiler) : null);
  if (((uid === null) || (al_truthy(compiler) && (comp === null)))) {
    return cons(null, "could not determine daemon client identity");
  } else {
    return xacLetOk(
      (dir(xacDaemonClientDir(opts, uid)))(),
      (() => {
        const sock = xacPathJoin(dir, "alien.sock");
        const paths = (al_truthy(comp) ? [dir, sock, comp] : [dir, sock]);
        const res = sysExec(append(["/usr/bin/stat", "-c", "%u:%f:%d:%i:%s:%Y", "--"], paths), "");
        const out = head(tail(res));
        const nl1 = bytesFindByte(out, 0n, 10n);
        const nl2 = ((nl1 < 0n) ? -1n : bytesFindByte(out, al_wrap((nl1 + 1n)), 10n));
        if (((nl1 < 0n) || (!(al_truthy(stringEqAt(out, 0n, (uid + ":41c0:"))))))) {
          return cons(
            null,
            (
              (xacTryLstat(dir) === null)
                ? "daemon not running"
                : "untrusted or inaccessible daemon directory"
            )
          );
        } else if (((nl2 < 0n) || (!(al_truthy(stringEqAt(out, al_wrap((nl1 + 1n)), (uid + ":c180:"))))))) {
          return cons(
            null,
            (
              (xacTryLstat(sock) === null)
                ? "daemon not running"
                : "untrusted daemon socket ownership or symlink"
            )
          );
        } else if ((!(head(res) === 0n))) {
          return cons(null, "could not fingerprint compiler");
        } else if ((comp === null)) {
          return cons(true, cons(sock, null));
        } else {
          const ownerEnd = bytesFindByte(out, al_wrap((nl2 + 1n)), 58n);
          const modeEnd = ((ownerEnd < 0n) ? -1n : bytesFindByte(out, al_wrap((ownerEnd + 1n)), 58n));
          const end = al_wrap((al_len(out) - 1n));
          if (((ownerEnd >= 0n) &&
            (modeEnd >= 0n) &&
            (al_wrap((modeEnd + 1n)) < end) &&
            (al_at(out, end) === 10n))) {
            return cons(true, cons(sock, al_sub(out, al_wrap((modeEnd + 1n)), end)));
          } else {
            return cons(null, "could not fingerprint compiler");
          }
        }
      })()
    );
  }
}

/** Read a numeric daemon PID only from a regular, non-symlink, user-owned pidfile. */
/** @param {string} pidfile @caps !exec @returns {string} */
function xacReadTrustedPid(pidfile) {
  const shCmd = ("PATH=/usr/bin:/bin; " + xacShPortableFns() + "[ -f \"$1\" ] && [ ! -L \"$1\" ] && [ \"$(st '%u' \"$1\" 2>/dev/null)\" = \"$(id -u)\" ] && cat \"$1\"");
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", pidfile], "");
  const rc = nth(0n, ex);
  const raw = xacTrim(nth(1n, ex));
  const pv = xacParseUint(raw);
  if (((rc === 0n) && (!(pv === null)))) {
    return raw;
  } else {
    return "0";
  }
}

/** Invoke the native compiler's one-shot --compile-daemon mode with optional --daemon-input batch stdin. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoDaemon(opts, selfDir, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "compile-daemon", e, 1n, t0)),
    (compiler(xacResolveCompiler(opts, selfDir)))(),
    (() => {
      const dinPath = (opts.get("daemon-input") ?? null);
      if (((!(dinPath === null)) && (!al_truthy(xacRegularFileP(dinPath))))) {
        return xacErrOpts(opts, "compile-daemon", ("daemon input file not found: " + dinPath), 1n, t0);
      } else {
        return xacLetOkWith(
          e(xacErrOpts(opts, "compile-daemon", e, 1n, t0)),
          (inStr(((dinPath === null) ? cons(true, "") : xacTryReadFile(dinPath))))(),
          (() => {
            const r0 = ["--compile-daemon", compiler];
            const r1 = xacPushOptFlag(r0, "--gc-stats", (opts.get("gc-stats") ?? null));
            const gcszS = (opts.get("gc-size") ?? null);
            const r2 = (al_truthy(xacPosUintStr(gcszS)) ? xacPushOptKv(r1, "--gc-size", gcszS) : r1);
            const r3 = xacPushOptFlag(r2, "--no-typecheck", (opts.get("no-typecheck") ?? null));
            const r4 = xacPushOptFlag(r3, "--strict-types", (opts.get("strict-types") ?? null));
            const cmd = reverse(r4);
            const ex = sysExec(cmd, inStr);
            const rc = nth(0n, ex);
            const out = nth(1n, ex);
            const err = nth(2n, ex);
            const nrc = xacNormRc(rc);
            if (al_truthy((opts.get("json") ?? null))) {
              if ((rc === 0n)) {
                print(
                  bytesConcat(
                    [
                      "{\"ok\":true,\"stage\":\"compile-daemon\",\"stdout\":",
                      xacJsonStr(out),
                      ",\"stderr\":",
                      xacJsonStr(err),
                      ",\"rc\":0,\"ms\":",
                      xacFormatMs((sysTimeNs() - t0)),
                      "}"
                    ]
                  )
                );
                return 0n;
              } else {
                return xacEmitJsonErr("compile-daemon", xacPickErrMsg(out, err, "compile-daemon failed"), nrc, t0);
              }
            } else {
              xacForwardIo(out, err);
              if (((dinPath === null) && (rc === 0n) && (al_len(out) === 0n))) {
                xacWriteStderr("Note: --compile-daemon invoked with empty stdin; pass --daemon-input <file> for batch requests.\n");
              }
              return nrc;
            }
          })()
        );
      }
    })()
  );
}

/** Read the private pipe in chunks, avoiding one syscall per byte of RPC frame. */
// local
/** @param {boolean} pipeP @caps (!io !fs-ro !try) @returns {unknown} */
function xacUxRpcReadRequest(pipeP) {
  if (al_truthy(pipeP)) {
    const r = xaTry(
      (() => {
        return readFile("/proc/self/fd/0");
      })
    );
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      const frame = al_at(r, 1n);
      const n = al_len(frame);
      if (((n > 0n) && (n <= 65536n) && (bytesFindByte(frame, 0n, 10n) === al_wrap((n - 1n))))) {
        return frame;
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    const ln = readLine();
    if (stringp(ln)) {
      return (ln + "\n");
    } else {
      return null;
    }
  }
}

/**
 * The watchdog covers connect, send and receive together. A full accept queue
 * can block unix-connect even before the bounded read and write operations.
 */
/** @param {string} sock @param {bigint} waitMs @param {boolean} pipeP @caps (!io !fs-ro !net !try) @returns {bigint} */
function xacUxRpcWorker(sock, waitMs, pipeP) {
  const frame = xacUxRpcReadRequest(pipeP);
  const fd = (al_truthy(frame) ? unixConnect(sock) : null);
  if ((fd === null)) {
    return 2n;
  } else {
    const sent = unixWriteBounded(fd, frame, waitMs);
    const reply = (al_truthy(sent) ? unixReadLineBounded(fd, 262144n, waitMs) : null);
    unixClose(fd);
    if ((reply === null)) {
      return 3n;
    } else {
      print(reply);
      return 0n;
    }
  }
}

/** Keep the watchdog and the running executable, resolving its procfs path without a shell when possible. */
/** @param {string} sock @param {string} reqStr @param {string} deadline @param {string} waitMs @caps (!fs-ro !exec) @returns {XacResult<string>} */
function xacUxRpc(sock, reqStr, deadline, waitMs) {
  if ((al_truthy(xacHasBadCtrlP(reqStr)) ||
    al_truthy(xacStrContainsP(reqStr, "\n")) ||
    al_truthy(xacStrContainsP(reqStr, "\r")))) {
    return cons(null, "unsafe control character in daemon request");
  } else if ((al_len(reqStr) > 65535n)) {
    return cons(null, "daemon request too large");
  } else {
    const self = sysReadlink("/proc/self");
    const ex = sysExec(
      (
        (al_truthy(self) && al_truthy(xacPosUintStr(self)))
          ? [
            "/usr/bin/timeout",
            "--kill-after=0.1s",
            deadline,
            ("/proc/" + self + "/exe"),
            "--internal-daemon-rpc",
            sock,
            waitMs,
            "pipe"
          ]
          : [
            "/bin/sh",
            "-c",
            "exec /usr/bin/timeout --kill-after=0.1s \"$1\" \"/proc/$PPID/exe\" --internal-daemon-rpc \"$2\" \"$3\"",
            "_",
            deadline,
            sock,
            waitMs
          ]
      ),
      (reqStr + "\n")
    );
    const rc = head(ex);
    if ((rc === 0n)) {
      const out = head(tail(ex));
      return cons(true, al_sub(out, 0n, al_wrap((al_len(out) - 1n))));
    } else if ((rc === 2n)) {
      return cons(null, "daemon not running");
    } else if (((rc === 124n) || (rc === 137n))) {
      return cons(null, "daemon RPC deadline exceeded");
    } else {
      return cons(null, "daemon closed connection or timed out");
    }
  }
}

/** Send a short-timeout (0.5s) daemon control RPC such as (ping), (identity), or (quit). */
/** @param {string} sock @param {string} req @caps (!fs-ro !exec) @returns {XacResult<string>} */
function xacUxRpcControl(sock, req) {
  return xacUxRpc(sock, req, "0.5s", "500");
}

/** Fingerprint a compiler binary via stat device/inode/size/mtime to detect stale daemons. */
/** @param {string} compiler @caps !exec @returns {unknown} */
function xacCompilerFingerprint(compiler) {
  const ex = sysExec(["/usr/bin/stat", "-Lc", "%d:%i:%s:%Y", "--", compiler], "");
  const fingerprint = xacTrim(head(tail(ex)));
  if (((head(ex) === 0n) && (al_len(fingerprint) > 0n))) {
    return fingerprint;
  } else {
    return null;
  }
}

/** Compare an identity RPC reply with the selected compiler fingerprint. */
/** @param {XacResult<string>} reply @param {string} fingerprint @returns {boolean} */
function xacDaemonIdentityMatchesP(reply, fingerprint) {
  return (al_truthy(head(reply)) ? al_equal(tail(reply), ("PONG " + fingerprint)) : null);
}

/** Confirm the selected compiler fingerprint before sending a build request. */
/** @param {string} sock @param {string} fingerprint @caps (!fs-ro !exec) @returns {boolean} */
function xacDaemonMatchesP(sock, fingerprint) {
  return xacDaemonIdentityMatchesP(xacUxRpcControl(sock, "(identity)"), fingerprint);
}

/** Poll briefly until a newly spawned compile daemon binds, listens, and reports the expected compiler identity. */
/** @param {string} ddir @param {string} sock @param {string} fingerprint @param {bigint} tries @caps (!fs-ro !exec) @returns {boolean} */
function xacWaitDaemonLoop(ddir, sock, fingerprint, tries) {
  const st = xacCheckDaemonSock(ddir, sock);
  if (al_equal(st, "ok")) {
    return al_or(
      xacDaemonMatchesP(sock, fingerprint),
      () => (() => {
        sysExec(["/bin/sleep", "0.02"], "");
        return xacDaemonMatchesP(sock, fingerprint);
      })()
    );
  } else if ((al_equal(st, "untrusted") || (tries <= 0n))) {
    return null;
  } else {
    sysExec(["/bin/sleep", "0.02"], "");
    return xacWaitDaemonLoop(ddir, sock, fingerprint, al_wrap((tries - 1n)));
  }
}

/** Print the --daemon-start success summary in either JSON or human-readable format. */
/** @param {XacOpts} opts @param {string} pidVal @param {string} sock @param {string} ddir @param {bigint} t0 @caps !io @returns {bigint} */
function xacEmitDaemonStartOk(opts, pidVal, sock, ddir, t0) {
  const ms = xacFormatMs((sysTimeNs() - t0));
  if (al_truthy((opts.get("json") ?? null))) {
    print(
      bytesConcat(
        [
          "{\"ok\":true,\"stage\":\"daemon-start\",\"pid\":",
          pidVal,
          ",\"sock\":",
          xacJsonStr(sock),
          ",\"dir\":",
          xacJsonStr(ddir),
          ",\"ms\":",
          ms,
          "}"
        ]
      )
    );
  } else {
    print(("Daemon started (pid=" + pidVal + ", sock=" + sock + ", dir=" + ddir + ") in " + ms + " ms"));
  }
  return 0n;
}

/** Acquire an atomic mkdir lock directory for daemon start/stop, reaping locks stale for >= 10 seconds. */
/** @param {string} lockdir @param {bigint} tries @caps !exec @returns {boolean} */
function xacAcquireStartLock(lockdir, tries) {
  const ex = sysExec(["/bin/mkdir", lockdir], "");
  const rc = nth(0n, ex);
  if ((rc === 0n)) {
    return true;
  } else if ((tries <= 0n)) {
    const shStale = ("PATH=/usr/bin:/bin; " + xacShPortableFns() + "if [ -d \"$1\" ] && [ ! -L \"$1\" ]; then mt=$(st '%Y' \"$1\" 2>/dev/null || echo 0); now=$(date +%s 2>/dev/null || echo 0); if [ \"$((now - mt))\" -ge 10 ]; then rmdir \"$1\" 2>/dev/null || true; fi; fi; mkdir \"$1\" 2>/dev/null");
    const ex2 = sysExec(["/bin/sh", "-c", shStale, "_", lockdir], "");
    return al_bool((nth(0n, ex2) === 0n));
  } else {
    const _ = sysExec(["/bin/sleep", "0.02"], "");
    return xacAcquireStartLock(lockdir, al_wrap((tries - 1n)));
  }
}

/** Release the daemon start/stop mkdir lock directory. */
/** @param {string} lockdir @caps !exec */
function xacReleaseStartLock(lockdir) {
  const _ = sysExec(["/bin/rmdir", lockdir], "");
  return null;
}

/** Compiler entry `--daemon-start` launches: the warm AIR x86-64 compile daemon. */
/** @returns {string} */
function xacDaemonEntry() {
  return "xa-unix-daemon-serve-air";
}

/** Start the compile daemon (`xac-daemon-entry`) detached in the background, record its PID, and await identity readiness. */
/** @param {string} ddir @param {string} sock @param {string} pidfile @param {string} compiler @param {string} fingerprint @caps (!fs !exec) @returns {XacResult<unknown>} */
function xacLaunchDaemon(ddir, sock, pidfile, compiler, fingerprint) {
  const shCmd = "\"$1\" --call \"$4\" --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; /bin/rm -f -- \"$3\" && printf '%s\\n' \"$pid\" > \"$3\"";
  const ex = sysExec(["/bin/sh", "-c", shCmd, "_", compiler, sock, pidfile, xacDaemonEntry()], "");
  if ((!(head(ex) === 0n))) {
    return cons(null, xacPickErrMsg(head(tail(ex)), nth(2n, ex), "failed to launch compile daemon"));
  } else if (al_truthy(xacWaitDaemonLoop(ddir, sock, fingerprint, 40n))) {
    return cons(true, null);
  } else {
    return cons(null, "compile daemon failed to report its compiler identity");
  }
}

/** The start lock serializes CLI writers. Recheck the socket inode before unlinking it. */
/** @param {string} sock @caps !exec @returns {unknown} */
function xacDaemonSocketId(sock) {
  const r = sysExec(
    [
      "/bin/sh",
      "-c",
      ("PATH=/usr/bin:/bin; " + xacShPortableFns() + "st '%d:%i:%u:%f' -- \"$1\""),
      "_",
      sock
    ],
    ""
  );
  if ((head(r) === 0n)) {
    return head(tail(r));
  } else {
    return null;
  }
}

/**
 * A failed unix-connect conflates several errors. Also require the trusted inode to have no
 * bound socket in the kernel table (including a daemon that has bound but not called listen).
 */
/** @param {string} sock @param {string} socketId @caps !exec @returns {boolean} */
function xacReapStaleDaemonSock(sock, socketId) {
  const cmd = ("set -eu; PATH=/usr/bin:/bin; " + xacShPortableFns() + "[ -S \"$1\" ] && [ ! -L \"$1\" ] && [ -w \"$1\" ] || exit 1; " + "[ \"$(st '%u' -- \"$1\")\" = \"$(id -u)\" ] || exit 1; " + "paths=$(awk 'NR>1 && index($0,\"alien.sock\") && NF>=8 {for(i=0;i<7;i++) sub(/^[^[:space:]]+[[:space:]]+/,\"\"); print}' /proc/net/unix) || exit 1; " + "while IFS= read -r p; do case \"$p\" in " + "/*) if [ \"$p\" = \"$1\" ] || [ \"$p\" -ef \"$1\" ]; then exit 1; fi ;; " + "alien.sock|*/alien.sock) exit 1 ;; esac; done <<EOF\n$paths\nEOF\n" + "[ \"$(st '%d:%i:%u:%f' -- \"$1\")\" = \"$2\" ] && [ ! -L \"$1\" ] && [ -S \"$1\" ] && rm -- \"$1\"");
  const ex = sysExec(["/bin/sh", "-c", cmd, "_", sock, xacTrim(socketId)], "");
  return al_bool((head(ex) === 0n));
}

/** Under the start lock, reuse a matching daemon or replace only a confirmed stale socket. */
/** @param {string} ddir @param {string} sock @param {string} pidfile @param {string} compiler @param {string} fingerprint @caps (!fs !exec) @returns {XacResult<unknown>} */
function xacDaemonStartLocked(ddir, sock, pidfile, compiler, fingerprint) {
  const sockSt = xacCheckDaemonSock(ddir, sock);
  if (al_equal(sockSt, "untrusted")) {
    return cons(null, "untrusted daemon socket ownership or symlink");
  } else if (al_equal(sockSt, "missing")) {
    return xacLaunchDaemon(ddir, sock, pidfile, compiler, fingerprint);
  } else {
    const socketId = xacDaemonSocketId(sock);
    const reply = xacUxRpcControl(sock, "(identity)");
    if (al_truthy(xacDaemonIdentityMatchesP(reply, fingerprint))) {
      return cons(true, null);
    } else if (((head(reply) === null) &&
      al_equal(tail(reply), "daemon not running") &&
      al_truthy(socketId) &&
      al_truthy(xacReapStaleDaemonSock(sock, socketId)))) {
      return xacLaunchDaemon(ddir, sock, pidfile, compiler, fingerprint);
    } else {
      return cons(null, "daemon identity mismatch or daemon unresponsive (use --daemon-stop before retrying)");
    }
  }
}

/** Handle --daemon-start: validate AF_UNIX sun_path length, acquire start lock, launch daemon, and report status. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoDaemonStart(opts, selfDir, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "daemon-start", e, 1n, t0)),
    (compiler(xacResolveCompiler(opts, selfDir)))(ddir(xacResolveDaemonDir(opts, true))),
    (() => {
      const fingerprint = xacCompilerFingerprint(compiler);
      const sock = xacPathJoin(ddir, "alien.sock");
      const pidfile = xacPathJoin(ddir, "daemon.pid");
      const lockdir = xacPathJoin(ddir, "start.lock");
      if ((al_len(sock) > 107n)) {
        return xacErrOpts(
          opts,
          "daemon-start",
          ("daemon socket path is " + al_str(al_len(sock)) + " bytes, over the 107-byte AF_UNIX sun_path limit: " + sock + " -- pass a shorter --daemon-dir or a shorter XDG_RUNTIME_DIR"),
          1n,
          t0
        );
      } else if ((fingerprint === null)) {
        return xacErrOpts(opts, "daemon-start", "could not fingerprint compiler", 1n, t0);
      } else if ((!(al_truthy(xacAcquireStartLock(lockdir, 100n))))) {
        return xacErrOpts(opts, "daemon-start", "timeout waiting for daemon start lock", 1n, t0);
      } else {
        const res = xacDaemonStartLocked(ddir, sock, pidfile, compiler, fingerprint);
        xacReleaseStartLock(lockdir);
        if (al_truthy(head(res))) {
          return xacEmitDaemonStartOk(opts, xacReadTrustedPid(pidfile), sock, ddir, t0);
        } else {
          return xacErrOpts(opts, "daemon-start", tail(res), 1n, t0);
        }
      }
    })()
  );
}

/** Confirm /proc/<pid>/cmdline is the managed daemon on this socket before waiting for exit or sending SIGTERM. */
/** @param {string} pidStr @param {string} sock @caps !exec @returns {boolean} */
function xacStopManagedDaemon(pidStr, sock) {
  const pid = xacParseUint(pidStr);
  return (
    al_truthy(pid)
      ? (
        (pid > 1n)
          ? (() => {
            const shCmd = ("PATH=/usr/bin:/bin; " + "is_daemon() { ALIEN_DAEMON_SOCKET=\"$2\" awk 'BEGIN {RS=\"\\0\"} " + "NR==2 {a=$0} NR==3 {b=$0} NR==4 {c=$0} NR==5 {d=$0} " + "END {exit !(NR==5 && a==\"--call\" && b==\"xa-unix-daemon-serve-air\" && c==\"--arg\" && d==ENVIRON[\"ALIEN_DAEMON_SOCKET\"])}' \"/proc/$1/cmdline\" 2>/dev/null; }; " + "wait_daemon() { i=0; while is_daemon \"$1\" \"$2\"; do " + "[ \"$i\" -lt 15 ] || return 1; sleep 0.02; i=$((i+1)); done; }; " + "is_daemon \"$1\" \"$2\" || exit 1; " + "wait_daemon \"$1\" \"$2\" || { is_daemon \"$1\" \"$2\" && kill \"$1\" 2>/dev/null; wait_daemon \"$1\" \"$2\"; }");
            const ex = sysExec(["/bin/sh", "-c", shCmd, "_", pidStr, sock], "");
            return al_bool((head(ex) === 0n));
          })()
          : null
      )
      : null
  );
}

/** Under the start lock, send (quit), stop any managed daemon process, and unlink pidfile and socket. */
/** @param {string} ddir @param {string} sock @param {string} pidfile @caps (!fs !exec) @returns {XacResult<unknown>} */
function xacDaemonStopLocked(ddir, sock, pidfile) {
  const sockSt = xacCheckDaemonSock(ddir, sock);
  if (al_equal(sockSt, "untrusted")) {
    return cons(null, "untrusted daemon socket ownership or symlink");
  } else {
    const pid = xacReadTrustedPid(pidfile);
    const reply = (al_equal(sockSt, "ok") ? xacUxRpcControl(sock, "(quit)") : null);
    const managedStopped = xacStopManagedDaemon(pid, sock);
    if ((al_truthy(managedStopped) ||
      al_equal(xacCheckDaemonSock(ddir, sock), "missing") ||
      (al_truthy(reply) && (head(reply) === null) && al_equal(tail(reply), "daemon not running")))) {
      sysUnlink(pidfile);
      sysUnlink(sock);
      return cons(true, null);
    } else {
      return cons(null, "daemon did not stop before the RPC deadline");
    }
  }
}

/** Handle --daemon-stop: lock the daemon directory, shut down the managed daemon cleanly, and report result. */
/** @param {XacOpts} opts @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoDaemonStop(opts, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "daemon-stop", e, 1n, t0)),
    (ddir(xacResolveDaemonDir(opts, null)))(),
    (() => {
      const sock = xacPathJoin(ddir, "alien.sock");
      const pidfile = xacPathJoin(ddir, "daemon.pid");
      const lockdir = xacPathJoin(ddir, "start.lock");
      const locked = (al_truthy(xacTryStat(ddir)) ? xacAcquireStartLock(lockdir, 100n) : null);
      const res = (al_truthy(locked) ? xacDaemonStopLocked(ddir, sock, pidfile) : ((xacTryStat(ddir) === null) ? cons(true, null) : cons(null, "timeout waiting for daemon start lock")));
      const ms = xacFormatMs((sysTimeNs() - t0));
      if (al_truthy(locked)) {
        xacReleaseStartLock(lockdir);
      }
      if ((head(res) === null)) {
        return xacErrOpts(opts, "daemon-stop", tail(res), 1n, t0);
      } else {
        if (al_truthy((opts.get("json") ?? null))) {
          print(bytesConcat(["{\"ok\":true,\"stage\":\"daemon-stop\",\"dir\":", xacJsonStr(ddir), ",\"ms\":", ms, "}"]));
        } else {
          print(("Daemon stopped (dir=" + ddir + ") in " + ms + " ms"));
        }
        return 0n;
      }
    })()
  );
}

/** Handle --daemon-status: verify socket ownership, probe (ping), and report running/stopped status. */
/** @param {XacOpts} opts @param {bigint} t0 @caps (!io !fs !net !exec !try) @returns {bigint} */
function xacDoDaemonStatus(opts, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "daemon-status", e, 1n, t0)),
    (ddir(xacResolveDaemonDir(opts, null)))(),
    (() => {
      const sock = xacPathJoin(ddir, "alien.sock");
      const sockSt = xacCheckDaemonSock(ddir, sock);
      if (al_equal(sockSt, "untrusted")) {
        return xacErrOpts(opts, "daemon-status", "untrusted daemon socket ownership or symlink", 1n, t0);
      } else {
        const r = (al_equal(sockSt, "ok") ? xacUxRpcControl(sock, "(ping)") : cons(null, "missing"));
        const running = (al_truthy(head(r)) ? al_equal(tail(r), "PONG") : null);
        if (al_truthy((opts.get("json") ?? null))) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"daemon-status\",\"running\":",
                (al_truthy(running) ? "true" : "false"),
                ",\"sock\":",
                xacJsonStr(sock),
                ",\"dir\":",
                xacJsonStr(ddir),
                "}"
              ]
            )
          );
        } else if (al_truthy(running)) {
          print(("Daemon running (sock=" + sock + ", dir=" + ddir + ")"));
        } else {
          print(("Daemon stopped (dir=" + ddir + ")"));
        }
        return 0n;
      }
    })()
  );
}

/** True when .gitattributes exists via lstat but is a symlink or not a regular file. */
/** @caps (!fs-ro !try) @returns {boolean} */
function xacGitattributesUnsafeP() {
  const st = xacTryLstat(".gitattributes");
  return (al_bool((!(st === null))) && al_bool((!((nth(2n, st) & 61440n) === 32768n))));
}

/**
 * The new content is built in a fresh O_EXCL temp file (mktemp) in the same directory and
 * rename(2)d over .gitattributes, so a symlink/hardlink swapped in at .gitattributes is
 * replaced, never written through.  Preserves the original mode; refuses a read-only file.
 * Returns the sys-exec result (rc out err); rc 0 = success.
 */
/** @param {string} attrLine @caps !exec @returns {readonly unknown[]} */
function xacEnsureGitattributes(attrLine) {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      ("PATH=/usr/bin:/bin; " + xacShPortableFns() + "if [ -L .gitattributes ]; then exit 1; fi; if [ -e .gitattributes ] && grep -qxF -- \"$1\" .gitattributes 2>/dev/null; then exit 0; fi; if [ -e .gitattributes ] && [ ! -w .gitattributes ]; then echo \".gitattributes is not writable\" >&2; exit 1; fi; t=$(mktemp ./.gitattributes.XXXXXX) || exit 1; if [ -f .gitattributes ]; then cat .gitattributes > \"$t\" || { rm -f \"$t\"; exit 1; }; if [ -s \"$t\" ] && [ \"$(tail -c 1 \"$t\" | od -An -tx1 | tr -d ' ')\" != 0a ]; then printf '\\n' >> \"$t\"; fi; fi; printf '%s\\n' \"$1\" >> \"$t\" && { if [ -f .gitattributes ]; then cp_mode .gitattributes \"$t\"; else chmod -- 644 \"$t\"; fi; } && mv_t \"$t\" .gitattributes || { rm -f \"$t\"; exit 1; }"),
      "_",
      attrLine
    ],
    ""
  );
  return ex;
}

/** Check whether the current working directory is inside a Git work tree. */
/** @caps !exec @returns {boolean} */
function xacInGitWorkTreeP() {
  const ex = sysExec(
    [
      "/bin/sh",
      "-c",
      "PATH=/usr/bin:/bin; [ \"$(git rev-parse --is-inside-work-tree 2>/dev/null)\" = true ]"
    ],
    ""
  );
  return al_bool((nth(0n, ex) === 0n));
}

/** Handle --setup-git-diff: configure diff.alien.textconv with a canonical render path and safely update .gitattributes. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoSetupGitDiff(opts, selfDir, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "setup-git-diff", e, 1n, t0)),
    (renderBin0(xacResolveRenderBin(opts, selfDir)))(),
    (() => {
      const renderBin = xacRealpath(renderBin0);
      const lang = (opts.get("setup-git-diff") ?? null);
      const textconv = (xacShQuote(renderBin) + " --lang " + xacShQuote(lang) + " --file");
      const attrLine = "*.aln diff=alien";
      const dry = al_bool((!((opts.get("dry-run") ?? null) === null)));
      if (((renderBin === null) || (!al_truthy(xacAbsPathP(renderBin))))) {
        return xacErrOpts(
          opts,
          "setup-git-diff",
          ("refusing to store a non-absolute render path in git config: " + renderBin0),
          1n,
          t0
        );
      } else if (al_truthy(xacGitattributesUnsafeP())) {
        return xacErrOpts(
          opts,
          "setup-git-diff",
          ".gitattributes is a symlink or not a regular file; refusing to modify it",
          1n,
          t0
        );
      } else if (((!al_truthy(dry)) && (!al_truthy(xacInGitWorkTreeP())))) {
        return xacErrOpts(
          opts,
          "setup-git-diff",
          "not inside a git work tree (run --setup-git-diff from within a git repository); nothing was written",
          1n,
          t0
        );
      } else if (al_truthy(dry)) {
        const ms = xacFormatMs((sysTimeNs() - t0));
        if (al_truthy((opts.get("json") ?? null))) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":true,\"lang\":",
                xacJsonStr(lang),
                ",\"config_key\":\"diff.alien.textconv\"",
                ",\"textconv\":",
                xacJsonStr(textconv),
                ",\"attr\":",
                xacJsonStr(attrLine),
                ",\"ms\":",
                ms,
                "}"
              ]
            )
          );
        } else {
          print(("Would run: git config diff.alien.textconv \"" + textconv + "\""));
          print(("Would ensure .gitattributes contains: " + attrLine));
        }
        return 0n;
      } else {
        const ga = xacEnsureGitattributes(attrLine);
        if ((!(nth(0n, ga) === 0n))) {
          return xacErrOpts(
            opts,
            "setup-git-diff",
            xacPickErrMsg(nth(1n, ga), nth(2n, ga), "failed to update .gitattributes"),
            1n,
            t0
          );
        } else {
          const ex = sysExec(["git", "config", "diff.alien.textconv", textconv], "");
          const rc = nth(0n, ex);
          const out = nth(1n, ex);
          const err = nth(2n, ex);
          if ((!(rc === 0n))) {
            return xacErrOpts(
              opts,
              "setup-git-diff",
              xacPickErrMsg(out, err, "git config diff.alien.textconv failed"),
              xacNormRc(rc),
              t0
            );
          } else {
            const ms = xacFormatMs((sysTimeNs() - t0));
            if (al_truthy((opts.get("json") ?? null))) {
              print(
                bytesConcat(
                  [
                    "{\"ok\":true,\"stage\":\"setup-git-diff\",\"dry_run\":false,\"lang\":",
                    xacJsonStr(lang),
                    ",\"config_key\":\"diff.alien.textconv\"",
                    ",\"textconv\":",
                    xacJsonStr(textconv),
                    ",\"attr\":",
                    xacJsonStr(attrLine),
                    ",\"ms\":",
                    ms,
                    "}"
                  ]
                )
              );
            } else {
              print(("Configured git diff.alien.textconv -> " + textconv));
              print(("Ensured .gitattributes contains: " + attrLine));
            }
            return 0n;
          }
        }
      }
    })()
  );
}

/** Reject --caps and --check-contracts when invoked in a mode that does not enforce them. */
/** @param {XacOpts} opts @param {string} mode @returns {unknown} */
function xacUnsupportedSecFlagsErr(opts, mode) {
  if ((!((opts.get("caps") ?? null) === null))) {
    return (mode + " does not support --caps");
  } else if (al_truthy((opts.get("check-contracts") ?? null))) {
    return (mode + " does not support --check-contracts");
  } else {
    return null;
  }
}

/**
 * Reject compiler flags (--caps, --check-contracts, --shake, --profile, --trace, --minos, --sdk-version, --lib-prefix,
 * or non-x86-64-linux --acr) unsupported by XAO linker mode.
 */
/** @param {XacOpts} opts @param {string} mode @returns {unknown} */
function xacUnsupportedXaoFlagsErr(opts, mode) {
  const secErr = xacUnsupportedSecFlagsErr(opts, mode);
  if ((!(secErr === null))) {
    return secErr;
  } else if ((al_truthy((opts.get("acr") ?? null)) && (!(al_equal(xacXaoLinkTarget(opts), "x86_64-linux"))))) {
    return (mode + " does not support --acr for non-x86-64-linux targets");
  } else if ((al_truthy((opts.get("acr") ?? null)) && al_truthy((opts.get("acr-rt-qos") ?? null)))) {
    return (mode + " does not support --acr-rt-qos");
  } else if (al_truthy((opts.get("shake") ?? null))) {
    return (mode + " does not support --shake");
  } else if (al_truthy((opts.get("profile") ?? null))) {
    return (mode + " does not support --profile / --profile-json");
  } else if ((!((opts.get("trace") ?? null) === null))) {
    return (mode + " does not support --trace");
  } else if ((!((opts.get("minos") ?? null) === null))) {
    return (mode + " does not support --minos");
  } else if ((!((opts.get("sdk-version") ?? null) === null))) {
    return (mode + " does not support --sdk-version");
  } else if ((!((opts.get("lib-prefix") ?? null) === null))) {
    return (mode + " does not support --lib-prefix");
  } else if ((!((opts.get("lib-tc") ?? null) === null))) {
    return (mode + " does not support --lib-tc");
  } else if (al_truthy((opts.get("win64-leaf-tier2") ?? null))) {
    return (mode + " does not support --win64-leaf-tier2");
  } else if (al_truthy((opts.get("freestanding") ?? null))) {
    return (mode + " does not support --freestanding");
  } else {
    return null;
  }
}

/** Build the Alien expression that unpacks validated --args and appends optional --file-arg/--aln-file-arg values. */
/** @param {unknown} fargSnap @param {boolean} hasLfarg @returns {string} */
function xacSjitArgsExpr(fargSnap, hasLfarg) {
  const e0 = "(if (and (pairp raw-args) (null (cdr raw-args)) (let ((a0 (car raw-args))) (or (null a0) (and (pairp a0) (xac-proper-list-p a0))))) (car raw-args) (error \"invalid --args: expected single proper list\"))";
  const e1 = (
    (fargSnap === null)
      ? e0
      : ("(append " + e0 + " (list (read-file " + xacLispStr(fargSnap) + ")))")
  );
  const e2 = ((hasLfarg === null) ? e1 : ("(append " + e1 + " (list lfval))"));
  return e2;
}

/** Generate the temporary Alien driver module invoking xa-jit-sandbox or xa-jit-sandbox-isolated (Tier-2 seccomp). */
/** @param {unknown} fargSnap @param {boolean} hasLfarg @param {string} fnName @param {string} capsStr @param {string} maxBytes @param {string} maxSteps @param {string} timeoutMs @param {boolean} safeJit @returns {string} */
function xacSjitDriverSrc(fargSnap, hasLfarg, fnName, capsStr, maxBytes, maxSteps, timeoutMs, safeJit) {
  const argsExpr = xacSjitArgsExpr(fargSnap, hasLfarg);
  const hdr = ((al_truthy(safeJit) && al_truthy(hasLfarg)) ? "(xac-safe-jit-run b c r)" : (al_truthy(safeJit) ? "(xac-safe-jit-run b r)" : (al_truthy(hasLfarg) ? "(xac-safe-jit-run a b c r)" : "(xac-safe-jit-run a b r)")));
  const progParam = (al_truthy(safeJit) ? "(src-str str)" : "(forms (list a))");
  const params = (
    al_truthy(hasLfarg)
      ? ("(" + progParam + " (raw-args (list (list b))) (lfval (list c)))")
      : ("(" + progParam + " (raw-args (list (list b))))")
  );
  const capsAnn = ((fargSnap === null) ? "!jit" : "(!jit !fs-ro)");
  const sbCall = (
    al_truthy(safeJit)
      ? ("(xa-jit-sandbox-isolated src-str " + xacLispStr(fnName) + " args \"none\" " + maxBytes + " " + maxSteps + " " + timeoutMs + ")")
      : ("(xa-jit-sandbox forms " + xacLispStr(fnName) + " args " + xacLispStr(capsStr) + " " + maxBytes + " " + maxSteps + ")")
  );
  return bytesConcat(
    [
      "(def (xac-proper-list-p a) ((xs (list a))) -> bool\n",
      "  (if (null xs) t (let ((tl (cdr xs))) (if (null tl) t (if (pairp tl) (xac-proper-list-p tl) nil)))))\n",
      "(def ",
      hdr,
      " ",
      params,
      " -> r ",
      capsAnn,
      "\n",
      "  (let* ((args ",
      argsExpr,
      ")\n",
      "         (res ",
      sbCall,
      "))\n",
      "    (if (and (vecp res) (fx>= (len res) 2) (eq (at res 0) 'ok))\n",
      "      (at res 1)\n",
      "      (let ((emsg (if (and (vecp res) (fx>= (len res) 2)) (at res 1) \"sandbox execution failed\")))\n",
      "        (error (if (stringp emsg) emsg (format-sexp emsg)))))))\n"
    ]
  );
}

/** Report whether the host kernel runs natively on AArch64 (`uname -m` is aarch64 or arm64). */
/** @caps !exec @returns {boolean} */
function xacJitHostA64P() {
  const ex = sysExec(["uname", "-m"], "");
  const m = ((nth(0n, ex) === 0n) ? xacTrim(nth(1n, ex)) : "");
  return (al_equal(m, "aarch64") || al_equal(m, "arm64"));
}

/** Report whether the host OS kernel is Darwin (`uname -s` is Darwin). */
/** @caps !exec @returns {boolean} */
function xacHostDarwinP() {
  const ex = sysExec(["uname", "-s"], "");
  const s = ((nth(0n, ex) === 0n) ? xacTrim(nth(1n, ex)) : "");
  return al_equal(s, "Darwin");
}

/**
 * Report whether this CLI runs on a macOS Apple Silicon host: a zero-fork stat of the macOS SystemVersion.plist
 * gates the `uname -sm` check, so a Linux host only pays one failed stat and never forks.
 */
/** @caps (!fs-ro !exec !try) @returns {boolean} */
function xacHostMacosArm64P() {
  return (
    al_truthy(xacRegularFileP("/System/Library/CoreServices/SystemVersion.plist"))
      ? (() => {
        const ex = sysExec(["uname", "-sm"], "");
        return (al_bool((nth(0n, ex) === 0n)) && al_equal(xacTrim(nth(1n, ex)), "Darwin arm64"));
      })()
      : null
  );
}

/**
 * True when opts describe a source build (a --file/--aln-manifest input with no non-compile mode such as --fmt,
 * --lean, --verify, --emit-air or --jit-aln), the only invocations whose default target follows the host.
 */
// local
/** @param {XacOpts} opts @returns {boolean} */
function xacSourceBuildP(opts) {
  return (
    (
      al_bool((!((opts.get("file") ?? null) === null))) ||
      al_bool((!((opts.get("manifest") ?? null) === null)))
    ) &&
    (
      al_bool(((opts.get("help") ?? null) === null)) &&
      al_bool((xacActiveNonCompileFlag(opts) === null))
    )
  );
}

/**
 * Native macOS Apple Silicon host defaults: a source build without --target targets aarch64-apple-darwin, and an
 * aarch64-apple-darwin build links through host clang: --bin/--out-elf <path> becomes --link-exe <path>, and a build
 * without any output flag links a private temporary executable (`darwin-tmp-link`; run under --run or --acr, then
 * removed). Linux hosts and explicit non-Darwin targets keep their options unchanged.
 */
/** @param {XacOpts} opts @caps (!fs-ro !exec !try) @returns {XacOpts} */
function xacHostDarwinOpts(opts) {
  const tgt = (opts.get("target") ?? null);
  if (((!al_truthy(xacSourceBuildP(opts))) ||
    (!((tgt === null) || al_equal(tgt, "aarch64-apple-darwin"))) ||
    (!al_truthy(xacHostMacosArm64P())))) {
    return opts;
  } else {
    const o1 = ((tgt === null) ? mapPut(opts, "target", "aarch64-apple-darwin") : opts);
    if (al_truthy((o1.get("lib") ?? null))) {
      return o1;
    } else if (((!((o1.get("bin") ?? null) === null)) && (xacOutputModeCount(o1) === 1n))) {
      return mapPut(mapDel(o1, "bin"), "link-exe", (o1.get("bin") ?? null));
    } else if ((xacOutputModeCount(o1) === 0n)) {
      return mapPut(o1, "darwin-tmp-link", true);
    } else {
      return o1;
    }
  }
}

/** Apply `xac-host-darwin-opts` to a successful option parse, passing parse errors through unchanged. */
/** @param {XacResult<unknown>} r @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacHostDarwinResult(r) {
  if (al_truthy(head(r))) {
    return cons(true, xacHostDarwinOpts(tail(r)));
  } else {
    return r;
  }
}

/**
 * Validate a PATH-discovered helper before exec: absolute, regular, executable and free of control characters, then
 * `chk_hit`: neither it nor its directory is world-writable, every ancestor of the path and of its readlink -f target
 * passes `anc_ok`, and entries under $HOME are owned by the current user.
 */
/** @param {unknown} path @caps (!fs-ro !exec !try) @returns {boolean} */
function xacJitSafeExecP(path) {
  if (((!stringp(path)) ||
    (!al_truthy(xacAbsPathP(path))) ||
    (!al_truthy(xacRegularFileP(path))) ||
    (!al_truthy(xacExecutableP(path))) ||
    al_truthy(xacHasBadPathCtrlP(path)))) {
    return null;
  } else {
    return al_bool((nth(0n, sysExec(["/bin/sh", "-c", (xacShTrustFns() + "; chk_hit \"$1\""), "_", path], "")) === 0n));
  }
}

/**
 * Locate one qemu binary: a system bin dir or verified ~/.local/bin first, else the first vetted absolute-$PATH hit
 * (`path_hit`) that also passes `xac-jit-safe-exec-p`; nil when absent or unsafe.
 */
/** @param {string} name @caps (!fs-ro !exec !try) @returns {unknown} */
function xacJitFindQemuOne(name) {
  const q1 = xacResolveExtBin(name);
  if ((al_truthy(xacAbsPathP(q1)) && al_truthy(xacRegularFileP(q1)) && al_truthy(xacExecutableP(q1)))) {
    return q1;
  } else {
    const ex = sysExec(["/bin/sh", "-c", (xacShTrustFns() + "; path_hit \"$1\""), "_", name], "");
    const q2 = ((nth(0n, ex) === 0n) ? nth(1n, ex) : null);
    if (al_truthy(xacJitSafeExecP(q2))) {
      return q2;
    } else {
      return null;
    }
  }
}

/** Locate qemu-aarch64 (or qemu-aarch64-static) used to run AArch64 compiler binaries on non-AArch64 hosts. */
/** @caps (!fs-ro !exec !try) @returns {unknown} */
function xacJitFindQemu() {
  const q1 = xacJitFindQemuOne("qemu-aarch64");
  if ((!(q1 === null))) {
    return q1;
  } else {
    return xacJitFindQemuOne("qemu-aarch64-static");
  }
}

/** Read a little-endian u16 at `off` of a raw byte string. */
/** @param {bigint} off @returns {bigint} */
function xacJitU16At(raw, off) {
  return (al_at(raw, off) | al_wrap((al_at(raw, al_wrap((off + 1n))) << 8n)));
}

/** Read a little-endian u64 at `off`, returning -1 for values >= 2^60 (never valid ELF offsets or sizes here). */
/** @param {bigint} off @returns {bigint} */
function xacJitU64At(raw, off) {
  const lo = bytesU32At(raw, off);
  const hi = bytesU32At(raw, al_wrap((off + 4n)));
  if ((hi < 268435456n)) {
    return al_wrap((lo + al_wrap((hi << 32n))));
  } else {
    return -1n;
  }
}

/** Round a note field size up to the ELF 4-byte note alignment. */
/** @param {bigint} n @returns {bigint} */
function xacJitAlign4(n) {
  const r = (n & 3n);
  if ((r === 0n)) {
    return n;
  } else {
    return al_wrap((n + al_wrap((4n - r))));
  }
}

/**
 * Collect `(file-start . file-end)` ranges of non-empty PT_LOAD segments, or 'invalid when any PT_LOAD lies
 * outside the file or has memsz < filesz.
 */
/** @param {bigint} flen @param {bigint} phoff @param {bigint} i @param {bigint} phnum */
function xacJitCollectLoads(raw, flen, phoff, i, phnum, acc) {
  if ((i >= phnum)) {
    return acc;
  } else {
    const ph = al_wrap((phoff + al_wrap((i * 56n))));
    const pty = bytesU32At(raw, ph);
    if ((pty === 1n)) {
      const poff = xacJitU64At(raw, al_wrap((ph + 8n)));
      const pfsz = xacJitU64At(raw, al_wrap((ph + 32n)));
      const pmsz = xacJitU64At(raw, al_wrap((ph + 40n)));
      if (((poff < 0n) ||
        (pfsz < 0n) ||
        (pmsz < pfsz) ||
        (poff > flen) ||
        (pfsz > al_wrap((flen - poff))))) {
        return sym("invalid");
      } else {
        return xacJitCollectLoads(raw, flen, phoff, al_wrap((i + 1n)), phnum, ((pfsz > 0n) ? cons(cons(poff, al_wrap((poff + pfsz))), acc) : acc));
      }
    } else {
      return xacJitCollectLoads(raw, flen, phoff, al_wrap((i + 1n)), phnum, acc);
    }
  }
}

/** True iff the file range [lo, hi) lies entirely inside one collected PT_LOAD range. */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xacJitInLoadsP(lo, hi, loads) {
  if ((loads === null)) {
    return null;
  } else if (((lo >= head(head(loads))) && (hi <= tail(head(loads))))) {
    return true;
  } else {
    return xacJitInLoadsP(lo, hi, tail(loads));
  }
}

/**
 * Walk the ELF notes in [pos, end) for the `ALIEN_AIR_1` JIT capability note (type 0x41495201) whose descriptor
 * matches the ELF machine: 'm4b-x64-jit (EM_X86_64) or 'a64-air-jit (EM_AARCH64); nil if none is present.
 */
/** @param {bigint} pos @param {bigint} end @param {bigint} emach @returns {unknown} */
function xacJitScanNoteEntries(raw, pos, end, emach) {
  if ((al_wrap((pos + 12n)) > end)) {
    return null;
  } else {
    const nsz = bytesU32At(raw, pos);
    const dsz = bytesU32At(raw, al_wrap((pos + 4n)));
    const nty = bytesU32At(raw, al_wrap((pos + 8n)));
    if (((nsz > 1024n) || (dsz > 4096n))) {
      return null;
    } else {
      const npad = xacJitAlign4(nsz);
      const dpad = xacJitAlign4(dsz);
      const nxt = al_wrap((al_wrap((pos + 12n)) + al_wrap((npad + dpad))));
      if (((nxt <= pos) || (nxt > end))) {
        return null;
      } else if (((nty === 1095324161n) &&
        (nsz === 12n) &&
        (dsz === 16n) &&
        al_equal(al_sub(raw, al_wrap((pos + 12n)), al_wrap((pos + 24n))), ("ALIEN_" + "AIR_1" + bytesByte(0n))))) {
        const desc = al_sub(raw, al_wrap((pos + 24n)), al_wrap((pos + 40n)));
        if (((emach === 62n) && al_equal(desc, ("M4B_X64_" + "JIT_V01" + bytesByte(0n))))) {
          return sym("m4b-x64-jit");
        } else if (((emach === 183n) && al_equal(desc, ("A64_AIR_" + "JIT_V01" + bytesByte(0n))))) {
          return sym("a64-air-jit");
        } else {
          return xacJitScanNoteEntries(raw, nxt, end, emach);
        }
      } else {
        return xacJitScanNoteEntries(raw, nxt, end, emach);
      }
    }
  }
}

/** Scan every PT_NOTE program header lying inside a PT_LOAD segment for the AIR JIT capability note. */
/** @param {bigint} flen @param {bigint} phoff @param {bigint} i @param {bigint} phnum @param {bigint} emach @returns {unknown} */
function xacJitScanNotePhdrs(raw, flen, phoff, i, phnum, loads, emach) {
  if ((i >= phnum)) {
    return null;
  } else {
    const ph = al_wrap((phoff + al_wrap((i * 56n))));
    const pty = bytesU32At(raw, ph);
    if ((pty === 4n)) {
      const poff = xacJitU64At(raw, al_wrap((ph + 8n)));
      const pfsz = xacJitU64At(raw, al_wrap((ph + 32n)));
      const pmsz = xacJitU64At(raw, al_wrap((ph + 40n)));
      const hit = (
        ((poff >= 64n) &&
          (pfsz >= 12n) &&
          (pfsz <= 65536n) &&
          (pmsz >= pfsz) &&
          (poff <= flen) &&
          (pfsz <= al_wrap((flen - poff))) &&
          al_truthy(xacJitInLoadsP(poff, al_wrap((poff + pfsz)), loads)))
          ? xacJitScanNoteEntries(raw, poff, al_wrap((poff + pfsz)), emach)
          : null
      );
      if ((!(hit === null))) {
        return hit;
      } else {
        return xacJitScanNotePhdrs(raw, flen, phoff, al_wrap((i + 1n)), phnum, loads, emach);
      }
    } else {
      return xacJitScanNotePhdrs(raw, flen, phoff, al_wrap((i + 1n)), phnum, loads, emach);
    }
  }
}

/**
 * Structurally inspect a static ELF64 LE executable (ET_EXEC, EV_CURRENT, 64-byte header) and return (e_machine .
 * note-kind) where note-kind is the AIR JIT capability found via PT_NOTE (or nil); (0 . nil) for unreadable, non-ELF
 * or malformed files. Marker bytes appended to a file or stored in user data never count: only a bounded PT_NOTE
 * inside a PT_LOAD does.
 */
/** @param {string} path @caps (!fs-ro !try) @returns {[bigint, unknown]} */
function xacJitInspectBin(path) {
  if (((!al_truthy(xacRegularFileP(path))) || (xacFileSize(path) > 268435456n))) {
    return cons(0n, null);
  } else {
    const tr = xaTry(
      (() => {
        return mmapFile(path);
      })
    );
    if ((vecp(tr) && (al_len(tr) >= 2n) && al_eq(al_at(tr, 0n), sym("ok")))) {
      const raw = al_at(tr, 1n);
      const flen = (stringp(raw) ? al_len(raw) : 0n);
      if (((flen >= 64n) &&
        (al_at(raw, 0n) === 127n) &&
        (al_at(raw, 1n) === 69n) &&
        (al_at(raw, 2n) === 76n) &&
        (al_at(raw, 3n) === 70n) &&
        (al_at(raw, 4n) === 2n) &&
        (al_at(raw, 5n) === 1n) &&
        (al_at(raw, 6n) === 1n))) {
        const etype = xacJitU16At(raw, 16n);
        const emach = xacJitU16At(raw, 18n);
        const phoff = xacJitU64At(raw, 32n);
        const phent = xacJitU16At(raw, 54n);
        const phnum = xacJitU16At(raw, 56n);
        if (((etype === 2n) &&
          (bytesU32At(raw, 20n) === 1n) &&
          (xacJitU16At(raw, 52n) === 64n) &&
          (phent === 56n) &&
          (phnum >= 1n) &&
          (phnum <= 128n) &&
          (phoff >= 64n) &&
          (phoff <= flen) &&
          (al_wrap((phnum * 56n)) <= al_wrap((flen - phoff))))) {
          const loads = xacJitCollectLoads(raw, flen, phoff, 0n, phnum, null);
          if ((al_eq(loads, sym("invalid")) || (loads === null))) {
            return cons(0n, null);
          } else {
            return cons(emach, xacJitScanNotePhdrs(raw, flen, phoff, 0n, phnum, loads, emach));
          }
        } else {
          return cons(0n, null);
        }
      } else {
        return cons(0n, null);
      }
    } else {
      return cons(0n, null);
    }
  }
}

/**
 * Resolve the JIT compiler: an explicit --compiler wins; otherwise prefer an `alt-name` build (e.g.
 * alien-compiler-a64) next to the CLI's real executable, or on an absolute $PATH entry when it passes
 * `xac-jit-safe-exec-p`, before the default alien-compiler.
 */
/** @param {XacOpts} opts @param {string} selfDir @param {unknown} altName @caps (!fs-ro !exec !try) @returns {XacResult<string>} */
function xacJitResolveCompFor(opts, selfDir, altName) {
  if ((((opts.get("compiler") ?? null) === null) && stringp(altName))) {
    const sib = xacProbeExec(xacJoinAll(xacRealSelfDir(selfDir), [altName]));
    const hit = (
      (sib === null)
        ? (() => {
          const ph = xacWhich(altName);
          if (al_truthy(xacJitSafeExecP(ph))) {
            return ph;
          } else {
            return null;
          }
        })()
        : sib
    );
    if ((hit === null)) {
      return xacResolveCompiler(opts, selfDir);
    } else {
      return cons(true, hit);
    }
  } else {
    return xacResolveCompiler(opts, selfDir);
  }
}

/**
 * Absolute, symlink-resolved form of a compiler path for running it under qemu-aarch64, whose option parser would
 * otherwise take a relative path such as `-x/comp` for a flag; the path itself when it cannot be resolved.
 */
/** @param {string} comp @caps (!fs-ro !try) @returns {string} */
function xacJitAbsComp(comp) {
  const rp = xacRealpath(comp);
  if ((stringp(rp) && al_truthy(xacAbsPathP(rp)))) {
    return rp;
  } else {
    return comp;
  }
}

/**
 * Resolve how to run a --jit-aln compiler as (exec-prefix . compiler): AArch64 targets need an AArch64 AIR binary
 * carrying the A64 JIT note (through qemu-aarch64 off-host); x86-64 needs a compiler carrying the M4B x86-64 JIT note.
 */
/** @param {XacOpts} opts @param {string} selfDir @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacJitResolveRunner(opts, selfDir) {
  if (al_truthy(xacA64TargetP(opts))) {
    const hostA64 = xacJitHostA64P();
    const qbin = (al_truthy(hostA64) ? null : xacJitFindQemu());
    if (((!al_truthy(hostA64)) && (qbin === null))) {
      return cons(null, "--jit-aln --target aarch64-linux requires qemu-aarch64 on this host (not found)");
    } else {
      const cr = xacJitResolveCompFor(opts, selfDir, "alien-compiler-a64");
      if ((head(cr) === null)) {
        return cr;
      } else {
        const comp = tail(cr);
        const info = xacJitInspectBin(comp);
        if (al_eq(tail(info), sym("a64-air-jit"))) {
          if ((qbin === null)) {
            return cons(true, cons(null, comp));
          } else {
            return cons(true, cons([qbin], xacJitAbsComp(comp)));
          }
        } else if ((head(info) === 183n)) {
          return cons(
            null,
            ("--jit-aln --target aarch64-linux requires a JIT-capable AArch64 AIR compiler binary (missing A64 AIR JIT ELF note in: " + comp + ")")
          );
        } else {
          return cons(
            null,
            ("--jit-aln --target aarch64-linux requires an AArch64 AIR compiler binary (pass --compiler <aarch64-compiler>; got non-AArch64 binary: " + comp + ")")
          );
        }
      }
    }
  } else {
    const cr = xacResolveCompiler(opts, selfDir);
    if ((head(cr) === null)) {
      return cr;
    } else {
      const comp = tail(cr);
      if (al_eq(tail(xacJitInspectBin(comp)), sym("m4b-x64-jit"))) {
        return cons(true, cons(null, comp));
      } else {
        return cons(
          null,
          ("--jit-aln requires a JIT-capable x86-64 compiler binary (missing M4B x86-64 JIT ELF note in: " + comp + ")")
        );
      }
    }
  }
}

/**
 * Snapshot inputs into a private temp dir, execute the generated Tier-1/Tier-2 JIT sandbox driver (behind `exec-pfx`,
 * e.g. qemu-aarch64, when non-nil), and format output.
 */
/** @param {XacOpts} opts @param {XacStrlist} execPfx @param {string} compiler @param {string} jitPath @param {readonly unknown[]} ioPack @param {string} fnName @param {string} capsStr @param {string} maxBytes @param {string} maxSteps @param {string} timeoutMs @param {boolean} safeJit @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacSjitRunDriver(opts, execPfx, compiler, jitPath, ioPack, fnName, capsStr, maxBytes, maxSteps, timeoutMs, safeJit, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "jit", e, 1n, t0)),
    tmpDir(xacMktempDir("xa_cli_sjit"))(),
    (() => {
      const inputPath = xacPathJoin(tmpDir, "input.aln");
      const driverPath = xacPathJoin(tmpDir, "driver.aln");
      const src = nth(0n, ioPack);
      const argsSrc = nth(1n, ioPack);
      const argsBody = (
        al_truthy(argsSrc)
          ? (() => {
            const sb = xacSkipShebang(argsSrc, al_len(argsSrc));
            if ((sb > 0n)) {
              return al_sub(argsSrc, sb, al_len(argsSrc));
            } else {
              return argsSrc;
            }
          })()
          : null
      );
      const fargData = nth(2n, ioPack);
      const lfargData = nth(3n, ioPack);
      const wrappedArgs = (al_truthy(argsBody) ? ("((" + argsBody + "\n))") : "((nil))");
      const hasFarg = al_bool((!(fargData === null)));
      const hasLfarg = al_bool((!(lfargData === null)));
      const fargSnap = (al_truthy(hasFarg) ? xacPathJoin(tmpDir, "file_arg.dat") : null);
      const lfargSnap = (al_truthy(hasLfarg) ? xacPathJoin(tmpDir, "aln_file_arg.aln") : null);
      const _w1 = writeFile(inputPath, src);
      const _w1b = (al_truthy(hasFarg) ? writeFile(fargSnap, fargData) : null);
      const _w1c = (al_truthy(hasLfarg) ? writeFile(lfargSnap, lfargData) : null);
      const drv = xacSjitDriverSrc(fargSnap, hasLfarg, fnName, capsStr, maxBytes, maxSteps, timeoutMs, safeJit);
      const _w3 = writeFile(driverPath, drv);
      const inFlag = (al_truthy(safeJit) ? "--file-arg" : "--aln-file-arg");
      const r0 = reverse(
        append(
          execPfx,
          [
            compiler,
            "--jit-aln",
            driverPath,
            "--call",
            "xac-safe-jit-run",
            inFlag,
            inputPath,
            "--args",
            wrappedArgs
          ]
        )
      );
      const r0b = (al_truthy(hasLfarg) ? xacPushOptKv(r0, "--aln-file-arg", lfargSnap) : r0);
      const r1 = xacPushOptFlag(r0b, "--raw", (opts.get("raw") ?? null));
      const r2 = xacPushOptFlag(r1, "--format-program", (opts.get("format-program") ?? null));
      const r3 = xacPushOptFlag(r2, "--gc-stats", (opts.get("gc-stats") ?? null));
      const gcszS = (opts.get("gc-size") ?? null);
      const r4 = (al_truthy(xacPosUintStr(gcszS)) ? xacPushOptKv(r3, "--gc-size", gcszS) : r3);
      const r5 = xacPushOptFlag(r4, "--no-typecheck", (opts.get("no-typecheck") ?? null));
      const r6 = xacPushOptFlag(r5, "--strict-types", (opts.get("strict-types") ?? null));
      const cmd = reverse(r6);
      const ex = sysExec(cmd, "");
      const _rm = xacRmTempDir(tmpDir);
      const rc = nth(0n, ex);
      const out = nth(1n, ex);
      const err = nth(2n, ex);
      const nrc = xacNormRc(rc);
      const modeS = (al_truthy(safeJit) ? "safe-jit" : "sandbox");
      if (al_truthy((opts.get("json") ?? null))) {
        if ((rc === 0n)) {
          print(
            bytesConcat(
              [
                "{\"ok\":true,\"stage\":\"jit\",\"mode\":",
                xacJsonStr(modeS),
                ",\"file\":",
                xacJsonStr(jitPath),
                ",\"fn\":",
                xacJsonStr(fnName),
                ",\"stdout\":",
                xacJsonStr(out),
                ",\"stderr\":",
                xacJsonStr(err),
                ",\"rc\":0,\"ms\":",
                xacFormatMs((sysTimeNs() - t0)),
                "}"
              ]
            )
          );
          return 0n;
        } else {
          return xacEmitJsonErrFn("jit", xacPickErrMsg(out, err, "JIT sandbox execution failed"), fnName, nrc, t0);
        }
      } else {
        xacForwardIo(out, err);
        return nrc;
      }
    })()
  );
}

/** Handle --jit-aln with --sandbox or --safe-jit: enforce size/limit/caps guards, read inputs, and launch the sandbox driver. */
/** @param {XacOpts} opts @param {string} selfDir @param {boolean} safeJit @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoJitSandboxed(opts, selfDir, safeJit, t0) {
  const capsStr = al_map_get_or(opts, "caps", "none");
  const maxBytes = al_map_get_or(opts, "max-bytes", "4194304");
  const maxSteps = al_map_get_or(opts, "max-steps", "1000000");
  const timeoutMs = al_map_get_or(opts, "timeout-ms", "5000");
  const fnName = al_map_get_or(opts, "run", "main");
  const jitPath = (opts.get("jit-aln") ?? null);
  const argsRaw = (opts.get("args") ?? null);
  const farg = (opts.get("file-arg") ?? null);
  const lfarg = (opts.get("aln-file-arg") ?? null);
  if (al_truthy((opts.get("check-contracts") ?? null))) {
    return xacErrOpts(opts, "jit", "--jit-aln --sandbox/--safe-jit does not support --check-contracts", 1n, t0);
  } else if ((al_truthy(safeJit) && (!(al_equal(capsStr, "none"))))) {
    return xacErrOpts(opts, "jit", "--safe-jit requires --caps none (fail closed)", 1n, t0);
  } else if ((!(al_truthy(xacEvalLimitOkP(maxBytes)) &&
    al_truthy(xacEvalLimitOkP(maxSteps)) &&
    al_truthy(xacEvalLimitOkP(timeoutMs))))) {
    return xacErrOpts(
      opts,
      "jit",
      "--max-bytes, --max-steps, and --timeout-ms must be positive decimal integers (at most 18 digits)",
      1n,
      t0
    );
  } else if (((al_len(fnName) === 0n) ||
    al_truthy(xacHasBadCtrlP(fnName)) ||
    al_truthy(xacHasBadCtrlP(capsStr)) ||
    al_truthy(xacHasBadCtrlP(jitPath)) ||
    al_truthy(xacHasBadCtrlP(argsRaw)) ||
    al_truthy(xacHasBadCtrlP(farg)) ||
    al_truthy(xacHasBadCtrlP(lfarg)))) {
    return xacErrOpts(opts, "jit", "unsafe control character or empty function name in safe-jit input", 1n, t0);
  } else if (((!(argsRaw === null)) && (al_len(argsRaw) > 1048576n))) {
    return xacErrOpts(opts, "jit", "--args exceeds 1048576 byte limit", 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(jitPath)))) {
    return xacErrOpts(opts, "jit", ("JIT input file not found: " + jitPath), 1n, t0);
  } else if ((xacFileSize(jitPath) > 1048576n)) {
    return xacErrOpts(opts, "jit", ("JIT input file exceeds 1048576 byte limit: " + jitPath), 1n, t0);
  } else if (((!(farg === null)) && ((!al_truthy(xacRegularFileP(farg))) || (xacFileSize(farg) > 1048576n)))) {
    return xacErrOpts(opts, "jit", ("--file-arg missing or exceeds 1048576 byte limit: " + farg), 1n, t0);
  } else if (((!(lfarg === null)) &&
    ((!al_truthy(xacRegularFileP(lfarg))) || (xacFileSize(lfarg) > 1048576n)))) {
    return xacErrOpts(opts, "jit", ("--aln-file-arg missing or exceeds 1048576 byte limit: " + lfarg), 1n, t0);
  } else {
    return xacLetOkWith(
      e(xacErrOpts(opts, "jit", e, 1n, t0)),
      argsSrc(xacValidateArgs(argsRaw))(
        runner(xacJitResolveRunner(opts, selfDir)),
        src(xacTryReadFile(jitPath)),
        fargData(((farg === null) ? cons(true, null) : xacTryReadFile(farg))),
        lfargData(((lfarg === null) ? cons(true, null) : xacTryReadFile(lfarg)))
      ),
      ((al_len(src) > 1048576n) ? xacErrOpts(opts, "jit", ("JIT input file exceeds 1048576 byte limit: " + jitPath), 1n, t0) : (((!(fargData === null)) && (al_len(fargData) > 1048576n)) ? xacErrOpts(opts, "jit", ("--file-arg exceeds 1048576 byte limit: " + farg), 1n, t0) : (((!(lfargData === null)) && (al_len(lfargData) > 1048576n)) ? xacErrOpts(opts, "jit", ("--aln-file-arg exceeds 1048576 byte limit: " + lfarg), 1n, t0) : xacSjitRunDriver(opts, head(runner), tail(runner), jitPath, [src, argsSrc, fargData, lfargData], fnName, capsStr, maxBytes, maxSteps, timeoutMs, safeJit, t0))))
    );
  }
}

/**
 * Handle --jit-aln: validate the target (x86-64, or aarch64-linux through qemu off-host), then route --sandbox/--safe-jit to the
 * sandboxed driver or direct JIT; --fp-contract=fast is rejected for every JIT mode (no JIT frontend stamps it; off is its behavior).
 */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoJit(opts, selfDir, t0) {
  const safeJit = al_bool((!((opts.get("safe-jit") ?? null) === null)));
  const sandbox = al_bool((!((opts.get("sandbox") ?? null) === null)));
  const a64 = xacA64TargetP(opts);
  if (al_equal((opts.get("fp-contract") ?? null), "fast")) {
    return xacErrOpts(
      opts,
      "jit",
      "--jit-aln does not support --fp-contract=fast (including --sandbox, --safe-jit, and --target aarch64-linux); use --fp-contract=off, or compile an ELF, XAO, or object build",
      1n,
      t0
    );
  } else if ((!((opts.get("bench") ?? null) === null))) {
    return xacErrOpts(opts, "jit", "--jit-aln does not support --bench", 1n, t0);
  } else if (al_truthy((opts.get("profile") ?? null))) {
    return xacErrOpts(opts, "jit", "--jit-aln does not support --profile / --profile-json", 1n, t0);
  } else if ((!((opts.get("trace") ?? null) === null))) {
    return xacErrOpts(opts, "jit", "--jit-aln does not support --trace", 1n, t0);
  } else if (al_truthy((opts.get("format-program") ?? null))) {
    return xacErrOpts(opts, "jit", "--jit-aln does not support --format-program", 1n, t0);
  } else if ((al_truthy(a64) && al_truthy(safeJit) && (!al_truthy(xacJitHostA64P())))) {
    return xacErrOpts(
      opts,
      "jit",
      "--jit-aln --target aarch64-linux --safe-jit requires a native aarch64 host (seccomp-bpf is unsupported under qemu-aarch64; use --sandbox for Tier-1 in-process sandboxing)",
      1n,
      t0
    );
  } else if ((al_truthy(safeJit) || al_truthy(sandbox))) {
    return xacDoJitSandboxed(opts, selfDir, safeJit, t0);
  } else {
    const secErr = xacUnsupportedSecFlagsErr(opts, "--jit-aln");
    if ((!(secErr === null))) {
      return xacErrOpts(opts, "jit", secErr, 1n, t0);
    } else {
      const jitPath = (opts.get("jit-aln") ?? null);
      if ((!al_truthy(xacRegularFileP(jitPath)))) {
        return xacErrOpts(opts, "jit", ("JIT input file not found: " + jitPath), 1n, t0);
      } else {
        return xacLetOkWith(
          e(xacErrOpts(opts, "jit", e, 1n, t0)),
          (runner(xacJitResolveRunner(opts, selfDir)))(),
          xacLetTagged(
            e(xacErrOpts(opts, "jit", e, 1n, t0)),
            sym("bundled"),
            bundledPath,
            bpair,
            xacPrepareBundledFileEx(opts, jitPath, null, selfDir, runner),
            (() => {
              const mac = xacMacroCompileInput(opts, runner, bundledPath, bpair);
              const mpair = (al_eq(head(mac), sym("expanded")) ? tail(mac) : null);
              const workPath = (al_truthy(mpair) ? tail(mpair) : bundledPath);
              const compiler = tail(runner);
              const runFn = (opts.get("run") ?? null);
              const base0 = append(
                head(runner),
                (al_truthy((opts.get("no-typecheck") ?? null)) ? [compiler, "--no-typecheck", "--jit-aln", workPath] : (al_truthy((opts.get("strict-types") ?? null)) ? [compiler, "--strict-types", "--jit-aln", workPath] : [compiler, "--jit-aln", workPath]))
              );
              const base1 = ((runFn === null) ? base0 : append(base0, ["--call", runFn]));
              const cmd = xacAppendRunFlags(base1, opts);
              const ex = sysExec(cmd, "");
              const rc = nth(0n, ex);
              const out = nth(1n, ex);
              const err = nth(2n, ex);
              const nrc = xacNormRc(rc);
              xacCleanupMac(mpair);
              xacCleanupBundle(bpair);
              if (al_truthy((opts.get("json") ?? null))) {
                if ((rc === 0n)) {
                  print(
                    bytesConcat(
                      [
                        "{\"ok\":true,\"stage\":\"jit\",\"file\":",
                        xacJsonStr(jitPath),
                        ",\"stdout\":",
                        xacJsonStr(out),
                        ",\"stderr\":",
                        xacJsonStr(err),
                        ",\"rc\":0,\"ms\":",
                        xacFormatMs((sysTimeNs() - t0)),
                        "}"
                      ]
                    )
                  );
                  return 0n;
                } else {
                  return xacEmitJsonErr("jit", xacPickErrMsg(out, err, "JIT execution failed"), nrc, t0);
                }
              } else {
                xacForwardIo(out, err);
                return nrc;
              }
            })()
          )
        );
      }
    }
  }
}

