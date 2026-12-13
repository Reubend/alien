# Alien Audio DSP Design: Real-Time-Safe Audio Kernels

[Docs Index](README.md) · [Multi-Target Guide](MULTI-TARGET.md) · [AlienTouch Wave 3 (AOT precedent)](TOUCH-WAVE3.md) · [Verification & Security](verification-and-security.md) · [DSP benchmark](../bench/dsp/README.md)

Status: approved (v49), after an iterative adversarial design review that ended with three independent reviewers approving in the same round with no critical, high, or medium findings. Implementation lands in the waves of §12.

## 1. Summary

This design adds real-time-safe audio kernels for iOS and macOS (CoreAudio), Android (AAudio), and the web (AudioWorklet on `wasm32` with SIMD128).

The audio thread never runs the Alien runtime. A pure Alien compiler (`--caps none`) lowers a DSP graph to a small, statically shaped kernel program (the ADSP IR) over one preallocated memory slab. It checks the program and emits freestanding code:

- AArch64 NEON relocatable objects (Mach-O for iOS, the iOS Simulator, and macOS; ELF64 for Android), written directly by Alien.
- A `wasm32` SIMD128 module for AudioWorklet, written directly by Alien.
- A C11 translation, used as a portable fallback with weaker evidence (§2.3) and as a second oracle.

The IR has no operation that allocates, blocks, calls the operating system, or traps. For the checked IR, Lean 4 proves that every slab and constant-table access is in bounds and that every entry point executes a bounded number of operations. Audits of the emitted objects tie the machine code to that IR.

- Control threads run ordinary Alien code (graph construction, filter design, parameter changes) and may allocate.
- The audio thread runs only generated kernel code plus a small host shim.
- §2.3 states exactly what is proven, audited, tested, assumed, and only measured.
- Performance is measured against C++ comparators: JUCE `juce_dsp`, Oboe-hosted C++ callbacks, the WebRTC audio processing module, and C++ references of the same algorithms.

## 2. Goals, non-goals, evidence, and metrics

### 2.1 Goals

- **G1, kernel safety:** kernel code executes a bounded number of operations with no allocation, lock, system call, or trap (§2.3).
- **G2, targets:** iOS 17+, the iOS Simulator, and macOS 14+ (CoreAudio); Android 10+ (API 29, AAudio); and current Chromium, Firefox, and Safari releases with AudioWorklet and WebAssembly SIMD128.
- **G3, performance:** for each workload and cohort (§10.2), Alien versus the fastest measured C++ arm:
  - native ARM64: a lower median buffer-time fraction and a lower p99.99 compute duration (§2.4);
  - web: a lower median real-time factor in offline browser rendering (§2.4), and a lower p99.99 compute duration in the engine harness (Node and Bun, labeled as engine tests), because browsers do not expose per-callback timing (§10.5).
- **G4, assurance:** Lean 4 theorems (Init-only, `0 sorry`, `#print axioms` on every public theorem) over the checked IR, object audits, and differential parity across every backend.
- **G5, reuse:** build on [`lib/dsp.aln`](../lib/dsp.aln), [`lib/dsp_filter.aln`](../lib/dsp_filter.aln), [`lib/dsp_spectral.aln`](../lib/dsp_spectral.aln), [`lib/fft.aln`](../lib/fft.aln), [`lib/audio_pcm.aln`](../lib/audio_pcm.aln), [`lib/wav.aln`](../lib/wav.aln), and [`lib/acoust_room.aln`](../lib/acoust_room.aln) without editing them.
- **Performance-gap loop (this design's policy):** whenever a comparator wins a workload, profile it, improve lowering or scheduling, and re-measure. Publish any remaining gap with its measured cause, following the honest-tradeoffs rule in [`docs/WRITING-STYLE-GUIDE.md`](WRITING-STYLE-GUIDE.md#2-timelessness--big-picture-developer-metrics) and the benchmark refresh rules in [`AGENTS.md`](../AGENTS.md).

### 2.2 Non-goals (first release)

- Running general Alien code on the audio thread.
- Plugin hosting (AUv3, VST3, CLAP), DAW features, and MIDI device drivers. Events arrive from the host application.
- Changing graph topology while a stream runs. On iOS and Android, kernels are generated at app build time; parameters, tables, and events change at run time.
- Cycle-accurate worst-case execution time proofs. The proven bound counts IR operations; time is measured.
- An x86-64 SIMD backend. x86-64 runs the C11 translation for development and CI only.
- Edits to shared code: `lib/dsp*`, `lib/fft*`, `lib/audio*.aln`, `lib/acoust_*`, `src/`, `lib/touch/`, `ext/touch/`, and every cryptography module.

### 2.3 Evidence classes

Each claim belongs to exactly one class:

- **IR theorems (Lean 4):** for the checked IR of a kernel and every admitted input (`frames <= max_frames`, any event, parameter, and table values): layout fits the slab, every slab and constant-table access is in bounds, the event drain always terminates and never reads past the published ring prefix, and the operation count stays within the work bound (§6.3, §6.4). The template parts of the bounds, work, ring, and split-invariance theorems (split invariance under the assumptions of §5.4) are proved over the shared template model; that a kernel emits those templates unchanged and instantiates them with its own steps, and that packed execution equals frame-by-frame execution, are checked by the checker, not proved.
- **Direct-object audits (every AArch64 and `wasm32` object Alien emits):**
  - zero undefined symbols, so no allocator, lock, or library call;
  - no system call, breakpoint, or trap instruction;
  - every memory instruction in an audited class, with its address operands traced back to the certified IR access (§6.6);
  - control flow that matches the IR loop nest, with no intervening write to a loop bound, index, or guard operand (§6.6).
- **C11 objects (weaker):** the symbol and instruction audits of §6.5 only, plus sanitizer runs of the x86-64 host oracle (§7.2). Their bounds rest on the translation's explicit index arithmetic and on differential tests. Release notes name the C11 fallback as carrying this weaker evidence.
- **Shim tests:** shims are reviewed C, Objective-C, and JavaScript. Exercised callback paths are checked by RealtimeSanitizer on Linux and macOS (Clang 20 or newer with its runtime) or by the interposer of §6.7 on Linux, macOS, and Android emulator executables. iOS devices and browsers have no such tool; their shim paths are reviewed but untested by these checks.
- **Platform assumptions:** platform calls inside the callback path (`AudioUnitRender`, `AAudioStream_read`, `AAudioStream_getXRunCount`) and browser engine internals are assumed real-time safe as their platforms document; they are not tested here. Each stream's callbacks are assumed to be dispatched one at a time, each with its own output buffers. The slab and shim state never rely on this. Under overlapping dispatch, a capture-gap marker can land one or more callbacks late, and a callback that finds the gate held writes no samples and returns an error result (§8.6). A successful `AudioComponentInstanceDispose` (CoreAudio) or `AAudioStream_close` (AAudio) is assumed to return only after no callback invocation of that unit or stream can still run.
- **Host obligations:** valid buffers and slab (§5.6), the threading and quiescence contract (§5.6, §8.6), and page residency of code, constant tables, stack, and host buffers. Prefaulting and `mlock` reduce page-fault risk but cannot remove it.
- **Measured only:** deadlines, xruns, scheduling latency, and browser behavior. Browser engines may run garbage collection or JIT work on the audio thread outside the kernel.
- **Outside steady state:** setup (slab allocation, `init`, `table_set`, the warm-up, module compilation, worklet construction), stream reopening, and the browser `postMessage` fallback (§8.3) are excluded from audio-thread claims.

### 2.4 Metric definitions

- **Compute duration:** elapsed time from entering to leaving one kernel or host callback, on the platform's monotonic clock.
- **Buffer-time fraction:** compute duration divided by the buffer period (2.667 ms for 128 frames at 48 kHz). It is not CPU utilization.
- **Thread CPU time:** reported separately where the platform measures it (`CLOCK_THREAD_CPUTIME_ID`, Mach thread info), with its resolution.
- **Release jitter:** actual callback start minus scheduled release.
- **Completion lateness:** finish time minus deadline. A **deadline miss** is a call that finishes after its deadline; a skipped period counts as a miss and is never coalesced.
- **p99.99:** published only from at least 10^6 calls per run and at least 3 runs, with the spread across runs. Runs of 10^5 calls report p99.9 instead.
- **Real-time factor (browser):** elapsed `OfflineAudioContext` render time divided by the duration of the rendered audio, timed from a resume after an untimed setup phase (the render suspends at time 0 until the processor reports ready) to completion. On a browser where setup cannot be separated this way, the figure is labeled setup-inclusive and kept out of setup-excluded ratios. It is reported as the median across at least 5 independent renders, and it has no per-callback tail.
- **Platform glitch counters**, never presented as interchangeable:
  - *AAudio xruns* (`AAudioStream_getXRunCount`);
  - *HAL overloads* (macOS `kAudioDeviceProcessorOverload` notifications);
  - *inferred glitches* (iOS `AudioTimeStamp.mSampleTime` discontinuities between callbacks, compared only when `kAudioTimeStampSampleTimeValid` is set in `mFlags` and the value is finite; an invalid timestamp clears the baseline, and the next valid one seeds it);
  - *browser playout glitches* (only where the browser exposes playout statistics, otherwise reported as unavailable).
- Every report states its clock, timer resolution and overhead, N, and platform tier (§10.5).

## 3. Starting point

### 3.1 Existing DSP code

- [`lib/dsp.aln`](../lib/dsp.aln) is a pure facade over [`lib/dsp_filter.aln`](../lib/dsp_filter.aln) (RBJ biquads, Butterworth SOS design, TDF-II cascades, windowed-sinc FIR, polyphase resampling), [`lib/dsp_spectral.aln`](../lib/dsp_spectral.aln) (FFT overlap-add convolution, STFT, mel, MFCC, YIN), and [`lib/dsp_core.aln`](../lib/dsp_core.aln). It also provides PolyBLEP synthesis, ADSR envelopes, compression, limiting, coefficient accessors, and scalar metrics.
- Its batch transforms take whole signals in `f64-vec` values and build new output vectors. They suit offline work and serve here as `f64` reference oracles and control-plane filter design.
- [`bench/dsp/README.md`](../bench/dsp/README.md#results) measured them against C, Rust, Go, Node, and NumPy/SciPy:
  - IIR cascade: within 8% of C.
  - IIR cascade: within 11% of Rust.
  - 129-tap FIR: 4.7x slower than C (scalar, two bounds-checked loads per multiply-add, while GCC packs AVX).
  - FFT convolution: 2.7x slower than C.
  - Resampling plus mel spectrogram: 3.0x slower than C.
- [`lib/fft.aln`](../lib/fft.aln) and [`lib/fft_plan.aln`](../lib/fft_plan.aln) provide plans and transforms. [`lib/audio_pcm.aln`](../lib/audio_pcm.aln) is the PCM value layer and [`lib/wav.aln`](../lib/wav.aln) a pure WAV byte codec; benchmark drivers do the file I/O. [`lib/acoust_room.aln`](../lib/acoust_room.aln) synthesizes room impulse responses by the image-source method.
- In this design they run only on control threads and in tests: coefficient design, reference outputs, impulse responses for convolution and echo-path test vectors, and WAV encoding for benchmarks.

### 3.2 Why ordinary Alien code does not run on the audio thread

- **Thread attach:** a `--lib` object attaches a private thread context to each OS thread on that thread's first call ([`docs/MULTI-TARGET.md`](MULTI-TARGET.md#c-abi-lifecycle-functions--dlclose-quiescence-contract)). For an already initialized library, each attach maps a 128 KiB context and a 4 MiB nursery in [`rt_lib_alloc_tc_raw`](../src/xa_air_rt_pal_lib.aln#L302). CoreAudio and AAudio create their audio threads themselves, so the first callback would make those `mmap` calls.
- **Probe observations** (revision `69b03b567`, x86-64 Linux development host). Method:
  - the kernel below was built with `build/alien --file gain.aln --lib --lib-prefix probe_ -O2 --out-obj gain.o --emit-header gain.h`;
  - a C host (`cc -O2 host.c gain.o -pthread`) initialized the library on the main thread;
  - a new thread then called `probe_gain` once, and then 10^6 times on 128 frames;
  - page faults came from `getrusage(RUSAGE_THREAD)` around each phase, and the trampoline was read with `objdump -d`;
  - the figures below are the original design-time observations (revision `69b03b567`). The standalone C host and build script for both variants are now in [`bench/audio_rt/probe/`](../bench/audio_rt/probe/README.md), where re-measurements confirm the same behavior (34.1-76.3 us and 10-11 minor faults on first call, 1,024 steady-state nursery faults for the `f64` argument variant vs. 0 for constant gain, and `syscall` in both trampolines). The thread-attach behavior above stands on the source alone.

  ```lisp
  (def- gain-loop ((src int) (dst int) (i i64) (n i64) (g f64)) -> i64 !ffi
    (if (fx>= i n)
      n
      (progn
        (ffi-write-f32 dst (fx* i 4) (f64* g (ffi-read-f32 src (fx* i 4))))
        (gain-loop src dst (fx+ i 1) n g))))
  (def gain ((src int) (dst int) (n i64) (g f64)) -> i64 !ffi (gain-loop src dst 0 n g))
  (export-c "probe_gain" gain ((src c-ptr) (dst c-ptr) (n i64) (g f64)) -> i64)
  ```

  - The first call on the new thread took 16-23 us.
  - The first call on the new thread caused 10-11 page faults.
  - The disassembled `probe_gain` trampoline calls `rt_ffi_box_f64` for the `f64` argument on every call.
  - Over 10^6 calls with that argument, about 985 extra page faults first-touched the whole 4 MiB nursery.
  - With the gain folded into a constant, the trampoline has no boxing call.
  - With the gain folded into a constant, 10^6 calls caused zero page faults.
  - The trampoline contains `syscall` instructions on its error paths.
  - Each 128-frame call took 137-171 ns of scalar code.
- **No persistent state:** `--lib` objects forbid mutable globals, and Alien heap pointers never cross into C. Kernel state would have to live in foreign memory behind `!ffi` accessors, which gives up `--caps none` and adds a null and wraparound check to every access.
- **Vectorization:** the 128-bit auto-vectorizer ([`docs/AIR.md`](AIR.md#10-passes)) covers `f64` maps, integer and byte maps, and min/max trees, but not elementwise `f32` arithmetic, never raw pointer bases, and not loops that carry `f64` accumulators such as FIR taps.
- **Proofs:** `alien-lean` rejects float literals and fails closed on `f64-vec-*`, `f32-vec-dot`, and `f32-vec-sum` ([Model-Fidelity Policy](verification-and-security.md#model-fidelity-policy)). It models some packed-vector structure, but not the scalar and SIMD floating-point semantics ADSP needs.
- **Typed Alien-S:** [Typed Alien-S](ALIEN-S.md) is a no-GC leaf dialect, but it has only `i64` values and byte slices, and it is a trusted runtime authoring interface rather than a user-facing one.

### 3.3 Precedent

The AlienTouch AOT backends ([`lib/touch/aot_arm64.aln`](../lib/touch/aot_arm64.aln), [`lib/touch/aot_wasm32.aln`](../lib/touch/aot_wasm32.aln), [`lib/touch/aot_c11.aln`](../lib/touch/aot_c11.aln)) already lower a checked mobile IR, in pure Alien, to direct Mach-O and ELF64 AArch64 objects, `wasm32` modules, and C11. [TOUCH-WAVE3 §B](TOUCH-WAVE3.md#b-direct-native-arm64-codegen-libtouchaot_arm64aln) defines their symbol scope, object layout, and audits. That IR is integer-only, uses tagged values, and calls a C runtime, so it cannot carry float SIMD kernels. ADSP follows the same overall shape for a float SIMD IR, in its own directories, and changes no touch file.

## 4. Architecture

### 4.1 Pipeline

The compiler core is pure Alien (`--caps none --strict-types`). Only thin drivers carry effects.

1. **Graph** (`audio_rt.graph` and the node library): typed nodes, buses, parameters, and tables as immutable data. A cycle is legal only through a delay node of at least one sample.
2. **Lowering** (`audio_rt.lower`): scheduling (§5.4), lane packing across voices, channels, and filter sections, loop fusion, and memory layout. Output: one ADSP IR program per kernel.
3. **Checks** (`audio_rt.check`, `audio_rt.bounds`, `audio_rt.work`): structure, layout, bounds, alignment, work, and ABI rules. Any failure is a compile error; no runtime check is emitted in its place.
4. **Certificate** (`audio_rt.cert`): Lean 4 source for the kernel (§6.4).
5. **Backends:** `audio_rt.eval` (reference evaluator), `audio_rt.emit_c11`, `audio_rt.emit_wasm`, and `audio_rt.emit_a64` with its encoder, register allocator, and object writers, followed by `audio_rt.audit` on every direct object.
6. **Driver:** `examples/audio_rt/emit_kernel.aln`, with effects `(!io !fs !fs-ro !try)` like [`examples/touch/emit_arm64.aln`](../examples/touch/emit_arm64.aln). It validates everything first, then writes the object, the certificate, and last the manifest, each through a private temporary file and a rename. The manifest records the hashes of the other two, so a set is consistent only when all three hashes match.
7. **Host shims** (`ext/audio_rt/{apple,android,web,linux}`): small C, Objective-C, and JavaScript files that own the platform stream and call the kernel.

### 4.2 Runtime flow

1. A control thread reads the slab size and alignment, allocates the slab, and zero-fills it, which faults in every slab page.
2. It calls `<p>_init`, then `<p>_param_set`, `<p>_table_set`, and `<p>_bank_set` as needed.
3. It calls `<p>_prefault`, which reads one byte per page of every constant table, and makes one warm-up `process` call on scratch buffers, which faults in the code pages that path executes.
4. The warm-up changed the slab, so the control thread calls `<p>_init` again and replays its `param_set`, `table_set`, and `bank_set` calls.
5. The host starts the platform stream. On each callback the audio thread calls `<p>_process`, splitting host buffers larger than `max_frames` into chunks.
6. While the stream runs, one producer thread publishes events with `<p>_ring_push_n`.
7. Before calling `init`, `param_set`, `table_set`, or `bank_set` again, or freeing the slab, the host stops the stream, closes the callback gate, and quiesces the producer (§8.6). Every `init` is followed by the same replay. After a sample-rate change the host does not replay raw values: it rebuilds every rate-dependent parameter, bank, and table from its rate-independent settings (for example a cutoff in Hz) at the new rate. A kernel whose block sizes or latency depend on the rate is compiled per rate in its rate set, and the host refuses to restart when no kernel matches the new rate. The restart order is fixed: negotiate the rate and select the matching kernel. When it differs from the running one, rerun steps 1-4 for it (allocate and zero a slab of its `slab_bytes`, `init`, replay, `prefault`, warm-up, `init` and replay again, and size host scratch for it), and free the old slab only after the stop has succeeded. When it is the same kernel, still call `init` at the new rate, which clears the ring of events computed for the old rate, and then rebuild and replay. Tests switch rates between kernels with different slab sizes, and within one kernel with an old-rate event still queued. A rate-change test checks the resulting DSP behavior, not only a successful restart.

## 5. ADSP IR

### 5.1 Types

- Scalars: `f32`, `f64`, `i32`, `i64`, and boolean masks.
- Vectors: `f32x4`, `f64x2`, `i32x4`, `i16x8`, and lane masks.
- Region element types may also be `i16`: loads sign-extend to `i32`, and stores take an `i32` already saturated with `sat16`.
- The IR has no pointers. Memory is a set of named regions (§5.2).

### 5.2 Memory

- **Slab header:** the slab begins with a header block:
  - identification words: magic, layout hash, slab size, and an initialized flag;
  - the ring's producer index on its own 128-byte line;
  - the ring's consumer index and the stream position `pos` on another 128-byte line.

  128 bytes is the cache-line size of Apple Silicon. These three `u32` words are the only atomic words (§5.3), each naturally aligned.
- **Slab regions** each declare a name, element type, element count, alignment, and kind:
  - `state`: persistent values (filter state, delay lines, history and block buffers, phases, scheduler counters), reset by `init`, written by `process` (§6.1 lists which part writes what), and by `bank_set` and `bank_commit`, which install a filter's reset image and clear its crossfade progress.
  - `param`: current parameter values, written by `init` and `param_set` while stopped, and by `process` when it applies events.
  - `table`: per-instance tables (impulse responses, user wavetables, and sample-rate dependent analysis weights such as mel filterbank matrices), written by `init` and `table_set` while stopped. Tables never hold recursive filter coefficients.
  - `bank`: each recursive filter's active, crossfade-target, and pending coefficient banks (§5.5), written by `init`, `bank_set`, and `bank_commit` during setup, and by `process` when it accepts or retires a bank.
  - `stage`: staging banks for grouped coefficient updates (§5.5), written by `process`.
  - `table_stage` and `bank_stage`: the `wasm32` staging areas for table and bank updates (§5.6), written by the worklet thread during setup, before the processor reports ready (§8.3).
  - `scratch`: temporaries of one `process` call, with no persistence (`init` clears it with the rest of the slab).
  - `event_stage`: private copies of up to `E` admitted events, written by the drain template and read only by the scheduler, event-application, and bank-group templates within the same call, never by steps.
  - `io`: per-call copies of host input and output samples.
  - `ring`: fixed-size event slots.
  - `mailbox`: up to `G` events staged by the producer for the `wasm32` `ring_push_n` (§5.6).
  - `stats`: counters (rejected calls, late and dropped events, rejected banks), written by `init` and then only by `process`.
- **Constant tables** (`const`) are compile-time immutable data such as FFT twiddles and windows. They are computed in pure Alien `f64` at compile time (§5.7) and emitted as read-only data (`.rodata` or `__TEXT,__const` on AArch64, `static const` in C11, an active data segment outside the slab range on `wasm32`). They are regions in the bounds model and in the access audit, are never written at run time, total at most 16 MiB, and their page residency is an assumption (§2.3).
- **Layout** is fixed at compile time and checked as a whole (`<k>_layout_ok`, §6.4): regions are disjoint, aligned to at least 16 bytes, and inside the slab (at most 64 MiB, `slab_align >= 128`) or the constant area. On `wasm32` the slab, constant area, and stack fit the module's fixed memory. The layout hash lets hosts reject a mismatched kernel and slab.
- **Writers:** `init` writes every region. After that, every slab word has one writer at a time:
  - While a stream runs, `process` writes `state`, `param`, `bank`, `stage`, `scratch`, `event_stage`, `io`, `stats`, the consumer index, and `pos`.
  - The producer thread writes ring slots, the producer index, and the mailbox.
  - On `wasm32`, the worklet thread writes `table_stage` and `bank_stage`, and calls `param_set`, `table_commit`, and `bank_commit`, only during setup, before the processor reports ready (§8.3).
  - `init`, `param_set`, `table_set`, and `bank_set` run only while the stream is stopped, the callback gate is closed, and the producer is quiesced; opening the gate (a release store of `GAP`, native shims) or the role handoff below orders their writes before the first call of each role.
  - *Role handoff:* the calls of each role (the audio role's `process` and `process_interleaved`, the producer role's `ring_push_n`) must be totally ordered by happens-before, even when the thread changes, and completed setup (`init` and the replayed setters) must happen before the first call of every role and of `position`, at the first start and after every restart. Native callbacks get both from the callback gate's single-owner admission (§8.6). Producer and `position` threads get them from thread start after setup or from a release and acquire resume handshake, including a producer thread that survives a restart. A host that moves the producer role, or calls `process` outside a shim, needs a fixed thread or a release and acquire handoff from the old owner's last call to the new owner's first.
- **Host buffers** are never kernel memory. A fixed, audited prologue copies host input into `io` regions, and a fixed epilogue copies `io` output regions to host output (§5.6, §6.6). A host that passes the same buffer for input and output, which CoreAudio commonly does, is therefore handled.

### 5.3 Operations

- **Float arithmetic** on every float type: `add`, `sub`, `mul`, `div`, `sqrt`, `neg`, and `abs`. `fma` exists only on `f32` and `f32x4`, and only in the fused profile (§5.7).
- **Comparisons and selection:** ordered comparisons produce masks; `select` picks per lane.
- **Min and max:** `pmin a b` is `b < a ? b : a`, and `pmax a b` is `a < b ? b : a`. NEON lowers them to `fcmgt` plus `bsl`, `wasm32` to `f32x4.pmin`/`f32x4.pmax` and their scalar compare-and-select equivalents, and C11 to compare-and-select. `fmin`, `fminnm`, `fmax`, `fmaxnm`, `fminf`, and `fmaxf` are never emitted. The operand order differs from AIR's `v.min`/`v.max`, which select their second operand on ties and NaN; only the exactness approach (compare and select, never a NaN-propagating min) is shared with the Alien auto-vectorizer.
- **NaN canonicalization:** `canon x` is `x == x ? x : NaN_c`, with `NaN_c` the quiet NaN `0x7FC00000` (or `0x7FF8000000000000` for `f64`). The checker requires `canon` immediately before every float-to-integer bit cast, and the output epilogue applies `canon` to every output sample.
- **Denormal guard:** `flush x` is `|x| < 2^-100 ? 0 : x`. It is deterministic and placed on feedback paths for speed only; results never depend on a flush-to-zero mode.
- **Finite-state guard:** `guard s` is `|s| <= MAX_T ? s : r`, where `MAX_T` is the largest finite value of the element type (`FLT_MAX` for `f32` lanes, `DBL_MAX` for `f64` lanes) and `r` is the word's reset value; NaN fails the comparison too. Guards act per lane: packed lanes (channels, voices, sections) never share a guard or a reset.
  - *Recurrences:* the checker builds the kernel's cross-invocation dependence graph over every persistent element: each word or array element of `state` (float, integer, and mask), and each slot of delay lines, block buffers, and histories. There is an edge from `w` to `v` whenever any step of any kind, or any scheduler primitive, writes `v` from a value that depends on a read of `w`, through data, predicates, or addresses. An element that some execution can leave unwritten gets a self-edge, because skipping a write keeps the old value: a conditional write (a sample-and-hold), a word written only by event steps, a store at a data-chosen index or a stored cursor, or an early-exit loop. Exempt from that self-edge are slots that an unconditional scheduler-cursor primitive rewrites in turn (`delay_write`, block-buffer fills, history writes, and `fdl_write` for frequency-domain delay lines) and arrays that an unconditional constant-trip loop in a frame, block, or control step rewrites in full on every invocation of that step (never only in event steps or under a branch).
  - Every float element on a cycle, including cycles through integer flags, is a guarded recurrence, and every write to it by a step is guarded. Scheduler block-buffer fills and history writes on a cycle are exempt, because every cycle passes through a step-guarded delay slot or `state` word, which the checker verifies. The guarded recurrences include recursive filter state, feedback delay lines (including cross-fed ping-pong lines), swapped or double-buffered words, sample-and-hold values, detectors and envelopes, signal-driven smoothers, level and noise estimators, and adaptive weights. Steps hold nothing else across invocations: `scratch` is invocation-local (§5.4).
  - *Encoded floats:* an integer `state` word that receives a float-to-integer bit cast holds an encoded float, with a declared float type. Each of its writes on a cycle is exactly `bitcast(canon(c))`, where `c` is the committed float value under the guard, reset, and floor rules in that float type, and its reset value and floor are validated in the float type after decoding (a test underflows an encoded tracker to zero). In addition, every integer-to-float bit cast whose operand depends on `state` is guarded at its use, falling back to a declared finite constant checked in the target float type (the decoded reset value when the operand is an encoded word). That covers floats reached through integer arithmetic, while integer generators such as xorshift noise (decoded with the `(s >> 9) | 0x3F800000` trick) stay unguarded as integers.
  - *Committed values:* each recurrence update has one committed value, after its guard, any unit reset, and any floor. When lowering keeps a `state` word in a register across fused frames, the register copy must be that committed value; lowered code that stores it but carries an earlier one (the raw update, or a guarded but unfloored value) is rejected. Each guard is charged with its update, per frame or per block step.
  - *Reset values* form one typed reset image of `state`, which `init`, guard recovery, `bank_set`, and the startup of every crossfade instance all use. The checker validates each reset value in its stored type: finite in every lane, and nonzero where the node declares zero a stuck state.
  - *Reset units:* by default each word is guarded alone. A node may declare a reset unit of linked float words (for example a mean and a variance estimated together); when any word of a lane's unit fails its guard, every word of that lane's unit, and every register copy, returns to its reset value in that same step. A frame step with a reset unit is never packed across time (§5.4), and its resets are charged at the unit's full size per guard site; the timing runs include sustained NaN input. Scheduler counters are never part of a reset unit.
  - A running sum that subtracts old samples is allowed only when the node recomputes it per block, so a nonfinite sample leaves it once that sample leaves the window.
  - *Floors:* a word for which 0 is a stuck state (a multiplicative tracker) declares a floor, which the checker validates as finite and strictly positive after rounding to the stored type, with its reset value at or above the floor. Its committed value has one of two forms, `pmax(guard(u), floor)` or, inside a reset unit, `pmax(select(m, r, guard(u)), floor)`, applied after any `flush`, so neither a nonfinite update nor underflow in silence can leave it at 0; the checker rejects any other form.
- **Conversions:**
  - `f32` to and from `f64`;
  - float to `i32`, saturating, with NaN mapped to 0;
  - `cvt_s` and `cvt_u` from `i32` and `i64` to `f32` and `f64`, each rounded once, directly to the target type (never through `f64` on the way to `f32`);
  - bit casts between `f32` and `i32` and between `f64` and `i64`; a float-to-integer bit cast always takes a `canon` value, while an integer-to-float reinterpretation needs no `canon` but is guarded when its operand depends on `state` (§5.3, *Encoded floats*).
- **Integer arithmetic.** Every operation names its width, and its signedness wherever it matters:

  - **`add`, `sub`, `mul`, bitwise, `select`:**
    - **Types:** `i32`, `i64`, integer lanes
    - **Meaning:** wrapping modulo 2^width
  - **`mul32x32to64_s`, `mul32x32to64_u`:**
    - **Types:** `i32` to `i64`
    - **Meaning:** exact 64-bit product
  - **`mulhi_s`, `mulhi_u`:**
    - **Types:** `i32`
    - **Meaning:** high 32 bits of the 64-bit product
  - **`shl`, `shr_u`, `shr_s`:**
    - **Types:** `i32`, `i64`
    - **Meaning:** count taken modulo the width
  - **`clz32`, `clz64`:**
    - **Types:** `i32`, `i64`
    - **Meaning:** 32 or 64 for zero
  - **`lt_s`, `lt_u`, `le_s`, `le_u`, `eq`:**
    - **Types:** `i32`, `i64`
    - **Meaning:** comparisons
  - **`add_sat_s`, `sub_sat_s`:**
    - **Types:** `i32`; `i16x8`, `i32x4` lanes
    - **Meaning:** saturate to the element range
  - **`sat16`:**
    - **Types:** `i32`
    - **Meaning:** clamp to `[-32768, 32767]`
  - **`div_s`, `rem_s`:**
    - **Types:** `i32`
    - **Meaning:** total: divisor 0 gives 0; `INT_MIN / -1` gives `INT_MIN`, remainder 0
  - **`mask k`, `clamp_s lo hi`:**
    - **Types:** `i32`
    - **Meaning:** AND with 2^k - 1 (0 <= k <= 30); clamp with constants `lo <= hi`

- **Lane operations:** `splat`, `extract`, `insert`, and horizontal add in a fixed pairwise order.
- **Memory:** scalar and vector `load` and `store` at an index expression (§6.2) into a slab region or a constant table.
- **Atomics:** `load-acquire-u32` and `store-release-u32`, allowed only on the three header words of §5.2.
- **No transcendental primitives:** `sin`, `tan`, `exp`, `tanh`, and similar functions are library expansions into the operations above, each with a documented maximum error. Exact filter design stays on control threads in `f64`.

### 5.4 Steps and the scheduler

- **Two layers.** Every kernel is one fixed *scheduler template* plus the *steps* of its nodes. Lowering inlines library nodes into steps; there is no recursion and no call.
- **Steps** are written in the IR's step dialect: straight-line code, `if` on a scalar condition, and constant-trip loops (voices, sections, taps, bins) or loops bounded by a constant `m` that may exit early. A step sees only its node's own regions, the input values of the current frame or block, parameters, banks, tables, and constants. The step dialect has no name for frames, segments, calls, `frames`, `pos`, or any scheduler counter, so a step cannot observe how a stream is split into calls. There are four kinds:
  - a *frame step* runs once per frame;
  - a *block step* runs once per completed block of a block node's size `B` (any positive constant, such as 480 for a 10 ms voice frame), over the block buffer the scheduler filled;
  - a *control step* runs once per period of a control-rate node;
  - an *event step* applies one admitted unit (§5.5), which the scheduler passes as typed values (kind, target, value, and for a group its members); `event_stage` itself is invisible to steps.

  A step reads its node's own `state`, `scratch`, and primitives, and `param`, `bank`, `table`, and constants; it writes only its node's `state` (directly or through primitives) and `scratch`. Every `scratch` read in a step is dominated by a write to the same element in the same step invocation, so `scratch` carries nothing between invocations.
- **Time-indexed state** is reached only through scheduler primitives whose cursors the steps never see: `delay_write`, `delay_read d`, and `delay_read_frac d` on power-of-two delay lines of capacity `N`, with every read masked by construction. When a step reads before it writes, `d` and both fractional taps are clamped to `[1, N]`; when it writes first, to `[0, N - 1]`. The order must be the same on every path to a read site, which the checker proves per site and line or rejects (a fixture reads at `d = N` after a conditional write). Frequency-domain delay lines have `P` partitions (a power of two) of `c` bins each: a block step writes the newest spectrum with `fdl_write` and reads partition age `k` with `fdl_read k`, where age 0 is the spectrum just written and `k` is clamped by the same order rule, with vector reads inside one partition (the `0 <= d`, `d + w <= c` rule of §6.2); the scheduler advances the cursor once per block step. Block buffers complete the set. The scheduler itself fills block buffers and writes each filter's input history, which crossfade warm-up reads.
- **The scheduler template** is fixed code that:
  - validates the call, copies host input into `io`, and drains admitted events (§5.5);
  - splits `[0, frames)` into segments at event frames, block completions, control ticks, and crossfade ends;
  - runs the frame steps of every frame in order, fused across nodes in the graph's topological order (cycles exist only through delay lines of at least one sample, read before they are written in each frame);
  - at each boundary, runs the block and control steps due there and any crossfade end first, then the event steps stamped at that frame, then the next frame. A call that ends exactly at a boundary runs those steps before it returns;
  - runs the fixed templates for event application, bank groups, and crossfades (start from the reset image, warm-up by running the filter's frame step over history on the new instance, the output mix, and retirement), which steps cannot express;
  - advances `pos` and every scheduler counter (block fill counters, control phases, delay and history cursors, crossfade progress), copies `io` output to the host, and publishes `pos`.

  Frame coordinates (`seg_start`, `seg_len`, loop counters, vector forms) appear only inside this template. Its bounds and work are proven once in the shared Lean model (§6.4), and its emitted code is audited like the rest of the kernel.
- **Loops in the template** are counted loops over `frames`, a segment length, `len >> k`, or `len & (2^k - 1)` (vector main loops and remainders), with constant-trip step loops nested inside, so the work bound stays linear (§6.3).
- **Vectorization:** lowering packs a frame step across time only when three conditions hold. No dependence path, through any node, delay line, or unit reset, runs from one frame of the pack to a later frame of the same pack (for paths through a cycle, this means no cycle has a minimum loop delay below the pack width). Its frames write only frame-distinct persistent locations (`delay_write` slots). And no lane's read slot can equal another lane's write slot in the same pack, for every cursor and over the whole clamp range: inside a pack of width `w` on a line of capacity `N`, every `delay_read d` needs `w <= d <= N - w`, and `delay_read_frac d` needs both taps in that range, whatever the order of the step's write and read. Every `delay_read d` on a cycle also has a clamp lower bound of at least 1. The packed step applies the scalar step lane by lane to consecutive frames, and the remainder runs the same scalar step. Every other frame step runs one frame at a time, and may still be packed across independent lanes (voices, channels, sections). Lowering may also hoist values computed only from `param`, `bank`, `table`, and constants to a segment start; it recomputes them at every segment start and never writes `state` there.
- **Split invariance:** the shared Lean model defines the scheduler template, including its event, bank-group, and crossfade templates, over abstract steps (arbitrary functions of their inputs) executed one frame at a time, and proves `split_invariant`: one call over `n` frames and a sequence of calls covering the same `n` frames give identical outputs and identical final DSP and scheduler state (`state`, `param`, `bank`, `stage`, `table`, `pos`, and the scheduler counters, but not the drain's bookkeeping: the consumer index and the drain's `stats` counters), whenever every call sees the same admitted events, every admitted event is on time (its `when` falls inside the call that applies it), and no call exhausts its event budget. Two links to a concrete kernel are checked rather than proved: that the kernel's IR instantiates the template with its own steps, and that packed execution equals frame-by-frame execution under the packing rule above. The emitted code is covered by the audits and differential tests (§6.6, §7.5), which also run split and unsplit calls, including across the 2^32 wrap of `pos`, at block rollovers, and inside vector groups.
- **Definite assignment:** every output of a step is written on every successful path, every `scratch` read is dominated by a same-invocation write, every `event_stage` read is dominated by the drain's write in the same call, and every output sample of every admitted frame is written, so no call can replay an earlier call's samples.
- **State-variable filters** use the closed-form topology-preserving update, with no iterative solver. Nonlinear zero-delay feedback is out of scope for the first release.
- `frames = 0` validates the slab and returns success without draining events or touching host buffers.
- An entry leaves only by returning a status code.

### 5.5 Events and the ring

- **Events** are 24-byte records, 8-byte aligned:

  ```c
  struct adsp_event {
    uint16_t kind;    /* declared event kinds of the kernel */
    uint16_t flags;   /* GROUP_HEAD or GROUP_MEMBER, or 0 */
    uint32_t target;  /* parameter, node, or voice id */
    uint32_t when;    /* stream position, in frames modulo 2^32 */
    uint32_t group;   /* group size on a GROUP_HEAD event, else 0 */
    double value;     /* rounded to f32 when the target is f32 */
  };
  ```

- **Timeline:** `process` advances `pos` by `frames` at the end of each call and publishes it with a release store. Producers read it with an acquire load (`<p>_position`, or `Atomics.load` at its manifest offset on the web) immediately before computing `when`, push events in nondecreasing `when` order, and keep `|when - pos| < 2^30`. The unshared web path stamps events on receipt instead (§8.3).
- **Ring:** capacity `2^c` slots with `4 <= c <= 12`, and free-running `u32` counters:
  - occupancy is `(prod - cons) mod 2^32`;
  - the ring is empty when the counters are equal and full when occupancy equals the capacity;
  - a counter's slot is `counter & (2^c - 1)`, consistent across wraparound because `2^c` divides `2^32`.
- **Batch grammar:** a batch is one or more units. Anything that is not a unit of this grammar, including unknown `flags` values, is malformed:
  - *single event:* `flags = 0`, `group = 0`, a declared single-event `kind` (never `PARAM_GROUP`, `BANK`, or `BANK_COEF`), and a `target` valid for that kind and not bank-only;
  - *parameter group:* a `GROUP_HEAD` of kind `PARAM_GROUP` with `1 <= group <= G`, followed by exactly `group - 1` `GROUP_MEMBER` events of kind `PARAM` with valid targets that are not bank-only;
  - *bank group:* a `GROUP_HEAD` of kind `BANK` with `1 <= group <= G`, whose `target` names one recursive filter's bank, followed by exactly `group - 1` `GROUP_MEMBER` events of kind `BANK_COEF` whose targets are coefficient indexes of that same bank;
  - in both group schemas, every member has `group = 0` and the head's `when`, and a head whose `group` is 0, larger than `G`, or larger than the visible remainder of the prefix is malformed;
  - every kernel declares `G >= 1 +` the size of its largest joint-check unit (for a biquad, one section's coefficients), and a bank group whose members do not cover whole joint-check units is malformed. Coefficient indexes are logical and number each joint-check unit as one contiguous range, independent of the slab layout. Members of a bank group list their coefficient indexes in strictly increasing order (a repeated or decreasing index is malformed), with each joint-check unit's members contiguous and complete, so the drain and both producers check coverage in one linear pass with no storage. Each bank declares whether it accepts partial updates. A whole-bank-only bank needs `G >= 1 +` its size, and a group for it lists exactly the indexes `0` to `size - 1`, which the native and JavaScript producers and the drain all enforce (a test sends a stable group that covers one complete section and omits the other). Otherwise a bank is updated by several partial groups, each staged from the newest accepted bank. Each accepted group is validated on its own, but pending updates coalesce, so only the bank snapshots that actually start a crossfade are audible; filters whose intermediate snapshots must never be heard should declare their banks whole-bank-only.
- **Producer protocol:** `ring_push_n(evs, n)` with `1 <= n <= G`:
  1. validates that `evs` is a well-formed batch, returning a negative status without writing on failure;
  2. loads the consumer index with acquire, and returns a negative status without writing if fewer than `n` slots are free;
  3. writes the payloads and publishes them with one release store of `prod + n`.

  The web producer implements the same three steps in JavaScript, with shared conformance tests (§8.3). Producer-side rejections never write the slab.
- **Consumer protocol:** at the start of a call, `process` loads the producer index once with acquire. That load is the admission point: only the prefix published before it is visible in this call. `process` reads slots only inside that prefix, copies what it uses into `event_stage`, and only then stores the new consumer index with release.
- **Drain:** a bounded loop of at most `E` steps (`G <= E <= capacity`, declared per kernel):
  - Before applying anything, the drain validates the whole unit against the batch grammar, in a bounded loop of at most `G` steps that the cost model charges. When the unit is malformed, its first slot is skipped and counted in `stats`, and the next slot is examined as a new unit, so stray members are skipped one at a time and the drain never reads past the visible prefix. Out-of-range targets are never redirected by clamping.
  - For a well-formed unit, `delta = (int32)(when - pos)`. A unit with `delta >= frames` is in the future: draining stops, and it and every later unit wait for a later call.
  - Otherwise the unit applies at frame `max(last_frame, clamp(delta, 0, frames - 1))`, where `last_frame` is the previous unit's applied frame. A unit placed later than its own `delta` (late, or out of order) is counted in `stats`. Applied frames therefore never decrease.
  - A group is admitted only when all of it fits in the remaining budget. Otherwise draining stops, and the next call, whose fresh budget always fits it, admits it.
  - All events of a group apply at the head's frame, as one transaction.
  - `PARAM` values and single-event parameter values pass through the same declared-range clamp and NaN replacement as `param_set`. `BANK_COEF` values are never clamped or replaced: they are rounded to `f32` and validated with the rest of the bank.
- **Chunked host callbacks:** every kernel call is its own admission point with its own budget. When a shim splits a host buffer, events published while the callback runs may apply in a later chunk; with no concurrent publication and no exhausted budget, the split changes nothing (§5.4).
- **Coefficient banks:**
  - *Bank-only coefficients* are those whose stability needs a joint check, such as the coefficients of a biquad section. They are written only through banks: bank groups while running, and `bank_set` while stopped. `param_set`, `table_set`, and single events never reach them. Coefficients that are stable over a declared per-parameter range (comb feedback below 1, one-pole and DC-blocker poles, the state-variable filter's `g` and `k`) are ordinary clamped parameters. Parameter values are clamped in `f64` and then rounded to their stored precision, and the checker verifies that the range endpoints and the default, after that rounding, satisfy the parameter's declared stability condition (so a limit such as `1 - 2^-26`, which rounds to `1.0f`, is rejected); a test sends such a limit through `param_set` and a live event. Any smoother, ramp, or modulation that feeds a recursive coefficient ends in a checked coefficient operation that replaces NaN with a declared in-range value and then clamps to the rounded endpoints, because per-sample `f32` arithmetic can step past them and `pmin`/`pmax` alone pass NaN through (a test ramps from `-2^-22` to `1 - 2^-24`, and a fixture injects NaN into a modulation signal and checks the coefficient the filter consumes).
  - Each filter has an *active* bank (used by its current instance), and may have a *crossfade target* and one *pending* bank. The compiler validates every initial active bank by running the bank-validation template itself through `audio_rt.eval` on the stored `f32` values, so compile-time and run-time acceptance agree bit for bit; a negative fixture compiles an unstable default bank, and a positive fixture runs `init` then `process` with no setter, then replays the default bank through `bank_set` and `bank_commit`, which both accept it. A test installs one bank whose logical and physical orders differ through bank groups, `bank_set`, and `bank_commit` and compares the installed coefficient values. At a bank group's head, `process` copies the newest accepted bank into the filter's `stage` bank: the pending bank if there is one, otherwise the crossfade target if a crossfade is running, otherwise the active bank. The group's members overwrite entries of that copy, and the copy is charged in the cost model.
  - After the group's last event, `process` validates the whole staged bank in its final `f32` form: every value finite and within a declared magnitude bound, and each biquad section inside the stability triangle `|a2| < 1` and `|a1| < 1 + a2`, with a fixed margin. An invalid bank is rejected whole and counted in `stats`. A test sends a bank with `FLT_MAX` numerator coefficients through bank groups, `bank_set`, and `bank_commit`, and all three reject it under the magnitude bound.
  - The triangle makes the exact-arithmetic filter stable; it does not by itself keep `f32` audio finite for every input. The finite-state guard of §5.3 covers every recursive filter's state, so a nonfinite input can produce nonfinite output for that sample (canonicalized at the output) but never poisons later samples, and the result does not depend on how calls are split.
  - Nonfinite tests drive infinite, NaN, and overflow-inducing input samples, in split and unsplit calls, into an accepted bank and into W5, W6, W8, and W9. Beyond split and backend parity, they apply a recovery oracle. The recovery clock starts at the last fault stimulus, nonfinite or a finite overflow trigger. A clean control run uses the same prefix length, settings, events, and block phases, with only the fault stimulus replaced by zeros. After the last fault sample, the faulted run's outputs become finite within each workload's declared recovery horizon (for example its window length plus settling time) and stay finite, and after the horizon they match the control's within the workload's tolerance. Split tests place a fault inside a partially filled block and in the middle of a would-be vector group. A long-silence-then-signal case covers W8 and W10b, whose multiplicative trackers rely on their floors. A two-sample regression that splits right after a NaN input checks the recovered value itself, and a wide-state fixture checks that a finite `f64` state above `FLT_MAX` is kept.
  - An accepted bank starts a crossfade: a second filter instance with the new bank starts from the reset image of its state (§5.3), is warmed by replaying the filter's last `H_w` input frames (a declared constant kept in `state`), and then runs beside the old instance while the outputs crossfade over a fixed number of samples; the old instance then retires. No recursive state passes between instances, so each instance is a fixed, stable linear filter driven by bounded input, and repeated bank switching cannot build an unstable time-varying system. That guarantee covers the banked filter in isolation. The validator makes no claim about a graph that feeds a filter's output back to its input: a delayed cycle makes such a graph schedulable, not stable, and bank changes can raise its loop gain past 1, in which case guarded recurrence values stay finite but may grow to overflow scale, while unguarded history and block buffers and the outputs can still hold nonfinite values. A section whose settling time exceeds the warm-up leaves a residual start-up transient under the crossfade, which the tests measure and reports state.
  - A bank accepted during a crossfade becomes the single pending bank, replacing any earlier pending bank, which it already includes because it was staged from it. When a crossfade ends with a pending bank, the pending bank starts the next crossfade the same way, at that boundary. A filter can start at most `min(E + 1, (frames + L_x - 1) / L_x + 1)` crossfades in a call (each start consumes an accepted bank group of this call or the one pending bank carried in), and the work bound charges that many warm-up replays plus the double filter cost of every faded frame.
  - Tests cover a bank group with a repeated or a decreasing member index (malformed, through both producers and the drain), three partial bank groups arriving during one crossfade (checking the cumulative coefficients and exactly which crossfades start), alternating banks after an impulse, a member index invalid for the bank named by the head (the head is the sole bank selector, and member indexes are always relative to it), an index shared by two banks that changes only the bank named by the head, a bad final member, bank heads with `group` 0 and `G + 1` followed by a valid unit, a bank group that splits a section (malformed), a pending bank that comes due in the middle of a call (split and unsplit), and a 20 Hz high-Q section.
- **Hosts compute exact coefficients** in `f64` on a control thread (for example with [`lib/dsp_filter.aln`](../lib/dsp_filter.aln)) and send them as groups. Audio-rate modulation uses the IR's approximation expansions instead, on filters whose structure keeps every per-sample coefficient set stable (for example the state-variable filter's `g` and `k`).

### 5.6 Entry ABI

Each kernel exports these C entry points with prefix `<p>`:

```c
uint32_t <p>_abi_version(void);          /* 1 */
uint64_t <p>_layout_hash(void);
uint32_t <p>_slab_bytes(void);
uint32_t <p>_slab_align(void);           /* >= 128 */
uint32_t <p>_max_frames(void);           /* 1 to 4096 */
uint32_t <p>_channels_in(void);
uint32_t <p>_channels_out(void);
uint32_t <p>_latency_frames(void);
uint32_t <p>_ring_capacity(void);
int32_t  <p>_init(void *slab, uint32_t sample_rate);
int32_t  <p>_param_set(void *slab, uint32_t id, double value);
int32_t  <p>_table_set(void *slab, uint32_t table_id, const float *data, uint32_t n);
int32_t  <p>_bank_set(void *slab, uint32_t bank_id, const double *coeffs, uint32_t n);
int32_t  <p>_prefault(const void *slab);
int32_t  <p>_position(const void *slab, uint32_t *pos);
int32_t  <p>_ring_push_n(void *slab, const struct adsp_event *evs, uint32_t n);
int32_t  <p>_process(void *slab, const float *const *in, float *const *out, uint32_t frames);
int32_t  <p>_process_interleaved(void *slab, const float *in, float *out, uint32_t frames);
```

- **Common slab check** (every entry that takes a slab): `slab` is non-null and `slab_align`-aligned, and the header holds the magic, the layout hash, and the initialized flag. `init` performs only the first part.
- **Every entry checks everything before it writes anything.** A rejected call returns a negative status and writes nothing, except that a rejected `process` call with a valid header increments a `stats` counter. Shims zero-fill their own outputs after a rejected `process`.
- **Per entry:**
  - `init` (control thread, stopped and quiesced): checks the slab pointer and that `sample_rate` is in the kernel's declared rate set, then rewrites the whole slab, header last.
  - `param_set` (same thread rule): `id` below the parameter count and not a bank-only coefficient. The value is clamped to its declared range, and NaN is replaced by the default.
  - `table_set` (same thread rule): `table_id` valid, `n` equal to the table's declared length, and `data` non-null and 4-byte aligned, holding `n` readable floats.
  - `bank_set` (same thread rule): `bank_id` valid, `n` equal to the bank size, and `coeffs` non-null and 8-byte aligned, holding `n` readable doubles, where `coeffs[i]` is logical coefficient index `i` (§5.5), as is element `i` of a `bank_stage` area. The values are rounded to `f32` and validated exactly like a bank group (§5.5), with no clamping or NaN replacement; a nonfinite or unstable bank is rejected. An accepted bank becomes the active bank of a single instance whose state is the reset image (§5.3), cancelling any crossfade and clearing the pending bank. Tests send the same candidate banks through a bank group, `bank_set`, and `bank_commit`.
  - `prefault` (control thread): reads one byte per page of every constant table.
  - `position` (any producer or control thread, not during `init`): `pos` non-null and 4-byte aligned; the call stores one `uint32_t`, the published position, to `*pos`.
  - `ring_push_n` (one producer thread at a time): `evs` non-null and 8-byte aligned, holding `n` readable records, `1 <= n <= G`, then the protocol of §5.5.
  - `process` and `process_interleaved` (one audio thread at a time): `frames <= max_frames`; `in` non-null when `channels_in > 0` and `out` non-null when `channels_out > 0`, and, for planar calls, each `in[c]` and `out[c]` non-null and 4-byte aligned; for interleaved calls, `in` and `out` 4-byte aligned. `frames = 0` returns 0 after the slab check.
- **Host obligations** (outside what the kernel can check):
  - the slab is allocated storage (from `malloc`, `aligned_alloc`, `posix_memalign`, or `mmap`, or the `wasm32` module memory), never a declared array object, of at least `slab_bytes` readable and writable bytes that lives for every call;
  - in planar calls, `in` and `out` are pointer-aligned arrays readable for the call;
  - in planar calls, `in` has `channels_in` entries and `out` has `channels_out` entries, each a 4-byte aligned buffer of `frames` floats valid for the call;
  - in interleaved calls, `in` holds `frames * channels_in` floats and `out` holds `frames * channels_out` floats, both 4-byte aligned;
  - distinct output buffers do not overlap; an input buffer either equals an output buffer exactly (in place) or overlaps no output; no buffer, pointer array, or `pos` word overlaps the slab;
  - `pos` points to a writable `uint32_t` that no other thread accesses during the call;
  - host code never writes slab bytes except through these entries. On `wasm32` the only host writes are the worklet thread's writes to `io`, `table_stage`, `bank_stage`, and the mailbox, and the shared-variant producer's writes to ring slots and the producer index, all as §8.3 describes; constant segments and every other region are never written by the host.
- **Replay:** `init` resets every region, so after every `init` the host replays its `param_set`, `table_set`, and `bank_set` calls.
- **`wasm32` exports** take scalars only. The slab and constant area live at fixed offsets in the module's own memory:
  - `abi_version()`, `layout_hash()`, `slab_offset()`, `max_frames()`, `channels_in()`, `channels_out()`, and `position()`;
  - `io_in_offset(c)`, `io_out_offset(c)`, `table_stage_offset(t)`, `bank_stage_offset(b)`, and `mailbox_offset()`, the byte offsets JavaScript may write or read. The host builds its views from the audited manifest's offsets and extents; at startup it also compares every getter's result with the manifest before any setup write or memory sharing and fails closed on a mismatch, and a fixture changes one getter's result;
  - `init(sample_rate)`, `param_set(id, value)`, `table_commit(t, n)`, which validates `n` and copies `table_stage` into the table, and `bank_commit(b, n)`, which validates the staged values like `bank_set` and installs them;
  - `ring_push_n(n)`, which publishes `n` events from the mailbox under the protocol of §5.5;
  - `process(frames)` over the `io` regions.
- **Manifest:** the driver writes layout (including the header word offsets), each bank's logical coefficient numbering, joint-check unit ranges, and partial-update policy (for the JavaScript validator), regions, entries, rate set, profile, each bus's role (an *audio* bus, which a host connects, or a *host-generated* bus such as capture validity, which the shim or glue fills itself), event kinds and targets, budgets `E` and `G`, work-bound constants and ceiling, certificate hash, object hash, and source graph hash next to every object.

### 5.7 Floating-point profiles and environment

- **Profiles:**
  - `fused` uses `fma` on `f32` and `f32x4`. It is the default for AArch64 NEON.
  - `unfused` has no `fma`. It is the only profile for `wasm32`, whose standard SIMD128 has no deterministic fused multiply-add.
  - No backend uses reciprocal or square-root estimate instructions.
- **Determinism:** within a profile, every backend and the reference evaluator agree on:
  - every output sample, bit for bit, NaN included (outputs pass through `canon`);
  - every word of the persistent regions (`state`, `param`, `bank` with its bank-role metadata, `stage`, `table`, `stats`, and the header words) after applying `canon` to their float words, which the differential harness does before comparing, both right after a pending bank is replaced and after it becomes active. `scratch`, `event_stage`, `io`, the ring, the mailbox, `table_stage`, `bank_stage`, and padding are not compared.

  Arithmetic may create NaNs whose sign and payload differ by target; in AIR, the sign of a newly generated default NaN differs by target and is observable only through a bit cast ([AIR §5](AIR.md#5-operations)). In ADSP, every float-to-integer bit cast takes a `canon` value, and comparisons, `select`, `pmin`, `pmax`, and conversions see only NaN-ness, so payloads cannot reach outputs, indices, or control flow. Differential fixtures cover an output that would depend on a generated NaN's bits, and NaNs stored in state.
- **Across profiles** results can differ by more than rounding (a fused cancellation can stay finite where the unfused product overflows). Tests compare the two profiles only on stated well-conditioned fixtures, with per-kernel tolerances.
- **Environment:**
  - The AArch64 entry stub saves `FPCR` and `FPSR`. It clears `RMode` (round to nearest even), `FZ`, `DN`, `AHP`, `FZ16`, the trap enables (`IOE`, `DZE`, `OFE`, `UFE`, `IXE`, `IDE`), and the `FEAT_AFP` and `FEAT_EBF16` controls (`FIZ`, `AH`, `NEP`, `EBF`), preserves every other bit, and skips the write when nothing changes. Both registers are restored on every exit path, error exits included.
  - AArch64 C11 kernels run inside the same save, clear, and restore, done by the shim.
  - The x86-64 C11 host oracle runs every entry inside a wrapper that saves `MXCSR`, sets the control bits to round to nearest with no flush-to-zero, no denormals-are-zero, and all exceptions masked, clears the sticky flags, and restores the saved value afterwards. Tests compare control bits (`MXCSR & 0xFFC0`) separately from sticky flags.
  - The reference evaluator and compile-time table generation run in the Alien runtime's environment (binary64 round to nearest even, subnormals kept), with fixtures for rounding ties, subnormals, and signed zeros on every CI host.
  - `wasm32` has a fixed IEEE environment.
  - Tests call every native kernel, and every wrapped oracle entry, with a hostile environment (flush-to-zero, default NaN, round toward zero, and `FEAT_AFP` bits where present) and check identical results and restored control state.
- **Subnormals** are handled exactly by every backend, so determinism never depends on them. Comparators run in their usual modes (for example JUCE's `ScopedNoDenormals`), and reports state the mode of each arm.

## 6. Safety by construction, and how each fact is checked

### 6.1 Structure

- The IR has no allocation, lock, system call, call, recursion, or trap operation, so a well-formed program has none of them.
- The checker rejects:
  - a step that is not in the step dialect of §5.4 (in particular, any step that names a frame, segment, call, `frames`, `pos`, or scheduler counter, which the dialect cannot express), or a template loop outside the forms of §5.4;
  - a frame step packed across time against the packing rule of §5.4 (negative fixtures cover a lane splat, a vector body that differs from its scalar remainder, a time-packed step with a reset unit, a feed-forward gain inside a one-sample feedback loop, a write-only state step whose conditional store packing would reorder, an eight-slot delay read at `d = 7` in a four-frame pack, and a write-then-read `delay_read_frac` with `d` clamped up to `N - 1`);
  - an access outside this permission table, which the checker enforces per region:
    - *steps:* read their node's `state`, `scratch`, and primitives, plus `param`, `bank`, `table`, and constants, and (event steps) the typed current unit; write only their node's `state` and `scratch`;
    - *event-application template:* reads the current unit from `event_stage`; writes `param`, through the declared clamp and NaN replacement only, and passes the unit to event steps as typed values;
    - *bank-group template:* reads its unit from `event_stage`, `bank`, and `stage`; copies, validates, and accepts; writes `stage` and `bank` and its roles, and read-modify-writes its `stats` counter;
    - *crossfade template:* start, warm-up, mix, and retirement; reads `bank`, crossfade progress, the reset image, the filter's history, and its instances' `state`; writes `bank` roles, crossfade progress, the new instance's `state` (first its reset image, then through the filter's frame step during warm-up), and the mixed output;
    - *drain template:* reads the consumer index, the producer index, `pos`, and ring slots inside the published prefix; writes `event_stage` and the consumer index, and read-modify-writes `stats`;
    - *scheduler template:* reads `event_stage` timestamps, every scheduler-owned word, and `io` (input regions in the frame loop, output regions in the epilogue); writes `pos`, scheduler counters, block buffers, filter input histories, and `io`, and read-modify-writes `stats`;
    - *producer templates* (`ring_push_n` and the `wasm32` mailbox path): read their records and the consumer index, read-modify-write the producer index, and write reserved ring slots;
    - *entries:* every entry that takes a slab reads the header for the common slab check; `position` also reads `pos` with acquire; `init` writes the whole slab; `param_set` writes `param`; `table_set` writes `table`, and `table_commit` reads `table_stage` and writes `table` (each including any mirrored tail); `bank_set` writes `bank` and that filter's `state`, and `bank_commit` reads `bank_stage` and does the same, both cancelling any crossfade and clearing its pending bank and progress; `prefault` reads, beyond the header, only its certified constant-table touch sites; `prefault` and `position` write nothing in the slab.

    Positive fixtures cover a live parameter update, a bank transition, a rejected bank, a push and a drain from nonzero counters, `position`, `prefault`, a crossfaded biquad inside a feedback delay, and a partitioned convolution across an FDL wrap; negative fixtures cover a step writing `param`, `bank`, `stage`, the ring, or the mailbox, and a single event reaching a bank-only coefficient;
  - an atomic operation outside the three header words;
  - a float-to-integer bit cast not fed by `canon`, or an unguarded integer-to-float bit cast of a `state`-dependent operand;
  - an unguarded write on a cycle of the dependence graph of §5.3, a register copy carried in place of the committed value, or a unit reset that misses a word or a register copy (negative tests cover a direct `state` store, a `state` word kept in a register across fused frames, a stored-guarded-but-carried-raw value, a two-word unit whose reset rewrites only the stored word, cross-word feedback `(a, b) := (b + x, a)`, a frame-step and block-step feedback pair, a ping-pong delay, a conditional write `if c then s := x`, a float accumulated through the bits of an integer `state` word directly and through integer arithmetic, a NaN that circulates through an integer flag, an input sample stored at a data-chosen index of a `state` array and later read, and an encoded-float reset word that decodes to NaN; a positive fixture covers xorshift noise);
  - a `scratch` read not dominated by a same-invocation write (a negative fixture reads at frame `f + 1` a slot written at frame `f`);
  - a reset value that is nonfinite in its stored type, zero for a declared zero-stuck word, or below its word's floor; a floor that is not finite and strictly positive in its stored type; or a committed value of a zero-stuck word outside the two floor forms (negative tests cover a floor that rounds to zero, one that rounds to infinity, a missing floor on a `flush` path, and a stored-floored-but-carried-unfloored tracker);
  - a `div_s` or `rem_s` that is not the total form;
  - a step output, or an admitted output sample, that some successful path leaves unwritten, or an event step reading event data other than its current unit, in particular any `event_stage` slot (a two-event split fixture checks it);
  - an index expression outside the grammar of §6.2.
- Each backend computes the stack frame of each entry, and the build fails above 4 KiB.

### 6.2 Bounds and alignment

- **Index grammar** with two domains. In steps, indexes are built from constants, constant-trip loop counters and lanes, and data integers (wavetable phases, histogram bins); frame coordinates (loop counters over frames, segment starts, `vec_len << k` remainder bases) appear only in the scheduler template.
  - *Exact domain:* sums of a constant, loop counters and segment starts times constants, `vec_len << k` remainder bases times constants, and modular results times constants (any number of each). The checker proves that every node's value lies within `[-2^31, 2^31 - 1]`, so wrapping 32-bit machine evaluation equals mathematical evaluation.
  - *Modular domain:* `mask k e` for `0 <= k <= 30`, where `e` may wrap freely (ring counters, `write_pos - delay`), lies in `[0, 2^k - 1]` for every 32-bit `e`. `clamp_s lo hi e` lies in `[lo, hi]` for every 32-bit `e` under signed comparison.
- **Relational facts:** obligations are linear arithmetic over the loop counters together with the structural facts of §5.4 (`0 <= j < seg_len`, `seg_start + seg_len <= frames <= max_frames`, `(vec_len << k) + rem_len = len`, `0 <= fill < B` with `fill + seg_len <= B` for each block node, and `0 <= phase < P_c` with `phase + seg_len <= P_c` for each control node). The checker decides them exactly, rather than with independent per-variable intervals, and Lean replays them with `omega`.
- **External integers** (`frames`, event fields, parameter-derived indices, data integers in steps, and every integer loaded from a slab region, such as a stored delay cursor) enter an index only through `mask` or `clamp_s`.
- **Access rule:** an access of `w` elements of `s` bytes at index `i` into a region of `count` elements requires `0 < w <= count`, `0 <= i`, and `i + w <= count`, over integers rather than saturating naturals.
  - A contiguous vector access at a scaled modular index `c * (mask k e) + d` is allowed only when it cannot straddle the wrap: when `0 <= d` and `d + w <= c` (the vector spans lanes inside one slot, so `c * (2^k - 1) + d + w <= c * 2^k = count`), or for a read-only periodic table of period `2^k >= w - 1` whose tail element `j` in `[0, w - 1)` is a mirror of element `j`, written by constant generation, `table_set`, and `table_commit`. Circular buffers that wrap (delay lines and history buffers) are accessed by time-packed steps with per-lane masked scalar loads and stores, each lane masked on its own, never by one contiguous vector access.
  - With the layout theorem, the touched bytes are inside the region, and the region is inside the slab, the constant area, or the `wasm32` memory.
  - Byte offsets stay below 2^27, so scaling and displacement cannot overflow.
- **Alignment:** the checker records the byte alignment each access is proven to have (region alignment plus index stride).
  - Lowerings use only instructions valid at that alignment: unaligned-capable NEON loads and stores on normal memory, `v128.load` and `v128.store` whose alignment immediate does not exceed the proven alignment, and `vld1q_f32`-style intrinsics in C11.
  - Atomic words are naturally aligned by layout, as AArch64 `ldar`/`stlr` and `wasm32` atomics require.
  - Negative tests cover a misaligned atomic site and an oversized constant table.
- **Host pointers** are outside this proof. Entries touch host memory only in fixed templates: the planar pointer arrays and `[0, frames) x channels` samples in the prologue and epilogue, `[0, n)` records in `ring_push_n`, `[0, n)` floats in `table_set`, `[0, n)` doubles in `bank_set`, and one `uint32_t` in `position`. They rely on the host obligations of §5.6.

### 6.3 Work

- **Cost semantics** (one definition, shared by the checker and the Lean model):
  - each executed operation costs 1;
  - a counted loop costs, per iteration, its body plus 1 for the test and step, plus 1 to exit;
  - a bounded loop is costed at its maximum iteration count, early exit or not;
  - an `if` costs 1 plus the arm taken;
  - a segment loop costs `A_seg * frames + K_seg * segments`, with `A_seg` the per-frame body and loop-control cost and `K_seg` the per-segment cost (event application or block processing included).
- **Segments and blocks:** a call has at most `E + 1 + sum over block nodes b of ((frames + B_b - 1) / B_b + 1) + sum over control nodes c of ((frames + P_c - 1) / P_c + 1) + sum over crossfaded filters f of ((frames + L_f - 1) / L_f + 1)` segments, where `B_b` is a block size, `P_c` a control period, and `L_f` a crossfade length. Every block and control step due at a boundary is charged, including several at one shared boundary; a certificate fixture uses a period-one control node with no events. Each block node `b` with block cost `C_b` is charged `((frames + B_b - 1) / B_b + 1) * C_b` per call, not `C_b` per frame, each control node `c` with cost `C_c` is charged `((frames + P_c - 1) / P_c + 1) * C_c`, and every step at a shared boundary is charged.
- **Bound:** the checker computes constants `A`, `B_ev`, and `C` with `cost entry env <= A * frames + B_ev * E + C` for every admitted environment (`frames <= max_frames`). The drain's `E` steps are charged in full, including the unit it inspects and leaves in the ring. The prologue, epilogue, drain, bank copy, validation, and crossfade are IR code and are included.
- **Ceiling:** each shipped kernel declares a ceiling, and the build fails when the certified maximum `W_max = A * max_frames + B_ev * E + C` exceeds it. Raising a ceiling is a reviewed change. This bounds operations, not cycles; time is measured (§10).

### 6.4 Lean 4 theorems

- **Files:** Lean proofs pass through `bench/verify/run_verify.aln --verify-acr-file`, whose import allowlist (`rv-import-root-allowed-p` in [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln)) admits only `Init`, `Std`, and a few named Alien proof modules. So:
  - `audio_rt.cert` generates one self-contained, Init-only file, `bench/verify/audio_rt/AdspCertificates.lean`: the shared model followed by the theorems of every checked-in kernel.
  - Proofs about extracted Alien helpers go in `bench/verify/audio_rt/AdspHelpers.lean`, which imports only the existing allowlisted `AlienPrelude`. Its extracted definitions sit in a delimited generated region.
  - `make verify-audio-rt` first regenerates both generated parts (`AdspCertificates.lean`, and the extracted region with `alien --expand-macros` plus `alien-lean --roots`) and fails on any byte difference, then runs `--verify-acr-file` on both files.
  - The driver emits an equivalent self-contained file for any other kernel on request.
  - Wave 1 lands this gate first, before any certified kernel, including the extraction and proof of one nontrivial helper (the voice allocator).
- **Shared model:**
  - the index grammar with `Int` evaluation for the exact domain and `BitVec 32` evaluation for the modular domain;
  - `exact_eval_eq_word_eval`: when every node lies in the signed 32-bit range, the two evaluations agree;
  - `mask_range`: `mask k e` lies in `[0, 2^k - 1]` for every 32-bit `e`;
  - the loop, bounded-loop, and segment program types with the cost semantics of §6.3;
  - `segments_partition` and `blocks_partition`: for any number of event, block, control, and crossfade boundary sources, segments cover `[0, frames)` exactly, in order, with at most the count of §6.3;
  - `cost_segments_le` and `cost_blocks_le`: the segment and block cost rules of §6.3;
  - `split_invariant`: the scheduler template, over abstract steps (arbitrary functions of their inputs), produces the same outputs and final DSP and scheduler state, excluding drain bookkeeping, for one call as for any sequence of calls covering the same frames, under the assumptions of §5.4 (identical admitted events, all on time, no exhausted budget). The proof is by induction over frames and boundaries.
- **Per kernel:**
  - `<k>_layout_ok`: regions are disjoint and inside the slab, the constant area, or the `wasm32` memory (`decide` or `omega`);
  - `<k>_access_in_bounds`: every access in bounds for all admitted environments, from the relational facts and `omega`;
  - `<k>_work_bound`: the work bound and its ceiling (`simp` plus `omega`).
- **Ring and event template:** lowering emits the drain, classification, and group admission from one fixed IR template, which the shared model contains. Proven over operation traces by induction:
  - `ring_no_overflow`, `ring_fifo`, and `ring_wrap_ok`: occupancy and slot arithmetic under 32-bit wraparound;
  - `drain_within_prefix`: the drain reads only slots inside the published prefix, for arbitrary slot contents;
  - `malformed_skipped`: every malformed unit is skipped in bounded steps, so the drain stops only at the end of the published prefix (including an empty one), the budget, a group that does not fit, or a well-formed future unit;
  - `group_atomic`: a unit's effects apply only after the whole unit validates, so a group is applied whole or not at all;
  - `applied_frames_monotone`: applied frames never decrease;
  - `when_delta_ok`: the modular time comparison is correct while `|when - pos| < 2^30`.
- **Extracted helpers** (`AdspHelpers.lean`): `alien-lean` extracts the pure Alien reference model of the voice allocator, written with explicit `mod 2^32` arithmetic where it models words. `voice_alloc_unique` and `voice_alloc_bounded` (no voice assigned twice, bounded search) are proven over that model.
- **Every public theorem** has `#print axioms`, and both files pass with `0 sorry`.
- **Limits, stated plainly:**
  - Lean checks IR-level facts. That emitted code matches the IR is checked by the access and structure audits (§6.6) and differential tests (§7.5), not by a verified compiler.
  - The voice allocator in the IR is differentially tested against its proven Alien model, not proven itself.
  - The template parts of the bounds, work, ring, and split-invariance theorems cover the shared templates over abstract steps; that a concrete kernel emits those templates unchanged and instantiates them with its steps, and that its packed execution equals frame-by-frame execution, are checker facts.
  - The coefficient-bank validator and all floating-point accuracy are tested, not proved.
  - Memory ordering of the ring follows the release-acquire message-passing pattern and is stress-tested; the Lean ring model is sequential.

### 6.5 Object audits

Each release object, from every backend, is audited (sanitized test builds, which reference sanitizer runtimes, are not release objects):

- Zero undefined symbols, so no allocator, lock, or library call.
- Every instruction belongs to the emitter's permitted instruction set. Direct AArch64 objects therefore contain no `svc`, `hvc`, `smc`, `brk`, `udf`, system-register access other than `FPCR` and `FPSR`, or exclusive or atomic instruction outside the header words; C11 objects are checked against the same list of forbidden instructions.
- No use of `x18`, and a 16-byte aligned `sp` at every instruction.
- No `unreachable`, trapping float-to-int truncation, unguarded `i32.div_s`, `i32.rem_s`, or `i32.div_u`, `memory.grow`, import, or table in `wasm32` modules, and a memory declaration (initial and maximum pages, shared flag) and active data segments that match the certified layout exactly; a fixture that shrinks the declared memory while leaving the code unchanged must fail.
- No writable executable section, and a `.note.GNU-stack` section in ELF objects.
- No unwind tables and no personality routines. The C11 commands of §7.2 disable both; if an Apple toolchain still emits compact-unwind entries for a C11 object, they are the one listed difference for C11 objects.
- The two-tier symbol scope of [TOUCH-WAVE3 §B.2](TOUCH-WAVE3.md#b2-native-object-symbol-scope): exported entries hidden (ELF `STV_HIDDEN`, Mach-O private extern), every interior symbol local.
- Entry binding: the audit derives every externally reachable entry point from the decoded object (each ABI symbol's address, each `wasm32` function export) and requires it to be the exact body audited for that name's signature and checked IR. A fixture retargets only the planar `process` symbol to the interleaved body.
- Stack frames within the checked limit.

### 6.6 Access and structure audits

`audio_rt.audit` decodes every direct AArch64 and `wasm32` object and checks it against the checked IR from which it was emitted. The emitters tag each memory instruction with an audit class and an IR site:

1. **Slab and constant-table accesses:** direction, width, region, proven alignment, and address must match the certified site. Each address is a region base fixed at entry plus one composed index in exactly the grammar of §6.2: a constant, plus loop counters, segment starts, and `vec_len << k` remainder bases times constants, plus masked (AND with `2^k - 1`) or `clamp_s` terms times constants. The audit recomputes every term through reaching definitions: each mask or clamp must dominate its multiply in the control-flow graph, with no other definition of its register reaching the multiply. For constant tables addressed by `adrp`/`add`, the audit also checks each relocation's symbol and addend against the certified table, and derives each table's guaranteed alignment from its section's alignment and its offset, which must cover the alignment the certificate claims (a negative fixture over-aligns a table).
2. **Stack:** `sp`-relative, inside the entry's frame, naturally aligned. Prologues and epilogues come from fixed templates, checked on every exit path: each callee-saved register (and `x29` and `x30` in a frame record) is saved to its own slot and restored from that unmodified slot, `sp` is restored, and `ret` returns through the incoming link register.
3. **Slab header:** the fixed header offsets, with acquire and release instructions exactly on the three atomic words.
4. **Host arguments:** only inside fixed templates: the `in` and `out` pointer arrays and their samples at `[0, frames) x channels` in the prologue and epilogue, `evs` at `[0, n)` 24-byte records in `ring_push_n`, `data` at `[0, n)` floats in `table_set`, `coeffs` at `[0, n)` doubles in `bank_set`, and one aligned `uint32_t` store to `pos` in `position`.

- **Dataflow:** for every address base, index term, loop bound, mask or clamp input, divisor, and dividend of a trap-capable division, the audit computes reaching definitions over the decoded code, treating stack slots as locations, and requires that only the canonical definition emitted for that IR value reaches each use. A reload on such a chain must be reached only by that value's own spill, at the exact slot and width, with no overlapping store in between; a negative fixture redirects an ordinary spill into a safety-critical slot.
- **Ring protocol:** the producer and drain templates are audited as fixed templates: each release store's source must be the certified counter update (`prod + n` for the producer, the advanced consumer index for the drain), every payload write must precede the producer's release, and every `event_stage` copy must precede the consumer's release. A negative fixture changes only the release store's source operand.
- **Bound computations:** the instruction sequences that compute bounds and work facts (segment lengths as the minimum of the remaining frames and the next boundary distance, loop bounds, `vec_len` and `rem_len`, clamped fill counters) come from fixed templates, and the audit checks each decoded sequence against its template, not only the branch that consumes it.
- **Branches:** every branch that establishes a fact the certificate relies on (frame and argument admission, loop exits, segment and block boundaries, division guards) must have the decoded predicate, polarity, and compared operands of its IR test, with the reaching definition of its condition flags being that test's compare. The edge that the IR test's success takes must be the one that dominates the dependent operations. A flag-setting instruction slipped in between fails the audit. For every instruction that could trap (a `wasm32` division or remainder; trapping truncations are excluded by §6.5), the audit traces each operand its safety depends on, the dividend as well as the divisor, and checks that the guard constrains exactly the values the instruction consumes; a fixture changes only a signed division's dividend.
- **Structure:** the decoded control flow must be exactly the IR's loop nest. Each loop has one backward branch, its counter advances by the IR step, and its exit compares against the register holding the IR bound. There are no other backward branches, no indirect branches, and no calls.
- **Relocations:** the whole relocation table is checked against a closed list of allowed types, sites, targets, and addends (only the constant-table `adrp`/`add` pairs of §7.4). Branches inside an entry are resolved by the emitter and carry no relocation.
- A memory instruction outside every class, any mismatch, an extra write or branch, or a relocation outside the list fails the build.
- **Negative tests** must fail the audit:
  - a wrong width, direction, or region;
  - a removed mask, a wrong mask immediate, or a mask on another register;
  - a clobbered loop bound, index, divisor, or dividend between definition and use, with the access and branch encodings unchanged;
  - an inverted division guard, an off-by-one loop exit predicate (`b.ge` changed to `b.gt`), an inverted frame-admission branch, and clobbered condition flags between a compare and its branch;
  - a mismatched vector remainder base;
  - a segment length computed as the maximum instead of the minimum, with the consuming branch and memory instructions unchanged;
  - a wrong stride constant, and a mask applied after its multiply instead of before;
  - a retargeted constant-table relocation, and an added relocation on a frame-admission branch with its instruction bytes unchanged;
  - a frame record that saves another register in place of `x30`;
  - an extra backward branch.
- **Remaining trust:** the audit does not check the arithmetic each instruction computes; differential tests cover that (§7.5).

### 6.7 Runtime evidence

- **RealtimeSanitizer:** on Linux and macOS with Clang 20 or newer and its runtime, shims and C11 kernels run under `-fsanitize=realtime`, with callbacks marked `[[clang::nonblocking]]`. Without the runtime, the check prints `[SKIP]`.
- **Interposer:** a library preloaded with `LD_PRELOAD` (Linux, and Android emulator executables) or `DYLD_INSERT_LIBRARIES` (macOS) aborts when an allocation, lock, sleep, or I/O function is called while a thread-local in-callback flag is set. It runs where RealtimeSanitizer is unavailable.
- Both cover only the callback paths their tests exercise, on those targets (§2.3).
- The reference evaluator bounds-checks every access dynamically, so differential runs would also expose a wrong certificate on the tested inputs.

## 7. Backends

### 7.1 Reference evaluator (`audio_rt.eval`)

- Pure Alien interpreter of the IR, used as the semantic oracle. It bounds-checks every access.
- `f32` addition, subtraction, multiplication, division, and square root run in `f64` with round to nearest even and then round once to `f32`. That gives the correctly rounded `f32` result, because binary64 has at least 2 x 24 + 2 = 50 significand bits (it has 53).
- `fma(a, b, c)` on `f32`:
  1. `p = a * b` in `f64`, which is exact.
  2. If `p` or `c` is not finite, the result is `RN32(p + c)`.
  3. Otherwise `s = RN64(p + c)`, and `e = (p + c) - s` exactly by `TwoSum`. If `e != 0` and the last significand bit of `s` is 0, `s` moves one ulp toward `s + e` (round to odd).
  4. The result is `RN32(s)`. Round to odd in a format with at least two more bits than the target makes this final rounding correct, and an exact zero keeps the IEEE sign rule of `RN64(p + c)`.
- The test vectors include `(1 + 2^-23) * 1.5 - 2^-149`, which is just below a binary32 midpoint: plain double rounding returns the wrong neighbor, and the procedure above returns the right one.
- Integer-to-float conversions round exactly with integer arithmetic; the test vectors include `2^62 + 2^38 + 1`, which rounds up when converted directly to `f32` but down through `f64`.
- NaN results are canonicalized exactly where the IR applies `canon`.

### 7.2 C11 (`audio_rt.emit_c11`)

- **Two artifacts from one translation:**
  - *Freestanding AArch64 objects* for iOS, the iOS Simulator, macOS, and Android, the portable fallback, with the §6.5 audits only (§2.3).
  - *An x86-64 host oracle* for CI. It is built with `-mfma` only after a usable-FMA check on the machine that runs it (CPUID FMA, AVX, and OSXSAVE, and XCR0 enabling XMM and YMM state, as `src/xa_comp_mod_tramp.aln` checks); otherwise it uses an emitted software `f32` FMA (the procedure of §7.1 in C), and CI exercises that path on FMA hosts too. Hardware FMA is selected by `defined(__FMA__) || defined(__ARM_FEATURE_FMA)`.
  - *Sanitized test builds* of the oracle run under ASan and UBSan. They reference sanitizer runtimes, so they are test artifacts, not release objects, and the §6.5 audits do not apply to them.
- **Toolchain:** Clang 18 or newer, or Apple Clang 16 or newer, and Clang 20 or newer for RealtimeSanitizer runs. GCC is not supported.
- **Build commands:**
  - AArch64: `clang --target=<triple> -std=c11 -O2 -ffreestanding -fno-builtin -fno-math-errno -fno-fast-math -ffp-contract=off -fno-strict-aliasing -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-stack-protector -ffixed-x18 -fvisibility=hidden -c kernel.c`, where the triple is `arm64-apple-ios17.0`, `arm64-apple-ios17.0-simulator`, `arm64-apple-macos14.0`, `aarch64-linux-android29`, or `aarch64-linux-gnu` (for `qemu-aarch64` tests).
  - x86-64 oracle: the same flags without `-ffixed-x18`, with `--target=x86_64-linux-gnu` and, when available, `-mfma`.
  - A golden test checks that each command's object passes §6.5.
- **Idioms:** the translation contains no aggregate copies, no zero-initialized arrays, and no library calls. Slab fields are read and written with fixed-size `__builtin_memcpy` between the slab and typed locals, which compiles to single loads and stores and is defined for any allocated storage; header atomics use the `__atomic` builtins. Copies are element loops. The symbol audit fails the build if the compiler still synthesizes a helper call.
- **Spelling of each operation:**
  - square root: `__builtin_sqrtf` and `__builtin_sqrt`, or `vsqrtq_f32` for vectors;
  - fused multiply-add: `__builtin_fmaf`, or `vfmaq_f32` for vectors;
  - header atomics: `__atomic_load_n` and `__atomic_store_n` with `__ATOMIC_ACQUIRE` and `__ATOMIC_RELEASE` on aligned `uint32_t` words, lock-free on every target;
  - bit casts: unions;
  - float to integer: `x != x ? 0 : x >= 2147483648.0f ? INT32_MAX : x < -2147483648.0f ? INT32_MIN : (int32_t)x`;
  - shifts: the count is masked to the width;
  - `clz32` and `clz64`: zero tested first;
  - `mulhi_s` and `mulhi_u`: the high half of a 64-bit product (no 128-bit types);
  - saturating operations: explicit compare and select;
  - division: zero and `INT_MIN / -1` tested first;
  - other integer arithmetic: computed in `uint32_t` and `uint64_t`, converted with the two's-complement behavior Clang defines.
- A static assertion requires `FLT_EVAL_METHOD == 0`.

### 7.3 `wasm32` SIMD128 (`audio_rt.emit_wasm`)

- Writes a module that defines and exports its own memory with fixed initial and maximum pages (no growth), plus the exports of §5.6. It has no imports, tables, exception handling, or tail calls. Constant tables are active data segments outside the slab range.
- **Two variants of each module:**
  - *shared*, for cross-origin isolated pages: the memory is declared `shared`, and the three header words use `i32.atomic.load` and `i32.atomic.store`, which require their natural alignment;
  - *unshared*, for every other page: the ring is private to the worklet thread (§8.3).
- **Instructions:** `f32x4` and `f64x2` arithmetic, `f32x4.pmin`/`f32x4.pmax`, comparisons, `v128.bitselect`, saturating truncation (`i32.trunc_sat_f32_s`, `i32x4.trunc_sat_f32x4_s`), `i16x8.add_sat_s`, and `v128.load`/`v128.store` with constant offsets and alignment immediates no larger than the proven alignment.
- **Division:** `i32.div_s` traps on a zero divisor and on `INT_MIN / -1`, and `i32.rem_s` traps on a zero divisor. Both always sit behind the guards of the total form.
- Validated and run under Node (V8) and Bun (JavaScriptCore) as engine tests, and in browsers for the `[BROWSER]` tier (§10.5).

### 7.4 AArch64 NEON (`audio_rt.emit_a64`)

- **Calling convention:** leaf functions under AAPCS64.
  - Prologues save the callee-saved `x19`-`x28` and the low 64 bits of `v8`-`v15` that a kernel uses.
  - An entry that needs stack pushes a frame record (`x29`, `x30`) and sets `x29`; an entry without stack leaves both untouched.
  - `sp` stays 16-byte aligned, no red zone is used, and `x18` is never touched.
  - Tests fill callee-saved registers with sentinels and check them after success and after every error exit.
- **Unwinding:** objects carry no unwind tables. Kernels never throw and never call, so nothing unwinds through them, and frame records keep frame-pointer backtraces working for profilers and crash reports. A test takes a frame-pointer backtrace inside a kernel on macOS.
- **Register allocation:** linear scan over the structured program, with loop-carried live ranges extended across each loop.
- **Objects:** `arm64` (never `arm64e`).
  - Mach-O with `LC_BUILD_VERSION` platform 1 (macOS, minimum 14.0), 2 (iOS, minimum 17.0), or 7 (iOS Simulator, minimum 17.0).
  - ELF64 for Android API 29.
  - Constant tables in `__TEXT,__const` or `.rodata`, whose section alignment is at least the strongest alignment any table in it claims (2^4 by default), addressed by `adrp`/`add` relocation pairs as in [TOUCH-WAVE3 §B.5](TOUCH-WAVE3.md#b5-assembly-object-writers-and-release-link).
- **Encoding tests:** every instruction form has golden encodings against the bytes `clang --target=aarch64-linux-gnu -c` assembles from the same mnemonic. The tests reject `fmin`, `fminnm`, `fmax`, `fmaxnm`, `frecpe`, and `frsqrte`.
- **Link checks:**
  - Linked Android libraries have no text relocations, a non-executable stack, and 16 KiB aligned `LOAD` segments, checked with `readelf` rather than assumed from linker flags.
  - Packaged APKs store native libraries uncompressed at 16 KiB aligned offsets, checked with `zipalign -c -P 16`.
  - Apple slices link in an Xcode project for each platform.

### 7.5 Differential matrix

- Reference evaluator against C11 on x86-64 (native) and AArch64 (`qemu-aarch64`).
- Against `wasm32` under Node and Bun.
- Against NEON code: the ELF writer also emits freestanding test executables (a `_start` stub over embedded test vectors, results written with raw system calls) that run under `qemu-aarch64` on Linux. Mach-O objects run natively in a C harness on macOS.
- Comparisons follow §5.7: outputs bit for bit, persistent regions after `canon`.
- Inputs:
  - random graphs from the node library, and random parameters and tables;
  - event streams that are late, future, out of order, equal-time, grouped, malformed, and ring-full, with counters seeded just below 2^32;
  - split and unsplit calls;
  - adversarial signals: NaN, infinities, subnormals, full-scale square waves, and silence.
- A missing tool prints `[SKIP]`, never a pass.

## 8. Host integration

### 8.1 CoreAudio (iOS and macOS)

- **Units:** RemoteIO (iOS) or the HAL output unit (macOS). Output element 0 takes float32 non-interleaved samples with the speaker bus's channel count on its input scope (`channels_out` for a kernel without a send bus, §8.5).
- **Admission ceiling:** each shim declares a host-slice ceiling `H_max` (4096 by default), an application limit rather than a platform guarantee:
  - `kAudioUnitProperty_MaximumFramesPerSlice` (global scope) is set to `H_max`;
  - `preferredIOBufferDuration` (iOS) or `kAudioDevicePropertyBufferFrameSize` (macOS) requests the target buffer size;
  - after `AudioUnitInitialize`, and after every configuration change, the shim reads back the effective format and maximum slice and refuses to start when they disagree with the kernel or exceed `H_max`.
- **Callback:**
  - After acquiring the ready word (§8.6), it first checks `frames <= H_max`, before touching any buffer; an oversized slice returns `kAudioUnitErr_TooManyFramesToProcess` without touching sample storage, whether the gate is open or closed.
  - It then checks that `ioData` is non-null, `ioData->mNumberBuffers` equals the speaker bus's channel count, and every buffer has `mNumberChannels == 1`, a non-null `mData`, and `mDataByteSize >= frames * 4`.
  - It then splits `frames` into chunks of at most `max_frames`, at most `ceil(H_max / max_frames)` kernel calls.
  - On a failed buffer check, after passing through the gate (§8.6), it writes zeros only to buffers whose pointer and size passed (nothing if the gate was held), counts the error, and returns a nonzero render status, whatever the gate state. A rejection on a `CLOSED` gate with valid buffers zeroes them, sets `kAudioUnitRenderAction_OutputIsSilence`, and returns success; a rejection on a held gate writes no samples and returns a nonzero render status (§8.6). After a negative kernel status on a chunk, it keeps the frames that earlier chunks rendered, zeroes the failed chunk and the rest of the slice, makes no further kernel calls, and returns success, setting `OutputIsSilence` only when no chunk rendered; a test renders a nonzero first chunk and injects a failure into the second. Every callback still passes through the gate, which records its capture loss (§8.6).
  - It sends no Objective-C or Swift messages.
- **Route and rate changes:** on a route change, interruption, or sample-rate change, a control thread stops and disposes the unit (§8.6), follows the restart order of §4.2 step 7 (select the matching per-rate kernel and its slab, then `init`, rebuild, and replay), and creates and starts a new unit.
- **Voice processing:** the shim never requests the voice-processing I/O unit. On iOS it also uses the `AVAudioSession` mode `.measurement`, which minimizes system-supplied processing; macOS relies on not requesting the voice-processing unit. Reports record the tested route and the effective session settings, and no report claims unprocessed capture unless it was verified independently.
- **Timing without a device:** on macOS, `AVAudioEngine` real-time manual rendering is driven from a thread with the time-constraint scheduling policy, released periodically with `mach_wait_until`.
- **Packaging:** static archives or an XCFramework per slice, as [`docs/MULTI-TARGET.md`](MULTI-TARGET.md) describes for Alien libraries.

### 8.2 AAudio (Android) and Oboe

- **Negotiation:** the shim requests float samples, the device-facing channel count (the speaker bus for output streams and the capture bus for input streams, §8.5), and a rate from the kernel's rate set, with low-latency performance mode and exclusive sharing when available. When exclusive mode cannot provide the rate, it accepts shared mode with platform resampling. After opening, it logs the negotiated performance mode, sharing mode, format, rate, and channel count, and closes the stream without starting when they do not match the kernel.
- **Sizes:** the burst size (`AAudioStream_getFramesPerBurst`), buffer capacity, buffer size (set to two bursts), and the per-callback `numFrames` are distinct, and the shim records the observed range of `numFrames`. It requests a buffer capacity of at most `H_max` (4096 by default) with `AAudioStreamBuilder_setBufferCapacityInFrames`, and closes any stream whose negotiated capacity exceeds `H_max`. A data callback never asks for more frames than the capacity, so:
  - together with `1 <= max_frames <= 4096`, an independent checked kernel invariant (a negative fixture compiles a zero-capacity kernel, and shims refuse one at startup; `process` with `frames = 0` stays legal), every callback becomes at most `ceil(H_max / max_frames)` kernel calls, so its kernel IR work is at most that many times `W_max`. The shim's own copies and gate operations are bounded loops and lock-free atomics; on baseline Armv8.0 cores without LSE atomics, the gate's and the shim counters' atomic read-modify-writes are load-exclusive/store-exclusive retry loops with no fixed retry bound, so the proven bound covers kernel IR work only;
  - a callback that nonetheless exceeds `H_max` returns `AAUDIO_CALLBACK_RESULT_STOP` without touching the buffer; a test injects one with the gate open, and one in the window before the gate first opens, and checks that no sample is written and that a teardown request and a restart follow;
  - after a negative kernel status on a chunk, the shim keeps the frames that earlier chunks rendered, zeroes the failed chunk and the rest of the callback, makes no further kernel calls, sets `GAP` before releasing the gate, and returns `AAUDIO_CALLBACK_RESULT_CONTINUE`, as on CoreAudio (§8.1); a test injects a failure into the middle of a three-chunk callback and checks the marker on the next successful call. Every `STOP` return, on any path, goes through one routine that first sets the stream context's teardown-request word, an atomic that the control thread polls, which then runs the §8.6 stop and close and the §4.2 restart order. A request on a context whose gate the control thread has already closed for retirement starts nothing new: for a final stop there is no restart, and for a restart the one in progress replaces the context.
- **Xruns:** `AAudioStream_getXRunCount`, reported as AAudio xruns.
- **Disconnects:** `AAUDIO_ERROR_DISCONNECTED` (a headset change, a stolen exclusive stream) arrives on the error-callback thread, which only signals a control thread. That thread runs the §8.6 stop and close, then reopens, renegotiates, and follows the restart order of §4.2 step 7, which selects a per-rate kernel and slab and rebuilds rate-dependent settings when the rate changed. Reopens are counted and excluded from steady-state claims.
- **Oboe:** an `oboe::AudioStreamDataCallback` host runs both the C++ comparator DSP and the Alien kernel, so both arms share one I/O path. A raw AAudio arm runs as well.
- **Linking:** objects link into the app's shared library with NDK clang, `-fvisibility=hidden`, and `-Wl,-z,max-page-size=16384`, and §7.4's link and package checks run on the result.

### 8.3 AudioWorklet (web)

- **Startup handshake:**
  - The main thread checks feature support (`WebAssembly.validate` of the SIMD module, `crossOriginIsolated`) and picks the shared or unshared variant. Before compiling, it checks the module bytes' hash against the manifest's object hash, and after instantiation the processor checks the module's exported layout hash against the manifest; on any mismatch startup fails closed before memory is shared. A startup test uses two valid builds with identical bus shapes and different ring layouts. It creates the node with one input and one output per declared audio bus (host-generated buses get no port, `GainNode`, or `channelCount` entry) and `outputChannelCount` from the manifest; a kernel without input buses (an output-only synth) gets `numberOfInputs: 0` and no input mixing options, and the browser startup tests include one. Web Audio's `channelCount` is one value for all inputs of a node, so each audio input bus other than capture gets a `GainNode` in front of it (capture uses the per-chain `GainNode`, splitter, and merger of §8.5, and its fill and validity are all-or-nothing) with `channelCountMode: "explicit"` and `channelCount` equal to that bus's width, which down-mixes and up-mixes as the Web Audio specification defines. The worklet node itself uses `channelCountMode: "explicit"`, `channelInterpretation: "discrete"`, and `channelCount` equal to the widest input port (the capture port carries its bus width plus the marker channel of §8.5, at index `width_capture`), so widening only zero-pads and the glue takes the first `width_b` channels of each bus `b`. The `GainNode`s keep the default `"speakers"` interpretation for their own mixing. A test drives a mono bus next to a 6-channel bus with distinct signals.
  - It compiles the module and passes the `WebAssembly.Module` through `processorOptions`. Where the browser refuses to clone the module, it passes the bytes instead, and the processor compiles them during construction, which counts as setup.
  - The constructor instantiates the module and, after the hash and getter checks, checks that `max_frames()` covers the render quantum length, which the main thread passes in `processorOptions` (the context's `renderQuantumSize` where the browser exposes it, otherwise 128); a startup fixture runs a 64-frame kernel on a 128-frame context, which must post an error. It then calls `init` at the context's actual `sampleRate`, applies the setup values passed in `processorOptions` (`param_set`, and `table_commit` and `bank_commit` from staged data), creates every typed-array view once, and posts a ready message reporting the variant and feature checks only when all of that succeeds. Otherwise it posts an error, and its `process` outputs silence.
- **`process(inputs, outputs, parameters)`:**
  - It first validates the shape: every output bus the manifest declares (`outputs[b]`) exists with its declared channel count, every output channel has the same length `frames`, and `frames <= max_frames`. Otherwise it fills every provided output channel with zeros, counts the error, and returns.
  - For every audio input bus the manifest declares (`inputs[b]`) other than capture, which follows the all-or-nothing rule of §8.5, channels whose length equals `frames` are copied into that bus's `io` views with `set`. Missing channels (an unconnected input has zero), and channels of another length, are zero-filled with `fill(0)`; extra channels and undeclared buses are ignored.
  - It fills host-generated input buses as §8.5 specifies, then calls the kernel's `process(frames)`. On a negative status it fills the outputs with zeros; otherwise it copies each output view into `outputs` with `set`.
  - Views have exactly the quantum's length, so `set` copies the admitted extent only. Views are recreated only if the quantum length changes, which is counted and excluded from steady-state claims.
  - It creates no objects, closures, or subarrays, and until disposal it returns `true` on every path, silence paths included, so the processor stays alive.
- **Events, shared variant:** the processor posts `memory.buffer`, a `SharedArrayBuffer`, to the main thread. A JavaScript producer there implements `ring_push_n` over typed views of that buffer with the batch validation of §5.5, `Atomics.load` and `Atomics.store` on the header words, and the offsets from the manifest. Conformance tests run the same batches through it and through the native producer.
- **Events, unshared variant:** a demand-driven single-grant protocol bounds every queue:
  - the processor posts a grant only when at least `G` ring slots are free and no grant is outstanding, and every grant reserves exactly `G` slots, so any whole unit fits. When fewer than `G` are free, it posts the grant after a later `process` frees enough;
  - the main thread holds a grant while it has nothing to send, so an idle stream exchanges no messages. When it has events, it answers with at most `G` records, in whole units. It queues further whole units for later grants, up to a stated queue limit, and drops whole units beyond that limit, counting them;
  - events on this path carry an integer frame offset relative to receipt, `0 <= offset < 2^30`, instead of an absolute `when`. The processor keeps a lead, the frames until its newest stamped event, which starts at 0 and drops by `frames` (not below 0) after every kernel `process(frames)` call that succeeds, exactly when `pos` advances, whatever the capture validity or sample values; only quanta whose kernel call is skipped or fails leave it unchanged (a fixture follows successful quanta with absent capture by an immediate event and checks its exact applied frame). The message handler validates the whole answer first, reads the live `pos` once, and stamps unit by unit with `eff = max(offset, lead)` and `when = pos + eff`, carrying `eff` forward as the lead; every member of a group gets its head's time. The new lead is committed only after `ring_push_n` succeeds. Since `0 <= eff < 2^30`, `|when - pos| < 2^30` holds after any idle span and across the wrap of `pos`, and stamped times never decrease. An answer with an offset out of range, or with offsets that decrease within it, is rejected whole (its reservation is still released), and raised stamps are counted. Tests send a future event followed by an immediate one across grants, with a rejected quantum between two answers, and immediate events after idle spans longer than 2^30 and 2^31 frames;
  - the handler writes the stamped answer into the mailbox, calls `ring_push_n`, and releases the reservation before it can post the next grant. At most one grant and one answer are ever outstanding.

  That handler allocates on the audio thread's JavaScript heap, so this path is excluded from zero-allocation claims, and the harness reports which path ran.
- **Control:** the direct setters (`param_set`, `table_commit`, `bank_commit`) run only during setup, before the processor reports ready. While audio runs, parameter and bank changes are events (parameter events and bank groups) through the ring, in either variant, so they follow the timeline and crossfade rules of §5.5. Tables cannot change while audio runs; a new table means a fresh `AudioWorkletNode`. The main thread never writes tables or banks. Re-initializing on the web means creating a fresh node, and the old node is retired one way:
  1. its producer stops, and the main thread posts a dispose message. On receipt, the processor permanently disables the kernel: from then on `process` returns `false` without calling the kernel or touching the slab, and its message handler ignores everything except observation probes. It then posts a disposal acknowledgment;
  2. the main thread retires the capture controller's current chain (§8.5), disconnects every other upstream source from the old node's per-bus `GainNode`s, disconnects each of those `GainNode`s from the node, and disconnects the node's outputs, so no connected input keeps it processing;
  3. it waits, with a bounded timeout, for the acknowledgment, which alone establishes that no callback or message can run the kernel or touch the slab again. Retirement is complete once the acknowledgment has arrived and the graph is disconnected. Probes then serve as diagnostics only: each reply carries the processor's `process` call count and `currentFrame`, and a report says that no calls were observed across at least one render quantum, that rendering made no progress (for example in a suspended context), or that the processor was invoked after the acknowledgment; in the last case the fixture independently asserts that the invocation neither called the kernel nor touched the slab. The acknowledgment, not the diagnostic, remains the quiescence criterion. A missing acknowledgment is a failed retirement, and only then does the node stay referenced;
  4. it closes `node.port` and drops every reference to the node, its `GainNode`s, and its retired capture chains (the attachment and its listeners move to the replacement node, §8.5).

  Tests replace a node repeatedly in one live context, including a render quantum that arrives just after the acknowledgment and a context suspended before the probes finish.
- **Capture:** microphone input uses `getUserMedia({audio: {echoCancellation: false, noiseSuppression: false, autoGainControl: false}})`, and reports log the effective track settings.

### 8.4 Linux periodic harness (development and CI)

- A thread with `SCHED_FIFO` priority where permitted (otherwise `SCHED_OTHER`, with a printed warning) wakes on absolute `clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME)` deadlines at the buffer period. It calls `process` and records start, finish, and deadline on `CLOCK_MONOTONIC`, plus thread CPU time.
- Linux numbers are development indicators only and are never published as headlines.

### 8.5 Capture and full duplex

- **Buses:** a voice kernel has three input buses and two output buses:
  - inputs: *capture* (the microphone), *far end* (the remote or playback audio to render), and a one-channel, host-generated *capture-validity* bus. The shim fills it frame by frame with 1.0 where capture is contiguous real capture, and with 0.0 for every zero-filled or repeated frame and for the first delivered frame after a dropped one (a discontinuity before a real sample); a marker due after the last frame of a callback carries over to the first frame of the next. Whenever capture time passes without a successful kernel call (a failed check, an oversized slice, a gate rejection, a negative status on a chunk, a stream stop and restart, or a web shape or status rejection), the first frame of the next successful call gets 0.0, and the event clock is unchanged. Native shims carry that marker in the gate word's `GAP` bit (§8.6), which records a loss atomically with a rejection, or before the owner's release, so an earlier chunk can never consume a later slice's marker; the single-threaded web glue keeps a plain flag, which starts set on every fresh node (as a native gate opens with `GAP`) and is cleared only by a successful kernel call with `frames > 0` on a single-source quantum, one whose capture is not absent (§8.5 Bus mapping). An admitted CoreAudio callback also marks frame 0 of its own call when its `inTimeStamp->mSampleTime` differs from the previous admitted callback's plus that callback's frame count, under the validity rule of the inferred-glitch check (§2.4); gate-recorded losses do not depend on timestamp validity. Tests cover a rejected web quantum followed by a valid one (frame 0 checked for 0.0), an injected native failed check followed by a normal callback, a rejection between an owner's chunks, an injected timestamp jump, and an invalid timestamp between two valid callbacks. The bus travels with the capture samples through host chunking, so the echo canceller sees every capture discontinuity the shims can observe, without using the event ring. Three losses are not observable and are stated limits: input drops inside a browser, before the worklet runs; the window between a browser track's state change (a mute, an end, or an application disable or stop) and the controller's disconnect taking effect, during which the source's silence is marked valid; and Android input overruns on streams whose xrun count is unsupported or stays 0. There the echo canceller's delay estimator is the only recovery;
  - outputs: *speaker* (the final render mix) and *send* (the processed microphone signal).

  The manifest declares each bus's channel count and its range in the `in` and `out` channel arrays: capture channels first, then far-end channels, then the capture-validity channel; speaker channels first, then send channels. The flattened totals (`channels_in`, `channels_out`) exist only at the kernel ABI: shims negotiate devices with the device-facing counts (capture for input, speaker for output) and assemble the kernel's channel arrays from the device buffers, preallocated FIFO-backed buffers for the far-end and send buses, and a preallocated, shim-filled validity buffer.
- **Reference:** the echo canceller's reference is a tap on the speaker bus after all render mixing, inside the same kernel call. It is the render signal at the kernel boundary, before platform conversion; the delay from there to the loudspeaker is handled by alignment.
- **Bus mapping:**
  - Capture comes from the platform input path below.
  - Far-end samples come from a lock-free single-producer FIFO that the app's decoder or network thread fills. An underflow is zero-filled and counted.
  - Speaker channels are the platform output buffers.
  - Send channels go to a lock-free single-producer FIFO that the app's encoder thread drains. When it is full, the newest frames are dropped and counted.
  - On the web, the worklet has two inputs (capture, far end) and two outputs (speaker, send), with `outputChannelCount` taken from the manifest, and the glue fills the capture-validity bus itself. All capture operations go through the glue's capture controller. Each chain, that is each connection, gets a fresh generation number `g`, strictly increasing and never reused within a node, in `[2^23, 2^24)`, so it is exact in `f32` and any sum of two or more lies outside that range. A chain shares no node with any other chain: the track's `MediaStreamAudioSourceNode`, a channel-mixing `GainNode` configured like the bus `GainNode`s of §8.3, a `ChannelSplitterNode`, and a `ChannelMergerNode` whose inputs are the split capture channels plus a `ConstantSourceNode` with offset `g`, started with `start(0)` before the chain is connected. The controller's connect and disconnect act on the merger-to-worklet edge, so the worklet's capture input carries the capture channels plus a marker in channel `width_capture`, and the marker travels through the same graph path as the samples. Each quantum, the glue treats capture as absent, zero-filling it and marking the whole quantum invalid, when the input has no channels, any capture or marker channel has a length other than `frames`, or the marker lies outside `[2^23, 2^24)`: a missing or unstarted marker reads 0, and overlapping chains sum past the range. An absent quantum with `frames > 0` also sets the glue's pending-gap flag (§8.5 Buses), which marks frame 0 of the next single-source quantum and clears only after that quantum's kernel call succeeds. Otherwise the glue marks frame 0 invalid when the marker differs from the last valid marker it saw (the first one a node sees only seeds the comparison). A live-to-live swap, a reconnect of the same track through a new chain, and every overlapping quantum are therefore marked in whatever order the connects and disconnects take effect, with no wait on the processor; the controller still disconnects the old chain before it connects the new one. When the range is exhausted, the controller replaces the node (§8.3) and starts again from `2^23`. Chains and attachments have separate lifetimes. Retiring a chain (whenever the predicate becomes false, on a reconnect or a swap, or on node retirement) disconnects its merger from the worklet first, then stops its `ConstantSourceNode` and disconnects its nodes; a chain owns no listeners. An attachment registers its track's `ended`, `mute`, and `unmute` listeners once, when the track is attached, even if it is muted or disabled and no chain exists yet, and events are routed by attachment identity. Retiring an attachment (an application detach, a swap to another track, an application stop, or disposal of the controller) retires its chain if it has one, then removes its listeners, so any queued event from its track is ignored. Node replacement does not retire the attachment: the old node first becomes terminal in the controller, which then rejects or routes to the replacement node every later request, application calls and track events alike; the controller retires the old node's chain, and the attachment connects to the replacement node through a fresh chain with a new generation when the predicate holds. Detection rests on two chain-local orderings, both of which the in-order control message queue guarantees: a chain's marker starts no later than its merger edge connects, and it stays present until that edge's disconnect takes effect, because the controller stops the `ConstantSourceNode` only after the disconnect. The claim of independence from ordering covers only the relative order of the old and new merger edges, and the connect-first fixture preserves both chain-local orderings. The controller connects the current chain exactly when the application wants capture and the attachment's track has `readyState` `live`, `muted` false, and `enabled` true. It re-evaluates that predicate on every attach, application stop, enable, and disable, and on every `ended`, `mute`, and `unmute` event, and ignores events from tracks of retired attachments; every reconnect builds a new chain with a new generation. An application stop through the controller reconciles at once (`MediaStreamTrack.stop()` fires no `ended` event); stopping a track behind the controller's back is unsupported. For an application disable or stop, the controller disconnects the chain first and then sets `enabled` false or calls `stop()`, and it enables before it connects. A disable suppresses delivery without ending the track, and a stop ends the targeted track; neither promises that the device is released or that the capture indicator turns off. Capture reads invalid from the quantum in which a disconnect takes effect. Tests check that connected but silent capture is marked valid; that capture detached by the controller, a track end, a mute, or a disable is marked invalid and reattaches without replacing the worklet; that a muted or disabled track, once its disconnect lands, differs from a live track carrying silence; that an old track's `ended`, `mute`, or `unmute` event delivered after a replacement attaches leaves the replacement connected and valid; that `unmute` while disabled, enable while muted, and attaching an already muted or disabled track all leave capture detached; that a live-to-live swap and a rapid reconnect of the same track are marked when the disconnect lands first, when the connect lands first (every overlapping quantum reads 0.0 throughout), and when both land together; that a sustained overlap followed at once by a third attachment marks the third attachment's first quantum; that after many mute and unmute cycles each unmute restores valid capture without a manual reattach and no retired chain is still playing; that a same-generation valid, absent, valid sequence marks frame 0 of the last quantum; that an attach to the old node while its disposal acknowledgment is pending connects nothing to it; that replacing the node while the attached track is muted, then firing `unmute`, reattaches capture on the new node with a new generation; that retiring a muted or disabled attachment with no chain removes its listeners, so a later `unmute` or `ended` has no effect; that node replacement with capture attached gets the acknowledgment, leaves no chain connected to the old node, and sees no kernel call or slab access after the acknowledgment (the observed processor call count stays diagnostic only, as in §8.3); that a late track event after retirement changes nothing; that stopping the current track through the controller detaches it without an `ended` event; and that the node has no port for the validity bus.
- **Clocks:**
  - iOS: RemoteIO with input enabled on element 1 (`kAudioOutputUnitProperty_EnableIO`, float32 non-interleaved on its output scope). The render callback pulls capture with `AudioUnitRender` on element 1 into a preallocated buffer list, so capture and render share one clock. On a nonzero status the shim zero-fills the capture bus, counts the failure, and marks those frames invalid on the capture-validity bus, as on Android; a duplex test injects a failed input pull and checks that the echo canceller observes the gap in the affected block.
  - macOS: a HAL output unit bound to an aggregate device that combines the input and output devices, with the aggregate's drift correction enabled and input enabled on element 1, so the render callback pulls capture with `AudioUnitRender` exactly as on iOS.
  - Web: capture and far end are inputs of one worklet in one `AudioContext`, so they share its clock.
  - Android: an input stream (input preset `VOICE_RECOGNITION` or `UNPROCESSED`) and an output stream. The output callback reads capture with `AAudioStream_read` and a zero timeout into a preallocated FIFO, as in Oboe's full-duplex pattern. When the FIFO fill level crosses its thresholds, the shim drops or repeats one frame. A short read is zero-filled. Every such discontinuity is counted and marked on the capture-validity bus. An input overrun has no known position. The raw AAudio shim probes `AAudioStream_getXRunCount` at open and logs whether it returns a count or a negative error (the NDK offers no support query, and some input devices always return 0); Oboe arms log the same `getXRunCount()` probe, since `isXRunCountSupported()` is constant on Oboe's AAudio backend and is not evidence of detection. The shim queries the count after each ordinary capture read, never inside a recovery drain, ignoring negative returns, and when it rises, drains the frames buffered in the input stream with non-blocking reads (at most its capacity; a disconnected result sets the teardown-request word below and ends the drain), discards the FIFO's backlog, and marks the first fresh frame after that resynchronization 0.0, with zero-filled frames meanwhile marked too. Tests drive the detector through an injectable xrun source, including an overrun with pre-overrun samples still queued and a count that rises during a drain (the drain stays within its cap, and the next ordinary query observes the rise), and `[EMU]` and `[DEVICE]` runs force a real overrun by stalling capture reads past the buffer capacity and record, per device, whether it fired. CI builds and links the raw duplex shim against the API-29 NDK. An `AAUDIO_ERROR_DISCONNECTED` result from the input read zero-fills and marks the capture and sets the output stream context's teardown-request word (§8.2), which tears down the pair; the callback never closes a handle, and a test covers this with no input error-callback notification. The input and output streams form one restart unit: on a disconnect of either one, the control thread closes the output stream's gate and waits for its owner before closing either handle, retires both streams (keeping every context either can still reach), and opens a fresh pair only after both close successfully. A test disconnects only the input stream while an admitted output callback is paused just before reading capture.
- **Alignment:** platform latency reports give the initial delay between the reference tap and the capture, and the echo canceller's delay estimator tracks the rest.
- **Certification:** duplex tests drive distinct signals on all four audio buses, check the validity pattern on a clean capture path (CoreAudio: 0.0 at frame 0 of the first successful call after each start and 1.0 on every later frame; Android: 1.0 except at the frames of the shim's own discontinuity log (the first frame after each start, every zero-filled frame, every logged drop or repeat, and every xrun resynchronization marker), compared frame by frame, plus an independent frame account per stream epoch, taken at the capture handoff: frames that the capture adapter supplies to kernel calls, synthetic frames included and counted before kernel success is known (callbacks that never reach the handoff, such as those rejected before the gate opens, are excluded), equal `R` plus logged zero-filled frames and repeats, minus logged drops, minus frames discarded at resynchronization (logged as their own term), minus the change in FIFO occupancy over the epoch, where `R` is the input stream's `AAudioStream_getFramesRead` delta; the harness takes that counter and the FIFO occupancy at the same quiescent epoch boundaries, before closing the input handle, and reports speaker frames and successfully processed kernel frames separately; logged resynchronizations equal the number of ordinary queries at which the xrun count rose, with the sum of the count's increases reported separately; scripted fixtures derive exact expected masks independently of the shim, for a short read after the FIFO is primed, a drop whose first surviving sample falls in the next chunk or callback, and xrun recovery with old samples still queued, and assert both the emitted mask and the log; browser: 0.0 for every quantum before the first in-range marker and at frame 0 of that quantum, then 1.0 throughout, both when the node renders before its first chain connects and when capture is connected from the first render), place an Android drop at a chunk and at a block boundary and check that the echo canceller sees the marker in the intended block, including a mono speaker bus with a mono send bus end to end, with short capture reads and render discontinuities. Live echo cancellation stays uncertified on each path until that path passes long-running duplex runs and route-change tests (§12).
- Until wave 5, voice workloads are benchmarked offline: kernel-only runs over pinned files (§10.3).

### 8.6 Stopping and quiescence

`init`, `param_set`, `table_set`, and `bank_set` require that no callback touches the slab and no producer is pushing:

- **Callback gate:** every native shim keeps one gate word in the shim's context, with an ownership bit `B`, a close-request bit `C`, and a capture-gap bit `GAP` (distinct from the group budget `G`). The states ignore `GAP`: `OPEN` has neither `C` nor `B`, `BUSY` has `B` without `C`, `CLOSING` has both, and `CLOSED` has `C` without `B`. Each context's gate is created `CLOSED`. Every callback whose ready-word acquire succeeds validates first, using only the metadata below (the ready-unset path is the one exit that bypasses the gate, and the gap marker set when the gate opens covers any capture it loses), and then goes through the gate whether or not its checks passed (§8.1); it acts on the validation result only after the gate decision, writing no samples when `B` is set. A validation error keeps its platform error result whatever the gate state (on AAudio, `STOP` with a teardown request), and only a fully validated callback that reads `CLOSED` returns silent success:
  - a callback tries to enter with a compare-and-swap loop: a failed swap re-reads the word and retries, and only a read of `C` or `B` rejects. If it reads `B` (`BUSY` or `CLOSING`), an owner is running: it swaps in `GAP` as well unless `C` is set, so the loss of its slice is recorded atomically with the rejection while the owner still holds the gate, and it writes no samples and returns its saved validation error if it has one, or else a held-gate error (a nonzero render status on CoreAudio, `AAUDIO_CALLBACK_RESULT_STOP` on AAudio). If it reads `CLOSED` (`C` set, `B` clear), it is rejected: when validation passed, it zeroes its output buffers and returns success with `OutputIsSilence` on CoreAudio (§8.1) or `AAUDIO_CALLBACK_RESULT_CONTINUE` on AAudio; otherwise it acts on the validation error as above. Otherwise it swaps the word to `BUSY` with acquire ordering and is admitted, taking the old `GAP` as a gap marker for its first frame (a callback with `frames == 0` has no first frame and sets `GAP` again if it took one or if it detected a timestamp jump; a test runs 128 frames, then a zero-frame callback with a jumped valid timestamp, then a contiguous nonempty one, whose frame 0 must read 0.0). An admitted callback whose own call lost capture (a failed check, an oversized slice, or a negative status on a chunk) sets `GAP` with a fetch-or while it still holds the gate, and every admitted callback exits with one release fetch-and that clears `B`, which leaves `OPEN`, or `CLOSED` if a close was requested meanwhile. Each admitted callback's slab writes therefore happen before the next admitted callback's reads, whichever thread runs it. Every rejected callback counts the rejection and returns without touching the slab; a fixture pauses an owner, sets `C`, and invokes a second callback with the same buffer, which must return an error without changing any sample;
  - the control thread closes the gate with one fetch-or of `C` with acquire and release ordering, whatever state it samples, so no race with a callback's exit or entry can defeat it (the wait below looks only at `B`): `OPEN` becomes `CLOSED` at once, `CLOSED` and `CLOSING` stay as they are, and `BUSY` becomes `CLOSING`, after which no callback can enter and the owner's exit leaves `CLOSED`. The control thread then waits with acquire loads, within a bounded timeout, until `B` is clear. From then on, no callback can touch the slab, even one that the platform dispatches later, and the acquire orders the last admitted callback's writes before `init`. A timeout leaves the stream non-quiescent, as below;
  - the shim's context, which holds the gate, stays allocated until the stream is closed successfully, so, under the platform assumption of §2.3, no dispatch can reach freed memory. A failed stop or close leaves the stream non-quiescent: the gate stays closed and the context is never freed;
  - opening the gate (a release store of `GAP`, which is `OPEN` with a pending gap marker) is the last step of every start, the first included, so the first admitted callback sees completed setup and marks its first frame 0.0. That covers capture lost before the gate opened, and a stop and restart without `init`; after an `init` it is harmless. A duplex fixture delivers a valid nonempty callback before the gate opens, and another runs, stops, calls `table_set` with no `init`, and restarts; in both, frame 0 of the next successful call reads 0.0;
  - rejected callbacks write no slab word and, of shim context state, only the gate word (to record `GAP`), relaxed counters, and, before an AAudio `STOP` return, the stream context's teardown-request word; their only host-buffer writes are the zeroing that the `CLOSED` branch and §8.1's failed-check rule allow. They read only the gate and immutable stream-lifetime validation metadata (the expected host buffer format, bus channel counts, and `H_max`). The shim writes that metadata and publishes it with a release store of a ready word before registering the callback; a callback acquires the ready word first and, if it is not set, touches no sample storage, counts the event, and returns an error result (a nonzero render status such as `kAudioUnitErr_CannotDoInCurrentContext` on CoreAudio, `AAUDIO_CALLBACK_RESULT_STOP` on AAudio); a test puts nonzero samples in the buffer and checks that they stay untouched and that the error is returned. The metadata never changes for the context's life. Every restart, with or without a format change, uses a new context, and the previous gate stays closed for good, so a callback of an earlier run can never be admitted into the new one. Slab quiescence comes from the gate alone; reclaiming a context is separate. A successful `AudioOutputUnitStop` is not documented to drain every invocation that already holds the old context pointer, so every CoreAudio restart disposes the unit (`AudioComponentInstanceDispose`) before it creates a new one, and the old context is freed only after a successful disposal returns; at most one old context exists at a time. AAudio restarts likewise close the stream and open a new one with a new context. After a gate-wait timeout or a failed stop, close, or dispose, the shim stops restarting that stream, reports it as failed, and never calls `init` on its slab or frees it, so leaked contexts never accumulate. Tests pause an old callback before admission, and another on the rejection path, during a replacement. A gate-only fixture keeps both contexts alive, resumes a stale invocation after the new gate opens, and checks that it neither touches the new slab nor advances its position. A platform teardown fixture resumes a paused callback before disposal completes and checks that the old context is not reclaimed early. Repeated rate changes retain at most one old context. Kernel selection with its `max_frames`, slab pointers, and scratch are touched only after a successful admission, and the shim confirms the effective format before starting; a test reopens an Android stream that selects a kernel with a different `max_frames`. Shim counters written outside the gate are relaxed atomic increments.
- **CoreAudio:** close the gate and wait, then call `AudioOutputUnitStop` from a non-audio thread and check its status; on teardown and restart, call `AudioComponentInstanceDispose` and check its status too. On both platforms, a gate-wait timeout ends teardown at once: no stop, dispose, or close is called on any handle, the gate stays closed, the contexts and slab stay alive, and restarts are disabled.
- **AAudio:** a control thread (never a callback) closes the gate and waits, calls `AAudioStream_requestStop`, then calls `AAudioStream_waitForStateChange` from the current state until the stream reaches `AAUDIO_STREAM_STATE_STOPPED`, `AAUDIO_STREAM_STATE_DISCONNECTED`, or `AAUDIO_STREAM_STATE_CLOSED`, within a total timeout, and closes the stream with `AAudioStream_close` when it is torn down. Every call's result is checked. An already disconnected stream, or an `AAUDIO_ERROR_DISCONNECTED` result from the stop request or the wait, is terminal for the stop phase: the thread proceeds to `AAudioStream_close`, and the shim keeps its context until the close succeeds. Oboe's synchronous `stop()` with its result checked is equivalent to the request-and-wait steps.
- **Producers:** the host stops and joins its producer thread first, or pauses it with an acknowledged release and acquire handshake, so no `ring_push_n` or `position` call overlaps `init`. After setup, it starts the producer thread or resumes it through the same handshake (§5.2).
- **Web:** there is no stop step, because every control operation runs on the worklet thread (§8.3).
- Tests cover a callback delayed just before entry while the gate closes, a callback paused after `process` but before its release while the next one arrives, closing while callbacks keep arriving, the interleaving where the owner exits and a new callback enters between the control thread's sample and its close, a close that times out, a callback before the first `OPEN`, a callback during reconfiguration, a producer thread that survives a restart, a failed stop, a disconnect notified before the stop request and one during the wait, and producer activity during teardown.

## 9. Node library

- **Core (wave 1):** gain, mix, pan, DC blocker, one-pole smoother, TDF-II biquad, state-variable filter (closed-form topology-preserving), and integer and interpolated delay lines.
- **Synthesis (wave 2):** PolyBLEP oscillators, polynomial sine, xorshift noise, ADSR, waveshapers, and a voice bank of `V` voices (a multiple of 4, packed into `f32x4` lanes) with a voice allocator.
- **Dynamics (wave 2):** compressor and limiter with lookahead, and peak and RMS meters.
- **Spectral (wave 4):** a mixed-radix FFT (radix-4 stages plus at most one radix-2 stage) for every power-of-two length from 64 to 4096, with constant twiddles; STFT framing; uniformly partitioned convolution; and log-mel features, meant to be shared with on-device speech models.
- **Voice processing (waves 4 and 5):**
  - voice activity detection: a bit-exact port of the WebRTC VAD (`common_audio/vad`) together with the `common_audio/signal_processing` routines it calls, including its 32 and 48 kHz resamplers;
  - noise suppression: a port of the WebRTC noise suppressor (`modules/audio_processing/ns`) together with the band split and merge filters APM applies around it at 32 and 48 kHz (`splitting_filter`, `three_band_filter_bank`);
  - gain control: a port of these WebRTC AGC2 components: the adaptive digital gain applier, the speech level and noise level estimators, the saturation protector, and the limiter. The speech probability is an input: parity tests feed both arms WebRTC's own RNN VAD probability. Porting the RNN VAD, and therefore end-to-end AGC2 parity, is a separate later item;
  - echo cancellation: a partitioned-block frequency-domain adaptive filter with residual echo suppression, an algorithm of its own rather than a port of AEC3.
- Each node with an offline counterpart in `lib/dsp*` is parity-tested against it in `f64`, with a stated tolerance.

## 10. Benchmarks

### 10.1 Workloads

- W1: stereo 8-section biquad cascade.
- W2: bank of 16 state-variable filters.
- W3: 64-voice polyphonic synth (PolyBLEP saw, state-variable filter, ADSR).
- W4: 1 s stereo convolution reverb, uniformly partitioned in 128-frame partitions, with `latency_frames = 128` on every path (JUCE's `Convolution` is configured with the same latency).
- W5: Freeverb-style algorithmic reverb (the algorithm of JUCE's `Reverb`).
- W6: lookahead compressor followed by a limiter.
- W7: voice activity detection.
- W8: noise suppression.
- W9: echo cancellation.
- W10a: music chain (synth, filter, reverb, limiter) at 128-frame calls.
- W10b: voice component chain on 10 ms frames: VAD, noise suppression, and the AGC2 components, with both arms fed the same pinned speech-probability stream. A complete voice chain, which needs the RNN VAD port, is later work, and live use takes the speech probability as a host input (holding its last value, 0 at start).

### 10.2 Cohorts and comparators

Results are compared only inside a cohort:

- **Matched-algorithm cohort:** the same algorithm, structure-of-arrays lane layout, floating-point profile, event workload, latency, and timed boundary. Its arms:
  - Alien kernels;
  - a C++ reference: hand-written scalar C++ of exactly the Alien algorithms, built with `clang -O3` for the target CPU, auto-vectorization on, no fast-math, and the profile's contraction policy (explicit `std::fma` in the `fused` profile, `-ffp-contract=off` in both);
  - a C++ intrinsics arm: the same algorithms hand-vectorized with `<arm_neon.h>` or `<wasm_simd128.h>`.
- **Product cohort:** libraries as shipped. For each workload the arms process the same input, impulse response, channel layout, and event workload, with the timed boundary at the library's processing call. Outputs are quality-matched to the reference within a stated error, and each arm's added latency is reported. A head-to-head result is published only when latencies are equal; otherwise the result is a labeled tradeoff. Product comparisons timed strictly at the library call use static settings and run only in native or engine harnesses that can isolate that call. Comparisons with automation time equivalent adapter boundaries on both arms, including event application and any validation, segmentation, and crossfades. Browser product ratios use equivalent offline graphs, I/O and adapter boundaries, and setup treatment on both arms, and are labeled as end-to-end offline rendering.
  - JUCE (`juce_dsp`, `juce_audio_basics`): `IIR::Filter`, `StateVariableTPTFilter`, `Convolution`, `Reverb`, `Compressor`, `Limiter`, and `ADSR`, plus a `Synthesiser` voice built from them and a PolyBLEP oscillator. Native ARM64 only, because JUCE has no supported `wasm32` target. Reports name the FFT engine JUCE used on each target (for example Accelerate on Apple platforms).
  - WebRTC: the VAD from `common_audio/vad` at a pinned upstream revision, built natively and for `wasm32` with Clang. NS, AGC2, and AEC3 from a pinned `webrtc-audio-processing` release, built natively with NEON. Its `wasm32` build uses a pinned WASI SDK with `-msimd128`; if it cannot build, the `wasm32` comparison for those components is reported as unavailable.
  - Oboe: the Android host for the C++ arms (§8.2).
- **Fast-math cohort:** the C++ arms rebuilt with `-ffast-math`, reported separately.
- "Fastest measured C++ arm" (G3) means the fastest arm of the cohort being compared. Kernel-only and end-to-end host-callback numbers are reported separately.

### 10.3 Method

- **Parity first:** every matched-algorithm arm must match the reference evaluator bit for bit in its profile. Product arms are compared on quality metrics at equal settings: VAD decision agreement, SI-SDR and segmental SNR for noise suppression, and ERLE for echo cancellation.
- **Offline mode:** 10^4 warm-up calls, then 10^6 timed back-to-back calls per arm, interleaved round by round across arms, on a pinned core where the platform allows it, repeated for at least 3 runs.
- **Device comparisons:** every device speed comparison, in any cohort and including a headline tail that names a winner without a ratio, needs matching effective stream modes and callback-size workloads. Controlled comparisons replay one common callback frame-count trace on both arms. Live comparisons compare tails within strata that match both the frame count and the work due in the callback (block completions, and event and crossfade work where relevant). Otherwise the measurements are published separately, with no head-to-head claim.
- **Real-time mode:** periodic calls at the buffer period on the platform's real-time scheduling class (§8.1, §8.4), with release, start, finish, and deadline on one clock. A published p99.99 needs at least 10^6 periods per run; 10 ms voice workloads publish p99.9 from 10^5 periods (about 17 minutes) instead, plus p99.99 from offline mode.
- **Voice workloads** (W7-W9, W10b):
  - The harness converts each pinned float input to PCM16 once (`round-half-even(clamp(x * 32768, -32768, 32767))`), and both arms consume the same bytes wherever an API takes PCM16. W7 feeds both VADs that full-rate PCM16 and times their own resampling, with no APM band split or merge.
  - The WebRTC arms call `WebRtcVad_Process` and `AudioProcessing::ProcessStream` (with `ProcessReverseStream` for the far end), using float deinterleaved buffers and a `StreamConfig` matching the input. The W10b comparator is a separate harness that calls the pinned AGC2 component classes directly, after the VAD and noise suppressor, and feeds both arms the same per-frame speech probability; it is reported as a component comparison. A full APM run, with WebRTC's own speech-probability producer inside its timed boundary, is published only as a standalone reference with no Alien speed ratio, until an Alien arm includes an equivalent probability producer and chain. Only the component under test is enabled, with the high-pass filter off; NS level, AGC2 settings, and the AEC3 configuration are pinned; and every test vector starts from a fresh instance. At 32 and 48 kHz, the noise-suppression paths of W8 and W10b include the band split and merge in both arms.
  - A common 10 ms framer feeds both arms, and the timed boundary is one 10 ms frame call against the 10 ms period.
  - For 128-frame hosting at each tested rate, reports give the mean over whole cycles of `lcm(128, block_frames)` frames (at 48 kHz, 15 quanta of 128 frames, 1,920 frames in total, or four 10 ms blocks), the p99.99 and maximum 128-frame callback against that rate's `128 / sample_rate` budget (2.667 ms at 48 kHz), and the added buffering latency. Raw 128-frame medians of block-based workloads are never reported.
- **Signals:** generated deterministically, or fetched from pinned public corpora whose licenses allow benchmarking. Corpora are never redistributed. Agreement and quality claims cover only the pinned corpus and the modes actually tested.
- **Hosts:** runs are published only from quiet windows, and each records host load before and after.

### 10.4 Quality and claim thresholds

A voice claim needs its threshold met on the pinned corpus and the pinned upstream revision:

- VAD port: 100% frame-decision agreement with WebRTC VAD in all four aggressiveness modes at 8, 16, 32, and 48 kHz.
- Noise-suppression port: the difference from WebRTC's output is at least 60 dB below the signal (segmental SNR of the difference).
- AGC2 component port: the same 60 dB criterion, with both arms fed WebRTC's speech probability.
- Echo cancellation: median ERLE within 3 dB of AEC3 in far-end-only segments, and double-talk SI-SDR no more than 1 dB below AEC3.
- Spectral kernels: FFT round-trip error and convolution error against the `f64` references in [`lib/dsp_spectral.aln`](../lib/dsp_spectral.aln), within per-size tolerances fixed in wave 4's tests.

These thresholds gate public claims, not merges. Changing one needs a reviewed edit to this document.

### 10.5 Platform tiers

Every result is tagged with the tier it came from:

- `[LINUX]`: x86-64 host, `qemu-aarch64`, Node, and Bun. Correctness, determinism, bounds, and shim checks. Timing only as an indicator, and Node and Bun runs labeled as engine tests.
- `[MAC]`: Apple Silicon macOS host. Native NEON timing, CoreAudio HAL with HAL overload notifications, and real-time manual rendering.
- `[SIM]`: iOS Simulator on Apple Silicon. Functional and link certification only; timing labeled as simulator.
- `[EMU]`: Android AArch64 emulators (API 29 and API 35) on an ARM64 host. Functional, AAudio, and Oboe paths; timing labeled as emulator.
- `[BROWSER]`: pinned Chromium, Firefox, and Safari versions running the real AudioWorklet path in both variants. Timing is the real-time factor of offline rendering only (§2.4), because `AudioWorkletGlobalScope` exposes no high-resolution clock; real-time glitch counts appear only where the browser exposes playout statistics.
- `[DEVICE]`: physical iPhones (iOS 17 or newer) and Android phones (API 29 or newer). The only source of device glitch claims and device CPU headlines.

### 10.6 Publication

- Results go to `bench/audio_rt/results.json` with tier, tools, versions, effective platform settings, and host load. `bench/audio_rt/README.md` explains the method.
- `bench/audio_rt/gen_charts.aln` renders Light and Dark SVG panels that follow the responsive asset rules in [`AGENTS.md`](../AGENTS.md).
- Native headlines come only from `[MAC]` or `[DEVICE]` results. Web headlines come from `[BROWSER]` real-time factors, with engine-harness tails labeled as engine tests. Headlines in `README.md` and [`docs/benchmarks.md`](benchmarks.md) live in generated `BENCH` blocks fed by `results.json` (§11).

## 11. Repository layout, wiring, ownership, and licenses

- **New directories only:**
  - `lib/audio_rt/`: modules `audio_rt.*`.
  - `ext/audio_rt/`: host shims and the interposer.
  - `examples/audio_rt/`: drivers and demos.
  - `tests/audio_rt/`: suites and the `run_audio_rt_tests.aln` runner.
  - `bench/audio_rt/`: harnesses, comparator fetchers, results, and charts.
  - `bench/verify/audio_rt/`: `AdspCertificates.lean` and `AdspHelpers.lean`.
- **Shared files touched,** each change announced to its owners before it lands:
  - `Makefile`:
    - `test-audio-rt`, a subsystem target like `make test-touch`, which also runs without `make` (`build/alien-run --lib-dir lib tests/audio_rt/run_audio_rt_tests.aln`);
    - `verify-audio-rt`, which lists both Lean files by path and is added to the prerequisites of `verify:` and to the verify list of `check:`.
  - [`tests/run_pkg_test.aln`](../tests/run_pkg_test.aln): an `audio_rt` package entry for the dependency-light suites, so `make test-lib` and `make test-lib-fast` cover the `lib/audio_rt/` modules.
  - [`tools/xa_run_tests_lib.aln`](../tools/xa_run_tests_lib.aln): a Wave 1 library job for that selector, so the default `make test` and `build/alien-runner test` run it too. SDK, browser, device, and long-running tiers stay in `make test-audio-rt`.
  - [`tools/scripts/check-test-hygiene.aln`](../tools/scripts/check-test-hygiene.aln): `tests/audio_rt` in the orphan audit, and `verify-audio-rt` in the required `verify:` list.
  - [`docs/cli-and-tooling.md`](cli-and-tooling.md) for the new targets, [`docs/verification-and-security.md`](verification-and-security.md) for the proof inventory, and [`docs/README.md`](README.md) for the index. Theorem counts are synced together in `README.md`, [`docs/internals.md`](internals.md), and [`AGENTS.md`](../AGENTS.md) whenever they change.
  - Later, [`tools/scripts/update-bench-docs.aln`](../tools/scripts/update-bench-docs.aln) for an `audio_rt` source of generated `BENCH` blocks, and the headlines in `README.md` and [`docs/benchmarks.md`](benchmarks.md).
- **Not touched:** `src/` (no compiler module is added), [`tools/xa_run_tests.aln`](../tools/xa_run_tests.aln), [`bench/verify/run_verify.aln`](../bench/verify/run_verify.aln) (the Lean files fit its existing allowlist), and every shared library. A bug found in shared code goes to its owner with a reproducer.
- **Size rules:** every new `lib/**/*.aln` file stays within 2,000 lines and every function within 150 lines, with no ratchet entries. Planned modules: `graph`, `nodes_core`, `nodes_synth`, `nodes_dyn`, `nodes_spectral`, `nodes_vad`, `nodes_ns`, `nodes_agc`, `nodes_aec`, `ir`, `lower`, `layout`, `check`, `bounds`, `work`, `cert`, `eval`, `f32_exact`, `emit_c11`, `emit_wasm`, `wasm_enc`, `emit_a64`, `a64_enc`, `a64_regalloc`, `audit`, `obj_elf`, `obj_macho`, and `manifest`.
- **Test runner:** independent suites run in parallel through `sh/run-parallel` in isolated temporary directories, with `--fast` and `--full` tiers, and every child's `[SKIP]` line is preserved in the summary. Every check that needs an optional tool (`clang`, `qemu-aarch64`, `node`, `bun`, `lean`, a browser, an SDK, a device) prints a named `[SKIP]`. `make verify-audio-rt` fails closed without `lean`, like the other `verify-*` targets.
- **Licenses:**
  - Ported files (the WebRTC VAD with its `signal_processing` routines, the noise suppressor with the band split and merge filters, and the AGC2 components) carry their upstream BSD-3-Clause notice, and the repository records each port's upstream path, revision, license, and notices, including WebRTC's patent grant.
  - Comparator sources (JUCE, Oboe, WebRTC releases) are fetched at pinned versions with SHA-256 checks, built locally, and never committed. Comparator-linked binaries are never distributed.

## 12. Waves, gates, and exit criteria

Three kinds of gate apply, each from the wave that introduces it:

- **Repository pre-push gates** (every push, from wave 0, as [`AGENTS.md`](../AGENTS.md) requires): `make check-test-hygiene`, `./bench/touch/render_iteration_gif.aln --check`, `./tools/scripts/update-bench-docs.aln --check`, Phase 0 (`./build/alien-test --only 0`), `./tools/scripts/sync-doc-links.aln --check`, and `git diff --stat origin/main...HEAD` to confirm the diff scope.
- **Merge gates:**
  - From wave 0: an open-source boundary scan of the diff (no private identifiers), and adversarial review by independent reviewers with every critical, high, and medium finding resolved.
  - From wave 1, in addition: `alien-fmt --check` on new `.aln` files, `make test-audio-rt`, `make test-lib-fast`, `make verify-audio-rt`, and `make check`.
- **Platform-support gates:** a platform path is certified only after its tests pass at its minimum version: link and launch, render, and (from wave 5) duplex. The paths are macOS 14, iOS 17 devices, the iOS 17 Simulator, Android API 29 and API 35 emulators, Android devices, and pinned Chromium, Firefox, and Safari in both variants. A path without passing tests is reported as uncertified, even after its wave merges.
- **Headline gates:** the tier and threshold rules of §10.4-§10.6.

**Waves:**

1. **Wave 0, design:** this document, reviewed to unanimous approval, plus its index entry.
2. **Wave 1, IR core and C11:**
   - The Lean gate first: `AdspCertificates.lean` with the shared model, and `AdspHelpers.lean` with the extracted voice allocator, both through `make verify-audio-rt` with their freshness checks.
   - Graph, IR, layout, structure, bounds, alignment, and work checks; the reference evaluator with exact `f32`; the C11 backend.
   - Core nodes, the event and ring template, and four certified kernels (gain and mix, W1, W2, a delay line).
   - Linux periodic harness, and RealtimeSanitizer or interposer runs.
   - The reproducer for the probe of §3.2 in `bench/audio_rt/probe/`.
   - Exit: bit-exact reference against C11 on x86-64 and on AArch64 under `qemu-aarch64`, a clean ASan and UBSan run of the x86-64 oracle, and every theorem and audit passing.
3. **Wave 2, `wasm32` and web:**
   - Direct `wasm32` writer with access and structure audits.
   - AudioWorklet glue in both variants; synthesis and dynamics nodes; matched-algorithm C++ arms natively and for `wasm32`.
   - Exit: bit-exact `wasm32` against the reference in the `unfused` profile; zero garbage collections in a post-warmup window of 10^6 quanta while the Node harness drives the glue (`--trace-gc`, bracketed by markers), for the shared variant and for the unshared variant without event traffic; and `[BROWSER]` functional tests of both variants, including disconnected inputs, channel mismatches, two-bus kernels, kernel rejection, an unsupported context rate, a stalled main thread, and recovery after rejected quanta.
4. **Wave 3, AArch64 NEON and native hosts:**
   - Direct NEON writer for ELF64 and Mach-O, encoder golden tests, and access and structure audits.
   - CoreAudio and AAudio shims, the Oboe host, and the JUCE build.
   - Exit: bit-exact NEON against the reference in the `fused` profile under `qemu-aarch64` and on macOS, and audits plus link and smoke tests passing for macOS arm64 (run), iOS arm64 (link), the iOS Simulator (run), and Android API 29 and API 35 emulators (run).
5. **Wave 4, spectral and voice I:**
   - FFT, partitioned convolution, STFT, and log-mel; the VAD and noise-suppression ports; WebRTC comparator builds.
   - Exit: spectral tolerances met, and offline voice benchmarks running. VAD and noise-suppression claims follow §10.4.
6. **Wave 5, voice II:**
   - The capture and full-duplex paths of §8.5, echo cancellation, the AGC2 component port, and the W10b chain.
   - Exit: duplex render and capture tests passing on `[MAC]`, `[SIM]`, `[EMU]`, and `[BROWSER]`, including long-running and route-change runs. Live echo cancellation stays uncertified on any path, iOS devices included, until that path passes. Echo and gain claims follow §10.4.
7. **Wave 6, performance and hardening:** the performance-gap loop (§2.1) on every workload, IR fuzzing, `[DEVICE]` certification runs, a user guide, and headlines.

## 13. Alternatives considered

- **Ordinary Alien kernels behind `export-c`:** rejected for the audio thread for the reasons in §3.2 (thread attach, per-call boxing, state, vectorization, and proof coverage). Ordinary Alien remains the control plane.
- **A no-GC float and SIMD tier in the main compiler:** Typed Alien-S extended with floats, lanes, and C-ABI exports that need no thread context. It is general and would also serve machine learning and media kernels, but it changes compiler core modules and the AIR that other workstreams own. Deferred. The ADSP IR keeps a clean seam so such a tier could become one more backend.
- **Generating only C, C++, or `wasm32` through another toolchain (as Faust does):** fastest to build, but it hands code generation to a platform compiler. It is kept as the C11 backend; the product paths are objects that Alien emits directly.
- **Reusing the AlienTouch IR and AOT:** integer-only tagged values, C runtime helpers, and fuel metering do not fit float SIMD kernels.
- **Interpreting the graph per node at run time:** branchy dispatch with work that is hard to bound. Rejected.

## 14. Risks

- **NEON backend defects:** golden encodings against Clang's assembler, differential runs under `qemu-aarch64` and on macOS, IR fuzzing, and the access and structure audits with their negative tests.
- **Audit gaps:** the audits do not check arithmetic. Differential tests over random graphs and adversarial inputs cover it.
- **Performance below C++:** fusion, lane packing, and block-constant hoisting first, then the performance-gap loop. Remaining gaps are published with their causes.
- **No physical devices or browsers in CI:** tiered claims; a missing tier is reported as uncertified.
- **Page faults:** slabs are prefaulted at allocation, constant tables by `<p>_prefault`, and the code pages of the warm-up path by the warm-up call; `mlock` is used where the platform allows it. Eviction under memory pressure remains possible and is stated in §2.3.
- **Variable callback sizes:** shims declare admission ceilings, check every call, and split large buffers into a bounded number of kernel calls (§8.1, §8.2).
- **JavaScript allocation in AudioWorklet:** views created once, no objects in `process`, bracketed garbage-collection traces, and the `postMessage` fallback excluded from claims.
- **Licenses:** pinned, locally built comparators that are never committed or distributed, and recorded provenance for ported code.
- **Scope:** echo cancellation lands last, and its claims follow the thresholds in §10.4.
