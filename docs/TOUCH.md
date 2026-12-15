<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-touch-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-touch-banner-light.svg">
    <img src="assets/alien-touch-banner-light.svg" alt="AlienTouch: Native Cross-Platform UI Framework" width="440">
  </picture>
</p>

# AlienTouch: Cross-Platform Native Mobile UI & Core Engine (`touch`)

> **Evaluating AlienTouch for iOS or Android?** Read the **[AlienTouch Mobile FAQ](TOUCH-FAQ.md)** for objective answers on native views, hot reload vs. zero-VM AOT release builds, 120 Hz feeds, incremental adoption, hardware SDKs, and debugging.

- **Status**: Stable v1.0 specification and production cross-platform implementation
- **Scope**: Opt-in Extension (`lib/touch/`, `ext/touch/`, `tests/touch/`, `examples/touch/`, `bench/touch/`, `docs/TOUCH.md`)
- **Core Alien Impact**: **Zero bytes added to core compiler (`src/xa_*.aln`), embedded stdlib, or default static Linux ELF64 binaries**

---

## 1. Executive Summary, Architecture & Honest Certification Boundaries

Native iOS (Swift/SwiftUI/Xcode) and Android (Kotlin/Jetpack Compose/Gradle) apps suffer from high cold and incremental build latency and split UI codebases.

Modern React Native (Fabric) solves edit-loop speed with Fast Refresh and moves layout/shadow-tree work to C++ (Yoga/Fabric), yet application logic, VDOM element creation, reconciliation coordination, and JSI boundary crossings remain in JavaScript (non-JIT Hermes bytecode on iOS, GC-managed JS heaps).

**AlienTouch (`touch`)** evaluates a **Frozen Thin Native Host + Dual-Mode Alien Engine** built from one checked pure-by-default S-expression app source:

1. **Frozen Thin Native Hosts (iOS UIKit + Android View/JNI)**:
   - Native platform widgets own OS text rendering/IME, VoiceOver/TalkBack accessibility, native scroll inertia (`UIScrollView` / `AlienScrollView`), ViewController/Fragment presentation stacks, and prebuilt third-party SDKs. Host code compiles once unless native dependencies change.
   - Application state updates (`update`), declarative UI tree construction (`view`), fixed-point Flexbox layout, keyed diffing, and virtualized list windowing produce **one contiguous binary patch buffer (`AMBP v1`) per frame**:
     - One step call plus one non-failing commit call on iOS.
     - 2 batched JNI calls per steady-state frame on Android (plus `nativeProvideMeasures` on text-cache miss and `nativeReadEffects`/`nativeAckEffects` only when effects were emitted).
2. **Three Execution Modes Over One Checked Pure-Alien Profile (`MIR-Mob`)**:
   - **Native Alien Reference (`build/alien`, x86-64 and AArch64 via `qemu-aarch64`)**: Runs the `fe.aln`-normalized checked Alien module against pure Alien `lib/touch/{ui,layout,reconcile,codec,app}.aln` for headless testing, differential fuzzing, `--verify-native`, and Lean 4 (`0 sorry`) verification.
   - **Dev Hot-Reload Bytecode VM (`bc_emit.aln` -> `ext/touch/core/am_vm.c`)**: Compiles `MIR-Mob` to verified **AMBC v1** fixed-frame register bytecode (zero W^X JIT) and hot-swaps code into a live host without rebuilding the host shell.
     - App logic runs in `am_vm.c`, calling the shared native C11 kernels (`am_layout.c`, `am_reconcile.c`, `am_codec.c`).
   - **Release Native AOT (`aot_c11.aln` -> freestanding C11)**: Lowers `MIR-Mob` to freestanding C11 (including only `am_aot_rt.h`, zero libc stdio/malloc inside frame loops, with mandatory function-entry + loop-backedge fuel/depth metering).
     - Uses the identical `AmVal` runtime and shared C11 layout/reconcile/codec kernels, compilable to `arm64-apple-ios17.0` Mach-O `.o` and `aarch64-linux-android29` PIC `.o`.
   - **Two Explicit Differential Checks**:
     1. *Kernel equivalence check*: Differential fuzzing checks `layout.aln == am_layout.c` and `reconcile.aln == am_reconcile.c` byte-for-byte across random and boundary trees.
     2. *3-way app parity check*: On a named corpus and bounded generated event/measurement traces (within normal non-OOM/non-fuel-trap envelopes), `native_alien`, `am_vm`, and `aot_c11` produce identical status codes, canonical next state, ordered effects, `AMBP v1` bytes, and post-apply shadow-host state.

### Extension Dependency & Gate Policy
Following `docs/ML.md` §1.1 and `AGENTS.md`:
- Core Alien invariants remain untouched (zero edits to `src/xa_*.aln`, `tools/`, or embedded stdlib). All `.aln` files under `lib/touch/`, `examples/touch/`, `tests/touch/`, and `bench/touch/` enforce `0 !dyn`, concise `;;` docblocks on top-level `def`/`def-`, zero em dashes, and pass `build/alien-fmt --check`.
- Extension-only host tools (`clang`, `gcc`, `javac`/`java` + JDK `jni.h`, `node`, `rustc`, `qemu-aarch64`, `lean`, ASan/UBSan) are preflight-checked by the standalone runner `tests/touch/run_touch_tests.aln`. Absent optional tools print `[SKIP] <check>: <tool> not found` and never count as passing a mandatory gate.
- Fuzzers and sanitizer suites run under explicit memory limits (`systemd-run --user --scope -p MemoryMax=...` or strict allocator caps).

### Host Verification vs Platform Certification Status
Verification gates are split across four distinct tiers:
1. **Linux Host Execution & Cross-Object Checks (Running in `tests/touch/run_touch_tests.aln`)**:
   - Native Alien x86-64 and AArch64 (`qemu-aarch64`) execution, kernel differential fuzzing, and 3-way app parity (`native_alien == am_vm == aot_c11`).
   - Direct native ARM64 AOT codegen and Mach-O/ELF64 object emission (`lib/touch/aot_arm64.aln`, `examples/touch/emit_arm64.aln`, `bench/touch/bench_aot_arm64.aln`).
   - Pure C11 core + iOS C reconciler (`am_ios_reconciler.c` driving `AMUIKitOps` vtable via `AMUIKitMockRuntime.c`) under `-Wall -Wextra -Werror -fsanitize=address,undefined`.
   - Cross-object compilation of `am_vm.c`, `am_runtime.c`, `am_ios_reconciler.c`, `AMUIKitHost.m` (`-DALIEN_TOUCH_IOS_SHIM -fobjc-arc`), and generated AOT C11 with `clang --target=arm64-apple-ios17.0` to `Mach-O 64-bit arm64` `.o` files (and direct ARM64 `.o` emission without Clang).
   - Cross-object compilation of `am_vm.c`, `am_runtime.c`, `am_jni_bridge.c` (`-DALIEN_TOUCH_ANDROID_SHIM` when no NDK sysroot is present), and generated AOT C11 with `clang --target=aarch64-linux-android29 -fPIC` to `ELF 64-bit ARM aarch64` `.o` files.
   - Live Linux JVM (`javac` + `java -Xcheck:jni`) execution of `AlienTouchHost.java` + `AlienViewReconciler.java` + `HeadlessAndroidBackend.java` (including `AndroidWave3Test.java`) calling real compiled Linux `libalien_touch_jni.so`.
     - `AndroidPlatformBackend.java` requires `android.jar` and reports `[SKIP]` when absent.
   - Mechanized Lean 4 (`4.36.0`, `0 sorry`, `0 sorryAx`) and `build/alien --verify-native` proofs on `verify_touch.aln` with named-theorem audits and negative mutation tests.
2. **SDK Link Certification (Verified on Apple Silicon macOS & Android SDK 35; see §10)**:
   - Real Apple `UIKit.framework` + SwiftUI builds in Xcode (`examples/alienpic/ios/`) and real Android NDK bionic + `android.jar` APK builds (`ext/touch/android/sdk/`, `examples/touch/touch_cli.aln build --target android-apk`) are live and verified.
3. **Simulator / Emulator Live Certification (Verified; see §10)**:
   - Real iPhone 17 Pro (`iOS 26.2` Apple Silicon Simulator, SF Symbols + `UIVisualEffectView`) and Android 15 (`SDK 35` Emulator, Material 3) runs are certified in §10.
   - Covers 60 FPS continuous capture, 10K scroll, pinch-to-zoom, and live hot-reload state preservation.
4. **Physical 120 Hz Device Performance Certification (Hardware-Dependent)**:
   - Head-to-head physical iPhone / Pixel 120 Hz hardware runs comparing against matched release SwiftUI, Jetpack Compose, and React Native Fabric/Hermes builds remain separate from Simulator/Emulator captures.
   - Dev hot-reload is strictly an internal development feature and no App Store distribution claim is made for it.

---

## 2. Touch Pure Profile: Checked Frontend & Numeric Contract (`fe.aln`)

One shared front end (`lib/touch/fe.aln`) parses source via Alien's builtin `parse-lisp` (preserving `AGENTS.md`'s One-Reader rule and `->>` expansion), validates the profile fail-closed, and emits typed **Mobile IR (`MIR-Mob`)**. All three engines execute the exact same `MIR-Mob` semantics:
- `native_alien` executes the `fe.aln`-normalized checked Alien module (never raw unchecked user source).
- `bc_emit.aln` lowers `MIR-Mob` -> `AMBC v1`.
- `aot_c11.aln` lowers `MIR-Mob` -> freestanding C11 with explicit sequenced temporaries for strict left-to-right evaluation:
  - **Mandatory fuel and depth checks at EVERY function entry** (`if (--ctx->fuel <= 0) return AM_ERR_FUEL; if (++ctx->depth > 256) return AM_ERR_STACK;`, decrementing `ctx->depth` on every exit path) and **mandatory fuel checks at every lowered tail-loop backedge**.
  - **Pre-checked proportional work-unit charging** inside every variable-cost primitive (`am_layout.c`, `am_reconcile.c`, `str_cat`, `vec_copy`), preventing hangs from both infinite tail loops AND exponential acyclic/recursive call graphs (`fib(90)`, `f_i(x) = f_{i-1}(f_{i-1}(x))`).
  - **Exact branch-work parity**: every `case` key, `match` constructor-tag and struct-predicate test charges the single work unit the VM's `CMP_EQ` charges, in the VM's test order, and returns at once when it traps.
    - Work exhaustion reports `AM_ERR_FUEL` at the same test in both engines (`tests/touch/test_r79_aot_branch_work.aln`) and aborts the staged turn cleanly without publishing state or effects.

### 2.1 Supported Profile Subset
- **Allowed**:
  - Top-level `def`, `def-`, `struct`, `data`, `let`, `let*`, `if`, `cond`, `case`, `match`, `and`, `or`, `not`, `progn`, `->>`, checked integer arithmetic/comparisons/bitwise ops.
  - Length-delimited UTF-8 string primitives (`str-byte-len`, `str-codepoints`, `str-eq`, `str-cat`, `str-slice-bytes`), immutable vectors/lists, `ui.aln` constructors, `app.aln` entrypoints (`init`, `update`, `view`, `render-row`, `migrate`), and direct self-tail-recursive loops (lowered to metered loops in `am_vm` and `aot_c11`).
- **Rejected fail-closed**:
  - Closures/lambdas in app code or `State`, arbitrary maps with unordered iteration, and non-serializable `State` types (verified recursively by `fe.aln` against the `AMST v1` type grammar).
  - Float literals/arithmetic, `!io`/`!fs`/`!net`/`!exec`/`!jit`/`!actors`/`!dyn` effects, user `defmacro` definitions (only core forms + `->>`), and non-tail call depth exceeding `256`.

### 2.2 Normative Mobile Numeric, String & `AmVal` Contract
- **Integer Domain (`I_MOB`)**: Signed 59-bit safe integers `[I_MOB_MIN, I_MOB_MAX] = [-2^58, 2^58 - 1]` (`[-288230376151711744, 288230376151711743]`). Fits inside Alien's 61-bit fixnum (zero BigInt promotion) and inside C `int64_t`.
- **Checked Arithmetic (Zero C11 UB, Zero Implementation-Defined Conversions, Identical Traps Across All 3 Engines)**:
  - `mob+`, `mob-`: checked against `[I_MOB_MIN, I_MOB_MAX]` via `int64_t` pre-checks before storing; traps `AM_ERR_OVERFLOW`.
  - `mob*`: **sign-aware pre-operation overflow check** in unsigned magnitude `ua = |a|, ub = |b|` (`limit = same_sign ? (2^58 - 1) : 2^58; if (ua != 0 && ub > limit / ua) trap(AM_ERR_OVERFLOW)`). Accepts `(-2^58) * 1 == -2^58` and `(-2^57) * 2 == -2^58`, and traps `(-2^58) * (-1)`.
  - `mob-div-trunc(a, b)`: traps `AM_ERR_DIV_ZERO` on `b == 0`; traps `AM_ERR_OVERFLOW` on `(a == I_MOB_MIN && b == -1)`; otherwise truncates toward zero.
  - `mob-mod-trunc(a, b)`: traps `AM_ERR_DIV_ZERO` on `b == 0`; returns `0` directly on `(a == I_MOB_MIN && b == -1)` without calling checked division; otherwise `a % b` (same sign as dividend).
  - `mob-shl(a, s)`: requires `0 <= s <= 58` (else `AM_ERR_SHIFT`); **pre-checks representability before shifting**: `-(INT64_C(1) << (58 - s)) <= a && a <= (INT64_C(1) << (58 - s)) - 1` (else `AM_ERR_OVERFLOW`).
    - Computes `a * (INT64_C(1) << s)` in signed `int64_t` (exact, zero UB, zero implementation-defined unsigned-to-signed cast).
  - `mob-shr-arith(a, s)`: requires `0 <= s <= 58` (else `AM_ERR_SHIFT`); exact floor division by `2^s` (`a >= 0 ? (int64_t)((uint64_t)a >> s) : -((int64_t)(((uint64_t)(-(a + 1)) >> s) + 1ULL))`, zero C11 implementation-defined signed shift).
  - `mob-shr-log(a, s)`: requires `0 <= s <= 58` (else `AM_ERR_SHIFT`); explicitly defined on **59-bit two's-complement width**: if `s == 0` returns `a`; else `(int64_t)(((uint64_t)a & ((1ULL << 59) - 1ULL)) >> s)` (strictly in `[0, 2^58 - 1]`).
  - Color RGBA props (`*_rgba`): unsigned 32-bit bit patterns (`0 .. 0xFFFFFFFF` inside `I_MOB`), serialized as raw `u32` LE bytes.
- **Fixed-Point `q4` Envelopes** (`1 pt = 16 units`):
  - **Coordinates & sizes**: `x_q4`, `y_q4` in `[-536870912, 536870911]` (`[-2^29, 2^29 - 1]`); `w_q4`, `h_q4` in `[0, 536870911]`.
    - Non-lazy container sums exceeding `2^29 - 1`, or ordinary `SCROLL_VIEW` content height exceeding the scale-aware native scroll surface (`content_h_q4 * display_scale_q4 > 4194304 * 256`, i.e., `> 4,194,304 px`), trap `AM_ERR_OVERFLOW` identically in both kernels (and are verified in Pass 1 at live `host_display_scale_q4`).
  - **Flex weights (`flex_grow`, `flex_shrink`)**: `[0, 4096]` (`2^12`), max children per container `<= 65536`.
    - For `flex_shrink`, `w_i = flex_shrink * basis <= 2^41`, `sum_w <= 2^57 << I_MOB`, and `(|rem_free| * w_i) / sum_w` uses the exact 64x64->128-bit portable `mob-muldiv-floor(a, b, d)` helper (32-bit limb decomposition in C11, exact integer division in Alien: zero `int64_t` overflow UB).
  - **`LazyList` bounds**: `total_items <= 16777216` (`2^24`), `item_h_q4` in `[16, 65536]` (`1..4096 pt`), `base_overscan + max_overscan <= 64`, `content_h_q4 = total_items * item_h_q4 <= 2^40 << I_MOB`.
    - Materialized window capped at `<= max_rows <= 256` rows per frame (visible rows prioritized; offset-independent `worst_vis_rows > max_rows` fails closed with `AM_ERR_VIEWPORT_ROWS`), with **window-relative child frames** (`y_q4 = (idx - first_idx) * item_h_q4 <= 2^24 << 2^29`).
- **Length-Delimited UTF-8 String Semantics (Supports Arbitrary Valid UTF-8 Including Embedded U+0000)**:
  - All engines and all wire formats (`AMBP`, `AMEV`, `AMBC`, `AMST`, `AMMQ`) store strings as explicit `(byte_len, utf8_bytes[])` pairs, never relying on NUL termination.
  - `str-byte-len` and `str-slice-bytes` operate on bytes (validating UTF-8 codepoint boundaries on slice); `str-codepoints` counts Unicode scalar values. Multibyte, emoji, and embedded-NUL (`"a\0b"`) fixtures are mandatory across all 3 engines.
- **Uniform 64-Bit `AmVal` Representation (Shared by `am_vm.c` and `aot_c11.aln`)**:
  - Low 3 bits = tag: `0=fixnum`, `1=imm (nil=1, false=9, true=17)`, `2=str_ptr`, `3=vec_ptr`, `4=struct_ptr`, `5=vnode_ptr`, `6=pair_ptr`.
  - All arena objects are **8-byte aligned** with an 8-byte header `(kind_tag:u8, arena_id:u8, flags:u16, payload_len:u32)`.
    - Heap pointers can ONLY be produced by runtime allocators (never forged from wire/bytecode) and are checked for `(ptr & 7) == 0`, `[ptr, ptr + 8 + payload_bytes] ⊆ [arena.base, arena.base + arena.used]`, and `hdr.kind_tag == expected` before dereference.
  - **ISO C11 Portable Fixnum Encode/Decode (Zero UB, Zero Implementation-Defined Casts)**:
    - Encode: `uint64_t u = (x >= 0) ? (uint64_t)x : ((1ULL << 61) - (uint64_t)(-(x + 1)) - 1ULL); return u << 3;`
    - Decode: `uint64_t u = (v >> 3) & ((1ULL << 61) - 1ULL); if (u < (1ULL << 60)) return (int64_t)u; uint64_t mag = (1ULL << 61) - u; return -(int64_t)(mag - 1ULL) - 1;`
- **Resource-Limit Parity Scope**:
  - Normal execution parity covers traces within resource budgets; engine-specific resource traps (`AM_ERR_FUEL`, `AM_ERR_STACK`, `AM_ERR_OOM`, `AM_ERR_FRAME_LIMIT`, `AM_ERR_STATE_TOO_LARGE`) are verified in dedicated limit suites.
  - Those suites include infinite tail-loop, `fib(90)`, acyclic call-amplification, and >100k-node state traversal tests in `am_vm` and release `aot_c11` outside 3-way `native_alien` parity.

---

## 3. Frozen Contracts & Binary Protocols

All six wire and ABI specifications plus positive and negative golden byte vectors are frozen in:
1. `ext/touch/core/am_protocol.h` (`AMBP`, `AMEV`, `AMEF`, `AMMQ`/`AMMR`, `AMST`, prop registry with per-kind defaults/ranges, LE byte helpers, UTF-8 validator, `OP_SCROLL_TO target_y_q4 >= 0` rule)
2. `ext/touch/core/am_bc_spec.h` (`AMBC v1` 48-byte header, tagged 12-byte constant pool, length-delimited `(offset, byte_len)` string table, 36-opcode fixed-frame register ISA with per-opcode register/window operand masks, `AmstVal` runtime ADT tag layout, verifier spec)
3. `ext/touch/core/am_aot_rt.h` (`AmVal`, `AmArena`, `AmAotVTable`, unified C ABI, `AmstVal` struct/tag layout)
4. `lib/touch/proto_ids.aln` (1-to-1 mirror of every enum ID, verified by automated schema-parity test)

All wire reads use explicit little-endian byte assembly (no struct casts), check `remaining >= needed` before advancing, require exact packet consumption (`pos == packet_len`), reject reserved non-zero flags/padding, reject decoded `i64` outside `I_MOB`, and validate UTF-8 strictly.

### 3.1 `AMBP v1`: AlienTouch Binary Patch Format (Core -> Host)

**Exact 20-Byte Header**:
- `0..3`: `magic` = `"AMBP"` (`0x50424D41`)
- `4..5`: `version:u16` = `1`
- `6..7`: `flags:u16` (bit 0 = `FULL_RESET`; bits 1..15 reserved, must be `0` in v1; multi-chunk `CONTINUES` deferred to v2 and rejected fail-closed)
- `8..11`: `view_epoch:u32` (candidate view epoch handed off atomically to host on every frame, reset, and reload)
- `12..15`: `frame_seq:u32` (monotonic per view epoch; rollover at `0xFFFFFF00` triggers `FULL_RESET`)
- `16..19`: `op_count:u32` (`<= 65536`; single-chunk frame cap `<= 4 MiB`)

**Always-Resettable Invariant & Automatic Incremental-to-Reset Promotion**:
- During every `am_app_step`, core computes exact `reset_ops`, `reset_bytes`, and `snapshot_bytes` (the exact flat storage footprint in `tree_snapshot`) of `next_tree`.
  - If `reset_ops > 65536`, `reset_bytes > 4 MiB - 20`, OR `snapshot_bytes > 6 MiB` (`TREE_SNAPSHOT_CAP`), `am_app_step` fails closed with `AM_ERR_FRAME_LIMIT` **before staging** (identically across all 3 engines), leaving committed state untouched.
- If `reset_ops`/`reset_bytes`/`snapshot_bytes` all fit, **but** the incremental diff exceeds `65536` ops or `4 MiB - 20` bytes (for example replacing 30k keyed children), `am_app_step` cleanly resets `out_patch_buf` (with zero frame-arena leak).
  - It **automatically promotes the turn to `FULL_RESET`** (`staged_view_epoch = next_view_epoch++`, `staged_frame_seq = 1`, node IDs restarting at `1`), which is guaranteed to fit.
  - `AM_ERR_FRAME_LIMIT` is therefore returned ONLY when `next_tree`'s own `reset_ops`, `reset_bytes`, or `snapshot_bytes` exceeds its cap.

**View Kinds (`0..11`, pure view tree only)**:
`0=BOX`, `1=VSTACK`, `2=HSTACK`, `3=ZSTACK`, `4=TEXT`, `5=BUTTON`, `6=TEXT_FIELD`, `7=IMAGE`, `8=SCROLL_VIEW`, `9=LAZY_LIST`, `10=TOGGLE`, `11=SPACER`.

**Unified Root Ownership & Disjoint Cross-Role Identity Rule**:
Main root (`OP_SET_ROOT`), presentation-stack screen roots (`OP_PRESENT_STACK`), and mounted child nodes have **strictly disjoint role lifetimes in v1**.

Cross-role identity reuse (swapping a main root with a presentation root, or promoting a mounted child to a root) is unsupported and deterministically recreates the target subtree with fresh monotonic `node_id`s. Main and presentation roots must have `parent == 0`, cannot alias each other or any child node, and obey `depth <= 256` and cycle checks.

**Normative `AMBP v1` Opcodes**:

- **`0x01` `OP_CREATE`**
  - **Wire Payload (LE)**: `node_id:u32, kind:u8`
  - **Semantics**: Create/acquire view (`kind` in `0..11`). Reject `node_id == 0` or live duplicate. Monotonic IDs start at `1` per view epoch; wrap near `0xFFFFFF00` triggers `FULL_RESET` (restarting IDs at `1` under bumped `view_epoch`).
- **`0x02` `OP_SET_ROOT`**
  - **Wire Payload (LE)**: `node_id:u32`
  - **Semantics**: Set/replace main root (`0` unmounts). Emitted in Step 2 BEFORE `OP_REMOVE_CHILD`/`OP_DESTROY`.
- **`0x03` `OP_PRESENT_STACK`**
  - **Wire Payload (LE)**: `depth:u8, entries[depth]: (screen_id:u32, root_node_id:u32, pres_kind:u8, title_len:u16, title_utf8[])`
  - **Semantics**: **Declarative presentation stack** (`1=NAV`, `2=SHEET`, `3=ALERT`). Emitted in Step 2 immediately after `OP_SET_ROOT` BEFORE `OP_DESTROY`, releasing dismissed screen roots before destruction; Pass 2 defers actual UIKit/Fragment transitions to end of apply once new screen children are attached.
- **`0x04` `OP_REMOVE_CHILD`**
  - **Wire Payload (LE)**: `parent_id:u32, child_id:u32`
  - **Semantics**: Detach `child_id` from `parent_id` without destroying.
- **`0x05` `OP_DESTROY`**
  - **Wire Payload (LE)**: `node_id:u32`
  - **Semantics**: **Strictly shallow (non-recursive)**. Requires `node_id` to exist, have `0` children, `parent == 0`, `node_id != active_main_root`, AND `node_id` NOT referenced by `active_present_stack`. Resets pooled view state before reuse.
- **`0x06` `OP_MOVE_CHILD`**
  - **Wire Payload (LE)**: `parent_id:u32, child_id:u32, target_index:u32`
  - **Semantics**: Detach `child_id` from `parent_id`, then insert at `target_index` in post-removal child list (`0 <= target_index <= child_count - 1`).
- **`0x07` `OP_INSERT_CHILD`**
  - **Wire Payload (LE)**: `parent_id:u32, child_id:u32, index:u32`
  - **Semantics**: Attach detached `child_id` (not main/presentation root) into `parent_id` at `0 <= index <= child_count`. Reject cycles and depth `> 256`.
- **`0x08` `OP_SET_PROP_I32`**
  - **Wire Payload (LE)**: `node_id:u32, prop_id:u16, val:i32`
  - **Scalar prop IDs**: `bg_rgba=1`, `fg_rgba=2`, `font_size_q4=3`, `font_weight=4`, `radius_q4=5`, `border_w_q4=6`, `border_rgba=7`, `opacity_q8=8`, `z_index=9`, `checked=10`, `enabled=11`, `clip=12`, `text_rev=13`, `max_lines=14`, `text_align=15`, `field_id=16`, `scroll_content_h_q4=17`. RGBA, `text_rev`, and `field_id` carry raw `u32` bits.
  - **`TEXT_FIELD` rules**: `PROP_FIELD_ID` (`!= 0`, uniqueness-checked across all live `TEXT_FIELD`s AND **immutable for the node's lifetime** in Pass 1) provides a reset-stable identity, and `PROP_TEXT_REV` MUST be emitted in the same frame whenever `PROP_TEXT` is emitted (paired atomically in Pass 1).
  - **`SCROLL_VIEW` rules**: `PROP_SCROLL_CONTENT_H_Q4` (`val >= 0`, default `0`) is emitted by core as `pad_top + pad_bot` when empty or `max(pad_top + pad_bot, max_child_bottom_q4 + pad_bot)` including trailing bottom padding, stored in `tree_snapshot` and counted in `reset_bytes`/`snapshot_bytes`.
    - Gives Pass 1 and Pass 2 the normative `content_h_q4` for live-scale checks (`content_h_q4 * host_display_scale_q4 <= 4194304 * 256`) and `[0, max(0, content_h_q4 - viewport_h_q4)]` clamping of `OP_SCROLL_TO` and `OP_SCROLL_RESTORE`.
- **`0x09` `OP_SET_PROP_STR`**
  - **Wire Payload (LE)**: `node_id:u32, prop_id:u16, len:u16, utf8[len]`
  - **Semantics**: Set validated length-delimited UTF-8 prop (`text=100`, `placeholder=101`, `asset_id=102`, `a11y_label=103`, `a11y_role=104`, `test_id=105`). `len <= 65535`; invalid UTF-8 fails closed.
- **`0x0A` `OP_UNSET_PROP`**
  - **Wire Payload (LE)**: `node_id:u32, prop_id:u16`
  - **Semantics**: Reset `prop_id` on `node_id` to its normative default in `am_protocol.h`. **Forbidden for `PROP_TEXT` / `PROP_TEXT_REV` on `TEXT_FIELD`** (rejected fail-closed in Pass 1; clearing a `TEXT_FIELD` always emits an atomic `(PROP_TEXT="", PROP_TEXT_REV=odd_rev)` pair).
- **`0x0B` `OP_BIND_EVENT`**
  - **Wire Payload (LE)**: `node_id:u32, ev_kind:u8, handler_id:u32`
  - **Semantics**: Bind `(node_id, ev_kind) -> handler_id` (`0` unbinds).
- **`0x0C` `OP_SET_FRAME`**
  - **Wire Payload (LE)**: `node_id:u32, x_q4:i32, y_q4:i32, w_q4:i32, h_q4:i32`
  - **Semantics**: Set `q4` frame (`w_q4 >= 0`, `h_q4 >= 0`, coords in `[-2^29, 2^29 - 1]`). For `LAZY_LIST` children, `y_q4` is **window-relative** (`(idx - first_idx) * item_h_q4`).
- **`0x0D` `OP_LIST_WINDOW`**
  - **Wire Payload (LE)**: `node_id:u32, list_id:u32, total_items:u32, first_idx:u32, end_idx:u32, item_h_q4:i32, content_h_q4:i64, window_origin_y_q4:i64, restore_scroll_y_q4:i64, scroll_gen:u32, jump_seq:u32`
  - **Identity & range**: Update `LAZY_LIST` identity (`list_id != 0`, uniqueness-checked across all live `LAZY_LIST`s AND immutable for the node's lifetime in Pass 1), extent, half-open materialized range `[first_idx, end_idx)` (`end_idx - first_idx <= 256`), and window origin `first_idx * item_h_q4`.
  - **Restore offset, `scroll_gen`, and `jump_seq`**: `restore_scroll_y_q4 >= 0` carries the **window-matching logical scroll offset** (`staged clamped_scroll` on recomputed `FULL_RESET` frames, and the committed snapshot's stored offset on direct snapshot recovery; applied on `FULL_RESET` without replaying stale jumps).
    - Authoritative `scroll_gen:u32` is overwritten directly by host as `host_scroll_gen` unconditionally in Pass 2 before jump positioning, row projection, and callback registration.
    - Authoritative `jump_seq:u32` (`staged_jump_seq`) lets Pass 2 distinguish a newly committed jump on a promoted `FULL_RESET` (`op.jump_seq > host_last_jump_seq`) from an ordinary snapshot restore (`op.jump_seq == host_last_jump_seq`).
  - **Normative emission trigger (all 3 engines)**: core MUST emit `OP_LIST_WINDOW` on `FULL_RESET`, on node creation, whenever ANY `OP_LIST_WINDOW` field changes, OR whenever the `LAZY_LIST`'s `OP_SET_FRAME.h_q4` changes (even on a sub-row shrink/grow where `first_idx`/`end_idx` stay unchanged).
    - `list_id`, `scroll_gen`, and `jump_seq` are stored in `tree_snapshot` and counted in `reset_bytes`/`snapshot_bytes`.
- **`0x0E` `OP_SCROLL_TO`**
  - **Wire Payload (LE)**: `node_id:u32, target_y_q4:i64, jump_seq:u32`
  - **Semantics**: Explicit one-shot programmatic scroll jump (`target_y_q4 >= 0` validated in Pass 1; host clamps to `[0, max_scroll]` in Pass 2 and ignores duplicate `jump_seq`).
- **`0x0F` `OP_SCROLL_RESTORE`**
  - **Wire Payload (LE)**: `node_id:u32, restore_scroll_y_q4:i64, jump_seq:u32`
  - **Semantics**: Reset-only scroll restoration for ordinary `SCROLL_VIEW` (`restore_scroll_y_q4 >= 0`, core's committed clamped logical offset including any committed `OP_SCROLL_TO` jump).
  - `jump_seq:u32` is core's committed jump watermark so `FULL_RESET` renumbering and hot reload seed `host_last_jump_seq[node_id]` atomically on commit; emitted ONLY when `flags & FULL_RESET` is set, rejected in Pass 1 on non-`FULL_RESET` frames, stored in `tree_snapshot`, and accounted in `reset_ops`/`reset_bytes`/`snapshot_bytes`.

**Canonical Patch Emission Order (Guarantees Byte-for-Byte Parity & Valid Root/Screen Swaps)**:
1. `OP_CREATE` (pre-order of new nodes)
2. `OP_SET_ROOT` (if changed), then `OP_PRESENT_STACK` (if changed or `FULL_RESET`)
3. `OP_REMOVE_CHILD` (post-order), then `OP_DESTROY` (post-order leaf-first)
4. Per parent (pre-order): **4a** `OP_MOVE_CHILD` via LIS + right-to-left neighbor-anchor simulation (§4.2), then **4b** `OP_INSERT_CHILD` ascending `0..final_len-1`
5. Per node (ascending `node_id`): **5a** `OP_SET_PROP_I32`/`OP_SET_PROP_STR`/`OP_UNSET_PROP` merged in strictly ascending `prop_id`, then **5b** `OP_BIND_EVENT` in strictly ascending `ev_kind`
6. `OP_SET_FRAME` (ascending `node_id`, changed frames only)
7. `OP_LIST_WINDOW`, `OP_SCROLL_TO`, and `OP_SCROLL_RESTORE` (ascending `node_id`; in Pass 2, hosts process `OP_LIST_WINDOW`/`OP_SCROLL_TO`/`OP_SCROLL_RESTORE` to rebase scroll surfaces BEFORE projecting `LAZY_LIST` row frames!)

### 3.2 `AMEV v1` (44-Byte Record), `AMEF v1`, `AMMQ`/`AMMR`, and `AMST v1`

- **`AMEV v1` Header (20 bytes)**:
  - `0..3 magic="AMEV"`, `4..5 version=1`, `8..11 view_epoch:u32` (host's currently applied view epoch), `12..15 last_applied_frame_seq:u32` (host's currently applied frame seq), `16..19 event_count:u32` (`<= 1024`; packet cap `<= 1 MiB`).
  - `6..7 flags`: bit 0 = `AM_EV_FLAG_REQUEST_RESET` (host-requested `FULL_RESET` such as `TEXT_FIELD` revision rollover); bit 1 = `AM_EV_FLAG_QUARANTINE_ASYNC` (non-executing transactional retirement of a deterministically trapping `EV_TIMER`/`EV_EFFECT_RESULT`); bits 2..15 reserved = `0`.
- **`AMEV v1` Record (EXACT 44-Byte Fixed Header + `str_len` UTF-8 bytes, ZERO bit-packing)**:
  - `0`: `kind:u8`, `1`: `reserved:u8` (`0`), `2..3`: `str_len:u16`
  - `4..7`: `target_node_id:u32`, `8..11`: `handler_id:u32`, `12..15`: `timestamp_ms:u32`
  - `16..23`: `arg0:i64` (checked in `I_MOB`)
  - `24..27`: `arg1:i32`, `28..31`: `arg2:i32`, `32..35`: `arg3:i32`, `36..39`: `arg4:i32`
  - `40..43`: `aux_seq:u32`:
    - For `EV_SCROLL`: strictly monotonic per-list `sample_seq` within `origin_scroll_gen`, reset to `0` on `scroll_gen` advance or `FULL_RESET`.
    - For `EV_VIEWPORT`: strictly positive monotonic `measure_env_gen >= 1` identifying the host's display/font-scale measurement environment (`0` for all other kinds).
  - `44..(44+str_len-1)`: `utf8[str_len]`
  - Per-kind slot definitions (unsigned `u32` slots `host_text_rev`, `effect_id`, `timer_id`, `origin_view_epoch`, `origin_code_epoch` decoded as raw unsigned 32-bit bits via `& 0xFFFFFFFF` in all 3 decoders; every UI node event captures `origin_view_epoch` at callback capture time in `arg3`, never overwritten by the batch header epoch):
    - `EV_VIEWPORT(1)`: `arg0=display_scale_q4 in [16, 128]` (1/16 px-per-pt, default `16` = 1x, `48` = 3x), `arg1=w_q4 >= 0, arg2=h_q4 >= 0, arg3=safe_top_q4 >= 0, arg4=safe_bot_q4 >= 0, aux_seq=measure_env_gen in [1, 0xFFFFFF00)`.
      - Validated at decode: non-decreasing `>= staged_measure_env_gen`, and strictly `>` whenever `display_scale_q4` changed (else `AM_ERR_MEASURE_ENV`); triggers frame 0 after load.
    - `EV_TAP(2)`, `EV_LONG_PRESS(3)`: `target_node_id, handler_id, arg3=origin_view_epoch (raw u32)`
    - `EV_TEXT_CHANGE(4)`: `arg1=host_text_rev (raw u32), arg3=origin_view_epoch (raw u32)`, `utf8=new_text`
    - `EV_TOGGLE(5)`: `arg1=0|1, arg3=origin_view_epoch (raw u32)`
    - `EV_SCROLL(6)`: `arg0=scroll_y_q4:i64, arg1=viewport_h_q4 >= 0 (validated at decode), arg2=velocity_q4:i32, arg3=origin_view_epoch (raw u32), arg4=origin_scroll_gen (raw u32)`.
      - `arg2` (`velocity_q4`) is an optional hint: Web and iOS hosts send `0`, while Android sends coarse quantized buckets (`0`, `+/-256`, `+/-512`).
      - `arg4` is atomically captured on the owner UI thread with `scroll_y_q4` and session-monotonic `capture_seq`; any delayed or unattributed callback lacking an atomically bound provenance tuple is dropped cleanly without resampling.
    - `EV_NAV_POP(7)`: `arg1=host_resulting_depth, arg3=origin_view_epoch (raw u32)`
    - `EV_TIMER(8)`: `arg1=timer_id (raw u32), arg3=origin_code_epoch (raw u32)`
    - `EV_EFFECT_RESULT(9)`: `arg1=effect_id (raw u32), arg2=status_code, arg3=origin_code_epoch (raw u32), utf8=payload`
- **`AMEF v1` (Post-Commit Effect Output Buffer)**:
  - 16-byte header: `magic="AMEF"`, `version:u16=1`, `flags:u16=0`, `code_epoch:u32`, `effect_count:u32` (`<= 256`; cap `<= 256 KiB`). Record: `effect_id:u32, kind:u8, reserved:u8, payload_len:u16, payload[]`.
  - Host enforces compiled-in immutable `host_policy_mask` + resource allowlist on every emitted record in BOTH VM and AOT modes. `IMAGE.asset_id` resolves strictly to bundled local assets unless `CAP_NET` is explicitly allowed. The core profile defaults to zero external network or disk effects.
- **`AMMQ v1` / `AMMR v1` (Synchronous Measurement Exchange)**:
  - `AMMQ`: 24-byte naturally aligned header (`magic="AMMQ"`, `version:u16=1`, `round:u16`, `pending_token:u64`, `measure_env_gen:u32`, `req_count:u32 <= 512`), records `(req_id:u32, font_id:u16, font_weight:u16, font_size_q4:i32, max_w_q4:i32, max_lines:u16, text_len:u16, utf8[])`.
  - `AMMR`: 24-byte naturally aligned header (`magic="AMMR"`, `version:u16=1`, `round:u16`, `pending_token:u64`, `measure_env_gen:u32`, `res_count:u32 <= 512`), records `(req_id:u32, w_q4:i32, h_q4:i32)`.
- **`AMST v1` (Complete Canonical Closure-Free State Serialization)**:
  - 16-byte header (`magic="AMST"`, `version=1`, `reserved=0`, `schema_hash:u64`), followed by canonical schema descriptor + tagged value tree covering ALL permitted `State` shapes:
    - `TAG_NIL(0)`, `TAG_BOOL(1)`, `TAG_I59(2)`, `TAG_UTF8(3)`, `TAG_LIST(4)`, `TAG_VEC(5)`, `TAG_STRUCT(6, type_name + field_name/val pairs)`, `TAG_ADT(7, type_name + ctor_name + field_vals)`.
  - Hard encode/decode caps: `depth <= 64`, `expanded_nodes <= 100000`, `bytes <= 4 MiB`.
    - `AMST` serialization runs a **bounded traversal** that stops immediately on the first exceeded cap and returns `AM_ERR_STATE_TOO_LARGE` transactionally (leaving committed code and state untouched).
    - Hot-reload state preservation applies strictly to states within this expanded-tree envelope, so heavily shared DAGs fail closed cleanly rather than hanging or corrupting state, and the dev client may explicitly request a fresh-state reload.
  - Migration signature: `(def migrate ((old-state AmstVal) (old-schema-hex str)) -> State ...)` receives a lossless 16-char lowercase ASCII hex schema identifier and typed `AmstVal` ADT (runtime tag layout defined in `am_bc_spec.h` / `am_aot_rt.h`).

### 3.3 `AMBC v1`: Exact 48-Byte Naturally Aligned Header & Verified Register VM (`am_bc_spec.h`)

**Exact 48-Byte Header (Every Field Naturally Aligned)**:
- `0..3`: `magic` = `"AMBC"` (`0x43424D41`)
- `4..5`: `version:u16` = `1`, `6..7`: `flags:u16` (`0`)
- `8..11`: `total_bytes:u32` (`<= 4 MiB`, equals buffer len, includes trailing 32-byte SHA-256)
- `12..15`: `cap_mask:u32` (must satisfy `(cap_mask & ~host_policy_mask) == 0`)
- `16..23`: `schema_hash:u64` (8-byte aligned; discriminator only, full descriptor compared on decode)
- `24..27`: `const_count:u32` (`<= 65536`)
- `28..31`: `str_count:u32` (`<= 65536`, length-delimited string-table entry count)
- `32..33`: `fn_count:u16` (`1..4096`)
- `34..35`: `entry_init:u16` (`< fn_count`, arity `0`)
- `36..37`: `entry_update:u16` (`< fn_count`, arity `2`)
- `38..39`: `entry_view:u16` (`< fn_count`, arity `1`)
- `40..41`: `entry_migrate:u16` (`< fn_count` arity `2`, or `0xFFFF` = absent)
- `42..43`: `entry_render_row:u16` (`< fn_count` arity `3`: `(state, list_id, row_idx) -> VNode`, or `0xFFFF` = absent when no `LAZY_LIST` is used)
- `44..47`: `code_words:u32` (`<= 524288`, fixed 4-byte instructions)

Contiguous sections from offset `48` (checked non-overflowing offsets):
1. **Tagged Constant Pool** (`const_count * 12` bytes): `(kind:u8, pad[3]=0, payload:i64)` where `kind=1` is `I_MOB` fixnum, `kind=2` is string-table index `0 .. str_count-1`, `kind=3` is imm (`nil/false/true`). Never raw pointers.
2. **Length-Delimited String Section**:
   - `str_pool_bytes:u32` (`<= 2 MiB`) + `str_entries[str_count]` of `(offset:u32, byte_len:u32)` (non-overlapping, strictly within `[0, str_pool_bytes]`) + raw UTF-8 bytes (supports arbitrary valid UTF-8 including embedded U+0000; zero-padded to 4-byte boundary at section end).
   - At module load time, verified constant strings are materialized as **headered 8-byte-aligned objects in a dedicated `code_str_arena`** (never exposed as raw unheadered pool pointers, satisfying uniform `AmVal` arena provenance checks).
3. **Function Table** (`fn_count * 12` bytes): `(pc_start:u32, pc_end:u32, arity:u16, local_count:u16)`.
4. **Code Section** (`code_words * 4` bytes).
5. **Canonical State Schema Descriptor** (`desc_len:u32` + bytes).
6. **Trailing 32-Byte SHA-256** over half-open `[0, total_bytes - 32)`.

**Mandatory Load-Time Verifier (`am_bc_verify`) & Frame/Schema Safety**:
- **Verifier checks**:
  1. Header bounds, zero flags, SHA-256, `cap_mask ⊆ host_policy_mask`.
  2. Canonical `State` schema descriptor is well-formed and within `AMST` type/depth bounds.
  3. All constant tags & ranges (`I_MOB` or `< str_count`).
  4. Non-overlapping `str_entries` bounds and valid UTF-8 for every `(offset, byte_len)` entry.
  5. Every function has `pc_start < pc_end`, `arity <= local_count <= 64`, `arity <= 16`, partitioning `[0, code_words)` with zero gaps/overlaps.
  6. Entry indices `< fn_count` with exact arities (`init=0`, `update=2`, `view=1`, `migrate=2` if `!= 0xFFFF`, `render_row=3` if `!= 0xFFFF`).
  7. Every instruction decoded strictly inside its owning function span with opcode in `0..35`: every single register operand `< fn.local_count`, every const-pool index `< const_count`, every string index `< str_count`, every `CALL`/`TAIL_CALL` callee index `< fn_count` and `argc == callee.arity`.
     - Every register-window `(base_reg, count)` (`CALL`, `TAIL_CALL`, `MAKE_VEC`, `MAKE_STRUCT`, `MAKE_VNODE`) satisfies `base_reg + count <= fn.local_count`, every branch target is in `[fn.pc_start, fn.pc_end)`, and every function ends in a terminator (`RET`/`TRAP`/`JMP`).
- **Mandatory Frame Initialization (Zero Uninitialized Reads)**:
  - On **every** frame activation (entrypoint `init`/`update`/`view`/`render_row`/`migrate`, ordinary `CALL`, AND `TAIL_CALL`, with `TAIL_CALL` staging args via a 16-word scratch buffer), the VM initializes `r[arity .. local_count - 1] = AM_NIL` before executing instruction 0 of the callee.
- **Runtime Safety & Schema Conformance**:
  - Runtime checks enforce operand tags, object provenance, bounds, call depth `<= 256`, and fuel/work budgets (`500,000` VM instructions / AOT function+loop ticks + `1,000,000` layout/diff work units per frame, pre-checked before executing work, trapping `AM_ERR_FUEL`).
  - A bounded `am_state_conforms(val, schema_desc)` check runs on every VM `init`/`update`/`migrate` return before staging: a tag/type/field mismatch returns `AM_ERR_SCHEMA_MISMATCH`.
  - Exceeding the bounded traversal cap (`depth > 64` or `nodes > 100000`) returns `AM_ERR_STATE_TOO_LARGE` (classified under resource-limit traps in §2.2, distinct from schema violation).

---

## 4. Layout, Reconciler, Commit State Machine & Memory Ownership

### 4.1 Integer Flexbox Subset (`layout.aln` & `am_layout.c`)
- **No-wrap v1 subset**: `VSTACK`, `HSTACK`, `ZSTACK`, `BOX`, `SPACER`, plus leaf widgets.
- **Exact Frozen Integer Algorithm**:
  1. Compute `base_i` in `int64_t` (`<= 2^29 - 1`; plain container sum overflow traps `AM_ERR_OVERFLOW`).
  2. Initial freeze: freeze items with `flex_grow == 0` (`free > 0`), `flex_shrink == 0` (`free < 0`), or `min_i == max_i` at `clamp(base_i, min_i, max_i)`. Initialize `E = empty` and maintain a compact list of unfrozen indices so passes scan ONLY unfrozen items.
  3. Freeze loop (`<= child_count` iterations, pre-charging `unfrozen_count` work units before each scan):
     - Recompute `rem_free = inner - sum(frozen) - sum(unfrozen_base) - total_gaps` and `sum_w` (`flex_grow` if `rem_free > 0`, `flex_shrink * basis` if `rem_free < 0`). If `sum_w == 0`, freeze remaining at clamped base (`E = empty`) and stop.
     - Compute exact floored delta via 64x64->128-bit `mob-muldiv-floor(|rem_free|, w_i, sum_w)`, apply sign -> `target_i`, clamp -> `clamped_i`, sum `total_violation = sum(clamped_i - target_i)`.
     - `total_violation == 0`: set `E` = current unfrozen items strictly inside their slack bound, freeze all, and break.
     - `total_violation > 0`: freeze ONLY items with `clamped_i > target_i` (`min` violations); if no unfrozen items remain, leave `E = empty` and break.
     - `total_violation < 0`: freeze ONLY items with `clamped_i < target_i` (`max` violations); if no unfrozen items remain, leave `E = empty` and break.
  4. Remainder distribution: if `E` is non-empty, compute `rem = inner - sum(sizes) - total_gaps`; distribute `+1` (if `rem > 0`) or `-1` (if `rem < 0`) in DOM order over items in `E` that have remaining slack before `max_i`/`min_i`.
     - Stop when `rem == 0` or no item has slack; when `E = empty`, remainder stays as overflow/underflow deterministically. `space-between`/`space-around`/`space-evenly` distribute gap remainders `+1 q4` to the first `r` gaps.
- **Synchronous Bounded Multi-Round Text Measurement (Measurement-Environment Bound, Turn FSM Bound, Zero Flicker)**:
  - **Measurement-environment generation binding (`measure_env_gen`)**:
    - The host maintains a strictly monotonic `uint32_t host_measure_env_gen` (starting at `1`), incremented whenever display scale, system font scale / Dynamic Type, or font configuration affecting text measurement changes (immediately recording `pending_viewport` with the new `host_measure_env_gen`).
    - Every layout turn (`am_app_step` or `am_app_hot_reload`) binds its entire execution (cache hits AND both pass-1 and pass-2 `AMMQ`/`AMMR` measurement batches) to one `turn_measure_env_gen` (`staged_measure_env_gen` from any `EV_VIEWPORT` in the batch, else `committed_measure_env_gen`).
    - Before reading any cache entry, core verifies `cache_measure_env_gen == turn_measure_env_gen`; on any mismatch (including after an aborted turn that ran under a different generation), core invalidates the entire text-measurement cache and sets `cache_measure_env_gen = turn_measure_env_gen`.
    - Cache compares **exact UTF-8 bytes** + `(font_id, font_weight, font_size_q4, max_w_q4, max_lines)` on hash hit.
  - Up to 2 semantic layout measurement passes (pass 1: intrinsic widths; pass 2: wrapped height-for-width after flex widths resolve). If a pass has `> 512` uncached strings, it chunks `AMMQ` into `<= 512`-entry batches within the same semantic pass (hard cap `<= 4096` total misses per frame, else `AM_ERR_MEASURE_LIMIT`).
  - **Turn suspension & host/core `measure_env_gen` validation**:
    - Suspension transitions turn state `IDLE -> MEASURE_PENDING(token, round, turn_measure_env_gen)` (issuing `pending_token` BEFORE the first suspension, without replaying `update()`). Every `AMMQ` header carries `turn_measure_env_gen`.
    - Before measuring any `AMMQ` batch, the host checks `ammq.measure_env_gen == host_measure_env_gen`; if mismatched, it immediately aborts (`am_app_abort(token, AM_ABORT_VALIDATION)`) without measuring and retries with `pending_viewport`.
    - While measuring, the host snapshots `gen = host_measure_env_gen`, re-verifies `host_measure_env_gen == gen` after measuring (aborting with `AM_ABORT_VALIDATION` if changed mid-measure), and stamps `ammr.measure_env_gen = gen`.
    - `am_app_provide_measures(app, token, ammr, len)` validates `(token, round, measure_env_gen == turn_measure_env_gen)` (failing closed with `AM_ERR_MEASURE_ENV` on mismatch) and the **exact outstanding `req_id` set** before populating the cache and resuming!
    - `am_app_abort(app, token, ...)` is valid from `MEASURE_PENDING` as well as `PATCH_PENDING`. Every resulting `AmPatchEnvelope` carries `turn_measure_env_gen` so Pass 1 also rejects stale cache-hit or post-measure patches whenever `host_measure_env_gen` advances before apply.

### 4.2 Keyed Reconciler & Window-Relative `LazyList` (`reconcile.aln` & `am_reconcile.c`)
- **Keyed Child Matching**:
  - Exact `(kind, key:i64)` equality (for `TEXT_FIELD`, exact `(kind, key:i64, field_id:u32)`; for `LAZY_LIST`, exact `(kind, key:i64, list_id:u32)` so changing `field_id` or `list_id` always destroys the old node and creates a fresh `node_id`).
  - Duplicate keys under one parent or duplicate live `field_id`/`list_id` fail closed with `AM_ERR_DUP_KEY`, and a `field_id` or `list_id` above `2^32-1` fails with `AM_ERR_INVALID` instead of wrapping in its u32 wire field.
  - Presentation stack entries are checked in stack order: a screen id outside `0..2^32-1`, a kind other than `NAV`/`SHEET`/`ALERT`, or a title over 65,535 bytes fails with `AM_ERR_INVALID`, and a repeated screen id fails with `AM_ERR_DUP_KEY`, so two entries never share or alias one mounted root.
- **Deterministic LIS + Right-to-Left Anchor Simulation Emitter**:
  1. Compute LIS over retained children's old indices using strict `lower_bound` on `tails[]` with `prev[]` links, reconstructing from the final tail.
  2. **Step 4a (`OP_MOVE_CHILD`)**: Maintain simulated current retained sequence `cur[]` and `right_anchor = NONE`. Walk the target retained list **right-to-left (`k = m - 1` down to `0`)**:
     - If `target[k]` is in the LIS: leave it in place and set `right_anchor = target[k]`.
     - Otherwise: remove `u = target[k]` from `cur[]`; compute `target_index = (right_anchor == NONE) ? len(cur) : index_of(right_anchor in cur)` in the **post-removal** list `cur[]`; emit `OP_MOVE_CHILD(parent, u, target_index)`, insert `u` into `cur[]` at `target_index`, and set `right_anchor = u`.
     *(Exhaustively tested on all permutations of sizes `0..5`, including `[A,B,C]->[C,B,A]`, `[C,D,A,B]->[A,B,D,C]`, and `[A,B]->[N0,B,N1,A]`.)*
  3. **Step 4b (`OP_INSERT_CHILD`)**: With retained children now in exact final relative order, iterate `i = 0 .. final_len - 1` ascending and emit `OP_INSERT_CHILD(parent, new_child, i)` for each newly created child at index `i`.
- **Window-Relative `LazyList` v1 (Checked `render-row`, Jump Ordering, Visible-First Budget & Rebased Scroll Surface)**:
  - Fixed `item_h_q4` in `[16, 65536]`, `total_items <= 2^24`, `base_overscan + max_overscan <= 64`, host owns `UIScrollView`/`AlienScrollView` inertia.
  - **O(1) Placeholder + Checked `render-row` Contract**:
    - `view(state)` emits a lightweight `LAZY_LIST` placeholder node carrying `(list_id, total_items, item_h_q4, jump_target_y_q4, jump_seq)` without allocating offscreen rows.
    - No competing app-side scroll offset exists; core maintains authoritative per-list `(effective_scroll_y_q4, committed_max_scroll, committed_jump_seq, committed_scroll_gen)`. During layout/reconcile across all three engines:
    1. **Authoritative Staged Jump, Shrink-Contraction, Incremental Remount & `scroll_gen` Continuity**:
       - Compute `max_scroll = max(0, total * item_h_q4 - viewport_h_q4)`. If `jump_seq > committed_jump_seq`, set `eff = clamp(jump_target_y_q4, 0, max_scroll)`, `staged_jump_seq = jump_seq`, and `gen_bumped = true`; else set `eff = effective_scroll_y_q4`, `staged_jump_seq = committed_jump_seq`, `gen_bumped = false`.
       - Compute `clamped_scroll = clamp(eff, 0, max_scroll)`; if `!gen_bumped && (clamped_scroll < eff || max_scroll < committed_max_scroll || remounted_new_node_id)` (**any** scroll-range contraction, offset clamp, OR incremental `LAZY_LIST` remount to a new `node_id` while retaining `list_id`), set `gen_bumped = true`.
       - Stage `(staged_effective_scroll_y_q4 = clamped_scroll, staged_max_scroll = max_scroll, staged_scroll_gen = is_full_reset ? 0 : (gen_bumped ? (committed_scroll_gen + 1) : committed_scroll_gen))`, published atomically on `am_app_commit` and discarded on `abort`.
         - Rollover of `scroll_gen` near `0xFFFFFF00` triggers `FULL_RESET`, bumping `next_view_epoch++` and rebasing `scroll_gen = 0`.
       - Emit `staged_scroll_gen` in `OP_LIST_WINDOW` on normal, promoted, AND recovery frames (`0` on every `FULL_RESET`); Pass 2 overwrites `host_scroll_gen = op.scroll_gen` authoritatively before row projection and callback registration.
       - On `EV_SCROLL`, core rejects any event whose `arg4 (origin_scroll_gen) != committed_scroll_gen` OR whose `sample_seq <= staged_last_scroll_sample_seq`, blocking delayed pre-jump, pre-shrink, pre-remount, AND out-of-order same-generation scroll samples cleanly.
         - `staged_last_scroll_sample_seq` is a staged monotonic watermark per list, reset to `0` on `scroll_gen` advance, incremental remount, or `FULL_RESET` in lockstep with host's `host_scroll_sample_seq = 0`, published on `am_app_commit`, discarded on `abort` (rollover near `0xFFFFFF00` bumps `scroll_gen`).
    2. **Compute visible range FIRST from `clamped_scroll`**:
       - If `total == 0 || viewport_h_q4 == 0`, set `vis_first = 0, vis_end = 0, vis_count = 0` (and `first_idx = 0, end_idx = 0`, materializing `0` rows).
       - Else (`total > 0 && viewport_h_q4 > 0`) set `vis_first = clamped_scroll / item_h_q4`, `vis_end = min(total, (clamped_scroll + viewport_h_q4 + item_h_q4 - 1) / item_h_q4)`, `vis_count = vis_end - vis_first`.
    3. **Offset-Independent Scale-Aware Physical Span & Row Budget (Shared Across All 3 Engines)**:
       - Since `item_h_q4` is in `1/16 pt` and `display_scale_q4` (`[16, 128]`) is in `1/16 px/pt`, physical pixels equal `(q4_pt * display_scale_q4) / 256`.
       - Cap the materialized window span to **half** the `4,194,304 px` physical scroll surface: `max_window_span_q4 = (2097152 * 256) / display_scale_q4` (`<= 2,097,152 px` window span, guaranteeing at least `1,048,576 px` of native scroll runway on BOTH sides inside the `4,194,304 px` surface!).
       - Set `max_rows = min(256, max_window_span_q4 / item_h_q4)` (`>= 64` even at worst-case `display_scale_q4 = 128`, `item_h_q4 = 65536`).
       - Compute the **offset-independent worst-case visible row count** `worst_vis_rows = (total == 0 || viewport_h_q4 == 0) ? 0 : min(total, ((viewport_h_q4 - 1) / item_h_q4) + 2)` (provably `>= vis_count` for ALL `raw_scroll` via `clamped_scroll = clamp(raw_scroll, 0, max_scroll)`, verified in Lean 4 §6!).
       - If `worst_vis_rows > max_rows`: fail closed deterministically with **`AM_ERR_VIEWPORT_ROWS`** (never silently truncating visible rows, and guaranteeing that once a list fits its viewport, NO valid scroll offset can ever trigger `AM_ERR_VIEWPORT_ROWS`!).
    4. **Allocate overscan strictly from remaining budget `rem = max_rows - vis_count`**:
       - When `total == 0 || viewport_h_q4 == 0`, set `first_idx = 0, end_idx = 0`.
       - Else `ov = base_overscan + clamp(|velocity_q4| / 256, 0, max_overscan)`, `ov_top = min(ov, vis_first, rem / 2)`, `ov_bot = min(ov, total - vis_end, rem - ov_top)`, `first_idx = vis_first - ov_top`, `end_idx = vis_end + ov_bot`.
       - Guarantees `end_idx - first_idx <= max_rows <= 256` AND `(end_idx - first_idx) * item_h_q4 * display_scale_q4 <= 2097152 * 256` (physical window span `<= 2,097,152 px`).
    5. **Row rendering & window-relative diffing**:
       - For each `idx` in `[first_idx, end_idx)`, core invokes the checked `render-row(state, list_id, idx)` entrypoint (`entry_render_row` in `AMBC`, `vtable->render_row` in `AmAotVTable`, or direct call in `native_alien`), metered under the frame fuel budget.
         - Fails closed with `AM_ERR_NO_ROW_RENDERER` if `LAZY_LIST` has `total_items > 0` and `entry_render_row == 0xFFFF`.
       - Lays out each row in `(list_w_q4, item_h_q4)` (a `LAZY_LIST` in a row or below it fails with `AM_ERR_INVALID`, so rows never nest lists), and diffs rows by key `idx` with window-relative `y_q4 = (idx - first_idx) * item_h_q4` (`<= 2^24 << 2^29`), `window_origin_y_q4 = first_idx * item_h_q4`, and `restore_scroll_y_q4 = clamped_scroll`.
  - **Atomic Rebased Physical Scroll Surface & Mounted-Row Reprojection (Android & iOS)**:
    - When logical `content_h_q4` scaled to physical pixels at live `host_display_scale_q4` exceeds platform scroll limits (`4,194,304 px`), `AlienScrollView` maintains a 64-bit `logical_base_y_q4` anchor over a bounded physical surface sized strictly at live `host_display_scale_q4`:
      - `S_phys = 2 * ((2097152 * 256) / host_display_scale_q4)` (`4,194,304 px` at the live scale, including during compatible snapshot recovery).
    - Let `O = window_origin_y_q4` and `W = (end_idx - first_idx) * item_h_q4 <= S_phys / 2`. The host selects `logical_base_y_q4 = clamp(O - (S_phys - W) / 2, 0, max(0, content_h_q4 - S_phys))`.
    - This **mathematically guarantees BOTH `logical_base_y_q4 <= O <= O + W <= logical_base_y_q4 + S_phys` AND at least `S_phys / 4 = 1,048,576 px` (modulo `q4` rounding) of native scroll runway on every side not clipped by a true content boundary (`0` or `content_h_q4`)**.
    - On every `OP_LIST_WINDOW`, long-distance `OP_SCROLL_TO` (upward or downward), or `FULL_RESET` restoration, Pass 2 **atomically installs `(content_h_q4, logical_base_y_q4, physical_scroll_offset, window_origin_y_q4)` BEFORE projecting row frames**.
      - Reprojects ALL currently mounted child rows from their host-cached window-relative `y_q4` whenever `logical_base_y_q4` or `window_origin_y_q4` changed (even for retained rows with zero `OP_SET_FRAME` ops in that patch), keeping every mounted row's physical coordinate strictly inside `[0, 4194304]` px.
  - **Durable `pending_logical_scroll[list_id]` State Machine (Sole Durable Source for ALL `LAZY_LIST` Drags, Staged-Until-Commit, Receipt-Retired, Provenance-Gated, Shared Coverage Predicate)**:
    - **Storage & durability**: keyed by each `LAZY_LIST`'s Pass-1-verified unique immutable `list_id`, storing `(target_y_q4, last_sent_gen, last_sent_sample_seq, drag_seq)` with monotonic `drag_seq:u64` incremented on every accepted real user drag/update.
      - `pending_logical_scroll[list_id]` IS the **sole durable host drain source for ALL accepted `LAZY_LIST` user drags (both covered and uncovered)**.
      - Never relies on a transient `EV_SCROLL` queue that a `FULL_RESET` or abort can discard, and is **never cleared or truncated directly during Pass 2 before `am_app_commit` succeeds**.
    - **Authoritative `LAZY_LIST` viewport geometry**: both hosts size every `LAZY_LIST` strictly to its committed/candidate `OP_SET_FRAME.h_q4` (`list_frame_h_q4`) until core receives `EV_VIEWPORT` and emits a resized `OP_SET_FRAME` atomically alongside `OP_LIST_WINDOW` in the same patch.
      - Hosts never expand the native list viewport ahead of its mounted window.
    - **Shared viewport-and-surface coverage predicate** (`is_viewport_covered(y, content_h_q4, list_frame_h_q4, logical_base_y_q4, S_phys, O, W)`, shared by Pass 1, Pass 2, and the real-drag path):
      - Let `max_scroll = max(0, content_h_q4 - list_frame_h_q4)`, `in_range = (0 <= y && y <= max_scroll)`, `[need_start, need_end] = [clamp(y, 0, content_h_q4), clamp(y + list_frame_h_q4, 0, content_h_q4)]`.
      - `surface_ok = (need_start >= need_end) || (content_h_q4 <= S_phys) || (y >= logical_base_y_q4 && y + list_frame_h_q4 <= logical_base_y_q4 + S_phys)` and `window_ok = (need_start >= need_end) || (need_start >= O && need_end <= O + W)`.
      - Empty/zero-height viewports (`need_start >= need_end`) are trivially covered on both surface and window without requiring a deep preserved logical offset to lie on the empty window's physical surface.
      - When `list_frame_h_q4 == 0`, Pass 2 parks the native physical scroll offset at `0` while preserving core's deep logical offset for regrowth. Covered iff **`in_range && surface_ok && window_ok`**.
    - **Pass 1 fail-closed shadow-tree checks on EVERY `LAZY_LIST` (updated OR retained, including patches mutating children without `OP_LIST_WINDOW`)**:
      - (i) `is_viewport_covered(restore_scroll_y_q4, content_h_q4, list_frame_h_q4, logical_base_y_q4, S_phys, O, W) == true` (enforcing `0 <= restore_scroll_y_q4 <= max_scroll` BEFORE window coverage).
      - (ii) Whenever a `LAZY_LIST`'s `OP_SET_FRAME.h_q4` changes, `OP_LIST_WINDOW` MUST also be present in the same patch (paired normatively with core's emission rule in §3.1 so sub-row frame shrinks/grows always emit `OP_LIST_WINDOW`).
      - (iii) Every `OP_SCROLL_TO` targeting a `LAZY_LIST` MUST be paired with `OP_LIST_WINDOW` in the same patch with `op_scroll_to.jump_seq == op_list_window.jump_seq` AND `clamp(op_scroll_to.target_y_q4, 0, max(0, op_list_window.content_h_q4 - list_frame_h_q4)) == op_list_window.restore_scroll_y_q4`.
        - Guarantees the exact offset Pass 2 installs on BOTH jumps and temporary fallbacks is ALWAYS in-range and covered by `[O, O + W]` and `S_phys`.
      - (iv) **Mounted-row completeness in candidate child registry**: the candidate `LAZY_LIST` MUST have exactly `end_idx - first_idx` mounted children.
        - For every slot `k` in `0 .. (end_idx - first_idx - 1)`, candidate child `k` MUST be mounted with window-relative frame `y_q4 == k * item_h_q4` and `h_q4 == item_h_q4` (rejecting any patch that drops or mispositions a visible row while retaining `OP_LIST_WINDOW`).
    1. **Lifecycle, synchronous provenance/ordering gate & receipt-verified clears**:
       - On iOS (`UIScrollViewDelegate.scrollViewDidScroll:`) and Android (`AlienScrollView.onScrollChanged`), real user scroll callbacks fire synchronously on the owner UI thread (suppressed during host programmatic positioning/clamping and `apply_in_progress`).
         - Callbacks atomically capture `(offset, origin_view_epoch, node_id, bind_incarnation, origin_scroll_gen, capture_seq = ++host_scroll_capture_seq)`.
       - Every scroll callback MUST validate its captured mount identity AND monotonic capture order **before** mutating `drag_seq` or `pending_logical_scroll`:
         - Verify `!apply_in_progress`, `list_frame_h_q4 > 0`, `cb.origin_view_epoch == host_committed_view_epoch`, `cb.node_id` is STILL the currently mounted live node for `list_id`.
         - Verify `cb.bind_incarnation == live_list.active_bind_incarnation[EV_SCROLL]` (session-monotonic `u64` minted per `(node_id, ev_kind)` on mount/rebind), `cb.origin_scroll_gen == host_scroll_gen`, AND **`cb.capture_seq > live_list.last_accepted_capture_seq`**.
       - On every `scroll_gen` advance, jump, remount, or `FULL_RESET`, Pass 2 advances `live_list.last_accepted_capture_seq = host_scroll_capture_seq`.
         - Any delayed, retired, mismatched, out-of-order, or unattributed callback lacking an atomically bound tuple is **dropped immediately with zero resampling and zero mutation to durable state**, advancing `live_list.last_accepted_capture_seq = cb.capture_seq` only upon acceptance.
       - Durable entries (and per-`list_id` committed `host_last_jump_seq`) are mutated/cleared ONLY:
       - **(a) On `am_app_commit(token) == AM_OK`** in strict order:
         - **First (when pre-Pass-2 latched `is_hot_reload == true`)**: discard ALL old-code `pending_logical_scroll` and `host_last_jump_seq` entries and atomically seed `host_last_jump_seq[list_id] = staged_jump_seq` from the committed reload snapshot.
           - Ensures migrated non-zero `jump_seq` values are never misclassified as new jumps on the next frame.
         - **Second (when `!is_hot_reload`)**: update staged `host_last_jump_seq[list_id]`, discard absent `list_id`s, and evaluate **EVERY live `LAZY_LIST` in the newly committed tree with active `pending_logical_scroll[list_id]` (whether or not `OP_LIST_WINDOW` was emitted in this patch)**:
           - Skip mutation if live `drag_seq` advanced after Pass 2 due to a newer accepted real user drag; else if `CLEAR_JUMP` was staged for `list_id`, retire `pending_logical_scroll[list_id]`.
           - Else if `AmPatchEnvelope.committed_scroll_acks` confirms `(list_id, entry.last_sent_gen, entry.last_sent_sample_seq)` (with `entry.last_sent_sample_seq != 0`) AND `is_viewport_covered(clamp(entry.target_y_q4, 0, max_scroll), ...)` holds against the committed window, **retire `pending_logical_scroll[list_id]` cleanly**.
             - Prevents any infinite drain loop when an acknowledged retry omits an unchanged `OP_LIST_WINDOW`.
           - Else if Pass 2 staged `SET(clamped_desired_y, new_node_id, observed_drag_seq)` (or clamped `desired_y` under `CLEAR_IF_ACKED` without matching ack), update `entry.target_y_q4 = clamped_desired_y` (keeping `pending_logical_scroll[list_id]` active so the next tick drains it cleanly).
       - **(b) Immediately upon an accepted real (non-suppressed) user drag/scroll gesture on the live `list_id`**:
         - Increment `drag_seq`, clamp `clamped_drag_y = clamp(drag_y, 0, max(0, content_h_q4 - list_frame_h_q4))`, and **ALWAYS persist/update `pending_logical_scroll[list_id] = (clamped_drag_y, last_sent_gen=0, last_sent_sample_seq=0, drag_seq)`**.
           - Keeps BOTH covered and uncovered drags durable across `FULL_RESET` and aborts until core explicitly acknowledges them.
         - If `is_viewport_covered(clamped_drag_y, content_h_q4, list_frame_h_q4, logical_base_y_q4, S_phys, O, W)` is `false` (either `surface_ok` or `window_ok` fails), **immediately constrain the native scroll view's display offset before display**:
           - Synchronously cancel any active fling at the uncovered boundary and position to `clamp(clamped_drag_y, O, max(O, O + W - list_frame_h_q4)) - logical_base_y_q4` with callbacks suppressed so blank rows can NEVER be exposed even if the corrective turn is deferred or aborts.
         - If Pass 2 aborts (`AM_ABORT_HOST_RESET`), Pass 2 discards all staged scroll/jump outcomes and leaves durable `pending_logical_scroll` and `host_last_jump_seq` **completely untouched** (neither cleared nor truncated to the aborted candidate's extent).
    2. **Pass 2 unconditional window/generation install & staged jump/coverage check**:
       - Before Pass 2 starts, the host latches **`is_hot_reload = (envelope.code_epoch != host_active_code_epoch)` once** and uses that latched flag consistently across Pass 2, post-commit scroll cleanup, and post-commit Phases A/B/C (independent of when the async completion queue publishes `host_active_code_epoch = envelope.code_epoch`).
       - Applies to every `LAZY_LIST` receiving `OP_LIST_WINDOW` (with or without `OP_SCROLL_TO`); for retained `LAZY_LIST`s without `OP_LIST_WINDOW`, Pass 2 still snapshots `observed_drag_seq` so Step 1(a) can retire any acknowledged `pending_logical_scroll[list_id]` cleanly on commit:
       - **Step 2a (Unconditional surface, generation & watermark install FIRST)**:
         - Always compute and install the candidate `(content_h_q4, logical_base_y_q4, window_origin_y_q4)` (for `[O, O + W]` at live `S_phys`), unconditionally overwrite `host_scroll_gen = op.scroll_gen`.
         - Determine `has_new_jump = (!is_hot_reload) && ((has_op_scroll_to && op_scroll_to.jump_seq > host_last_jump_seq) || (op.jump_seq > host_last_jump_seq))`.
           - Detects BOTH incremental `OP_SCROLL_TO` jumps AND jumps carried by a promoted `FULL_RESET` via `OP_LIST_WINDOW.jump_seq`, while remaining `false` on an ordinary snapshot restore where `op.jump_seq == host_last_jump_seq`.
         - Whenever `is_full_reset || op.scroll_gen != old_host_scroll_gen || new_node_id != old_node_id || has_new_jump`, reset `host_scroll_sample_seq = 0` and advance `live_list.last_accepted_capture_seq = host_scroll_capture_seq` BEFORE jump positioning, row projection, and callback registration.
       - **Step 2b (Jump positioning vs. staged coverage check)**:
         - Snapshot `observed_drag_seq` and use the candidate frame height `list_frame_h_q4` (guaranteed by Pass 1 so BOTH `op.restore_scroll_y_q4` and any paired `OP_SCROLL_TO` clamped target equal `op.restore_scroll_y_q4`, satisfy `0 <= op.restore_scroll_y_q4 <= max_scroll`, and are covered by `[O, O + W]` and `S_phys`).
         - **When `has_new_jump` is `true`**:
           - Let `jump_target = op.restore_scroll_y_q4` (Pass-1-verified equal to clamped `op_scroll_to.target_y_q4` when paired) and `new_jseq = op.jump_seq`.
           - **Synchronously cancel any in-flight native fling/deceleration animation BEFORE positioning** (`OverScroller.abortAnimation()` / cancel posted fling runnable on Android `AlienScrollView`; cancel `UIScrollView` deceleration/pan gesture on iOS).
           - Position the native scroll view to `(list_frame_h_q4 == 0) ? 0 : (jump_target - logical_base_y_q4)` (suppressing synchronous scroll callback) and suppress the pre-jump inertia drift check for that frame.
           - **Stage `CLEAR_JUMP(observed_drag_seq)` plus `staged_jump_seq = new_jseq`** (applied ONLY on `am_app_commit`, so a Pass 2 abort preserves both pre-jump `pending_logical_scroll` and `host_last_jump_seq`).
         - **When `!has_new_jump` (choosing `desired_y`)**:
           - Use `op.restore_scroll_y_q4` when latched `is_hot_reload == true` (ignoring old-code `pending_logical_scroll[list_id]` while leaving the durable table untouched until commit).
           - On non-reload frames, use `pending_logical_scroll[list_id].active ? pending_logical_scroll[list_id].target_y_q4 : ((is_full_reset || freshly_mounted || old_list_frame_h_q4 == 0) ? op.restore_scroll_y_q4 : live_scroll_y)`.
             - Ensures regrowing out of zero height ALWAYS restores core's preserved deep logical offset rather than parked physical `0`.
           - Clamp `desired_y = clamp(desired_y, 0, max(0, op.content_h_q4 - list_frame_h_q4))` and evaluate **`is_viewport_covered(desired_y, op.content_h_q4, list_frame_h_q4, logical_base_y_q4, S_phys, O, W)`** against the newly installed `logical_base_y_q4` and `[O, O + W]`.
         - **If covered (`true`)**:
           - Reposition whenever `is_full_reset || list_frame_h_q4 == 0 || old_list_frame_h_q4 == 0 || logical_base_y_q4 != old_logical_base_y_q4 || desired_y != live_scroll_y` (forcing positioning on transitions INTO AND OUT OF zero height).
             - Leaves native scroll position AND active inertia 100% untouched when `list_frame_h_q4 > 0 && old_list_frame_h_q4 > 0 && desired_y == live_scroll_y && !is_full_reset && logical_base_y_q4 == old_logical_base_y_q4`.
             - **Synchronously cancel OR delta-reanchor any active native fling animation BEFORE positioning**: on shrink clamp, `list_frame_h_q4 == 0`, `old_list_frame_h_q4 == 0`, or `is_full_reset`, always synchronously cancel `OverScroller`/deceleration.
             - On a pure non-jump physical rebase where `logical_base_y_q4` shifts while covered, either capture signed `currVelocity` -> `abortAnimation()` -> reposition to `desired_y - logical_base_y_q4` -> restart fling in the rebased physical frame so motion continues strictly as deltas.
               - Or synchronously cancel the fling so an old-coordinate `OverScroller.currY` can NEVER jump by `delta_base`.
             - Position the native scroll view to `(list_frame_h_q4 == 0) ? 0 : (desired_y - logical_base_y_q4)` (suppressing synchronous scroll callback; parking physical offset at `0` when zero-height while preserving core's deep logical offset for regrowth).
           - Then (when `!is_hot_reload`) **stage `CLEAR_IF_ACKED(desired_y, observed_drag_seq)`** (plus `staged_jump_seq = op.jump_seq` on hot reload):
             - Upon `am_app_commit`, if `AmPatchEnvelope.committed_scroll_acks` confirms `(list_id, entry.last_sent_gen, entry.last_sent_sample_seq)`, `pending_logical_scroll[list_id]` retires cleanly.
             - If NOT confirmed (e.g., an older suspended turn's window happened to cover a newer drag that core never received), `pending_logical_scroll[list_id]` stays active (clamped to `desired_y`) and drains on the very next tick so core's scroll handler and recovery snapshot ALWAYS receive it.
         - **If uncovered (`false`, unreachable on `is_hot_reload`)**:
           - Anchor the physical surface on `[O, O + W]`, **synchronously cancel any active native fling/deceleration animation BEFORE temporary positioning**, and position the native scroll view temporarily to the Pass-1-verified covered display offset `op.restore_scroll_y_q4 - logical_base_y_q4`.
           - Suppress synchronous scroll callbacks (so the viewport NEVER renders a blank frame even if the corrective turn is deferred) and **stage `SET(desired_y, new_node_id, observed_drag_seq)`** (retaining the user's true `desired_y` as the durable retry target, applied upon `am_app_commit` iff `drag_seq` did not advance).
         - **Ordinary `SCROLL_VIEW` jump persistence & listener re-incarnation**:
           - On `LAZY_LIST`, every new jump bumps `scroll_gen` and always emits `OP_LIST_WINDOW` alongside `OP_SCROLL_TO` on incremental frames (or via `OP_LIST_WINDOW.jump_seq` on promoted `FULL_RESET`).
           - On ordinary `SCROLL_VIEW` (which has no `OP_LIST_WINDOW`), core stages and persists `(staged_scroll_y_q4 = clamp(jump_target_y_q4, 0, max(0, scroll_content_h_q4 - list_frame_h_q4)), staged_jump_seq = jump_seq)` into `tree_snapshot[1 - tree_active]` whenever `jump_seq > committed_jump_seq`.
             - Emits `OP_SCROLL_TO` on incremental frames or `OP_SCROLL_RESTORE(node_id, restore_scroll_y_q4, jump_seq)` on `FULL_RESET`/recovery/hot-reload so recovery immediately after a jump with zero intervening user scroll restores the jumped offset and seeds `host_last_jump_seq[node_id]` cleanly across node renumbering and reload.
           - In Pass 2 on an incremental `SCROLL_VIEW` `OP_SCROLL_TO` with `jump_seq > host_last_jump_seq`:
             - Clamp `target_y_q4` to `[0, max(0, scroll_content_h_q4 - list_frame_h_q4)]` and **synchronously cancel any active native fling/deceleration animation BEFORE positioning** (`OverScroller.abortAnimation()` / cancel posted fling runnable on Android `AlienScrollView`; cancel `UIScrollView` deceleration/pan gesture on iOS).
               - Prevents any pre-jump momentum tick from firing post-commit through the replacement listener.
             - Position the scroll view suppressing synchronous callbacks, and **prepare and attach the replacement scroll listener with `next_incarnation = ++host_bind_incarnation` during Pass 2 BEFORE `am_app_commit`** (so any attachment failure aborts cleanly via `AM_ABORT_HOST_RESET` before commit, with zero fallible native calls after commit).
             - Stage `(staged_jump_seq = jump_seq, staged_incarnation = next_incarnation, cutoff_capture_seq = host_scroll_capture_seq)`.
           - Upon `am_app_commit`, the host **infallibly in-memory** updates `host_last_jump_seq[node_id] = staged_jump_seq`, publishes `live_node.active_bind_incarnation[EV_SCROLL] = staged_incarnation`, and advances `live_node.last_accepted_capture_seq = max(last_accepted_capture_seq, cutoff_capture_seq)`.
             - Drops all queued pre-jump `EV_SCROLL` records for that `SCROLL_VIEW`, blocking pre-jump samples captured during `MEASURE_PENDING` from reaching `update()` or overwriting committed recovery offset.
           - Explicitly tested with ordinary `SCROLL_VIEW` recovery immediately after `OP_SCROLL_TO` with zero intervening user scroll, a post-jump fling-cancellation regression, AND a non-jump rebase fling-tick regression verifying zero `delta_base` jump.
    3. **Durable drain, retry, retagging & deterministic-trap forward-progress quarantine**:
       - **Fresh synthesis & retagging on every host drain tick (see §4.3 drain priority)**:
         - For each live `LAZY_LIST` with active `pending_logical_scroll[list_id]`, allocate `next_sample_seq = host_scroll_sample_seq + 1` (setting `pending_rollover_reset = true` instead of overflowing if `>= 0xFFFFFF00`) and record `entry.last_sent_gen = host_scroll_gen, entry.last_sent_sample_seq = next_sample_seq`.
         - Freshly synthesize an `EV_SCROLL` record directly from `pending_logical_scroll[list_id]` with `arg0 = target_y_q4`, `arg1 = list_frame_h_q4`, `arg2 = 0`, **freshly tagged** with `(node_id, committed_handler_id, host_committed_view_epoch, host_scroll_gen, next_sample_seq)`.
       - **Transient aborts never clear `pending_logical_scroll[list_id]`**:
         - `AM_ABORT_VALIDATION`, `MEASURE_PENDING` abort, `!can_commit_presentations()`, Pass 2 `AM_ABORT_HOST_RESET`, or an unacknowledged older turn's window commit (including non-jump `FULL_RESET`) keep the entry active.
         - The next drain tick retries and retags it across aborts, `scroll_gen` advances, and `FULL_RESET` remounts until core explicitly acknowledges `(list_id, last_sent_gen, last_sent_sample_seq)` with a covering committed window (with or without `OP_LIST_WINDOW`), or a jump/hot-reload supersedes it.
       - **Exhaustive failure partition (across `am_app_step` AND `am_app_provide_measures`)**:
         - Transient host/lifecycle aborts (`AM_ABORT_VALIDATION`, `!can_commit_presentations()`, `measure_env_gen` mismatch, `AM_ABORT_HOST_RESET`, `AM_ERR_PENDING`, `AM_ERR_EFFECTS_PENDING`, `AM_ERR_BUSY`) remain retryable indefinitely.
         - **EVERY other core error returned anywhere in the turn** (inside `am_app_step` OR inside resumed `am_app_provide_measures`) is a deterministic turn failure:
           - Includes `AM_ERR_DIV_ZERO`, `AM_ERR_SHIFT`, `AM_ERR_OVERFLOW`, `AM_ERR_FUEL`, `AM_ERR_STACK`, `AM_ERR_DUP_KEY`, `AM_ERR_VIEWPORT_ROWS`, `AM_ERR_NO_ROW_RENDERER`, `AM_ERR_FRAME_LIMIT`, `AM_ERR_OOM`, `AM_ERR_STATE_TOO_LARGE`, `AM_ERR_SCHEMA_MISMATCH`, `AM_ERR_MEASURE_LIMIT`.
       - **FIFO single-event isolation**:
         - When a combined drain batch hits ANY deterministic turn failure, the host aborts any pending token cleanly and retries **every event from that failed batch in FIFO order as isolated single-event batches**.
         - Covers ordinary queued UI events (`EV_TAP`/`EV_LONG_PRESS`/`EV_TOGGLE`/`EV_NAV_POP`/`SCROLL_VIEW EV_SCROLL`), durable `pending_logical_scroll`/`uncommitted_text_edits`, AND retained async completions (`EV_TIMER`/`EV_EFFECT_RESULT`), so a trapping event never drops sibling valid events like a co-batched `EV_TOGGLE`.
       - **Isolated ordinary UI event failure & `TOGGLE` visual reconciliation**:
         - If an isolated ordinary UI event deterministically fails (in `am_app_step` or resumed `am_app_provide_measures`), retire/drop that single failing event and **synchronously restore any native-first mutated widget back to its committed shadow state ONLY if no newer queued/live mutation for that same `(node_id, ev_kind)` exists**.
           - Rolling back a failed `EV_SCROLL(100)`, `EV_TOGGLE`, or `EV_NAV_POP` NEVER clobbers a newer queued `EV_SCROLL(200)`, subsequent toggle, or second `EV_NAV_POP`.
           - Restores `TOGGLE` to committed `PROP_CHECKED`, ordinary `SCROLL_VIEW` to committed scroll offset, or defers `EV_NAV_POP` stack repair under §4.3's shared supersession rule (callbacks suppressed, falling back to snapshot recovery if restoration throws), and emits `onCoreError(err_code)` while continuing remaining events.
         - On a retained `TOGGLE` (non-`FULL_RESET`, `!is_hot_reload`), Pass 2 ALWAYS updates the candidate shadow tree's `PROP_CHECKED`.
           - Skips mutating the live native `TOGGLE`'s visual checked state whenever a newer queued `EV_TOGGLE` exists for `node_id` that remains valid under the candidate binding (not unbound or rebound in this patch), preventing a suspended earlier toggle turn from visually reverting a newer queued flip before it drains.
         - After any **successful** turn commit (whether `EV_TOGGLE` was consumed OR a handler rebind/unbind occurred) AND whenever drain drops/invalidates a stale queued `EV_TOGGLE` (e.g., due to superseded `bind_incarnation`):
           - If no newer valid queued/live `EV_TOGGLE` remains for a mounted `TOGGLE` `node_id` and its native visual checked state differs from committed `PROP_CHECKED`, synchronously reconcile the native `TOGGLE` back to committed `PROP_CHECKED`.
           - Runs inside `apply_in_progress` when on commit, with callbacks suppressed, falling back to snapshot recovery if the setter throws.
       - **Isolated durable scroll/text compare-and-retire guard**:
         - If an isolated durable scroll/text entry STILL fails with ANY deterministic turn failure (in `am_app_step` OR resumed `am_app_provide_measures`), quarantine/retire that poison-pill entry and synchronously restore the widget.
           - Runs **ONLY iff the live durable entry's `drag_seq` (`pending_logical_scroll[list_id]`) or `rev` (`uncommitted_text_edits[field_id]`) STILL equals the submitted failing turn's `drag_seq`/`rev`**.
         - Preserves any newer edit/drag entered during `MEASURE_PENDING` untouched so it drains cleanly on the next tick; restores `LAZY_LIST` to committed `restore_scroll_y_q4` or `TEXT_FIELD` to committed `PROP_TEXT` with callbacks suppressed, falling back to snapshot recovery if restoration throws, and emits `onCoreError(err_code)`.
       - **Isolated async completion quarantine (`AM_EV_FLAG_QUARANTINE_ASYNC`)**: if an isolated async completion `(code_epoch, kind, id)` STILL deterministically fails, the host submits a 1-event `AMEV` batch with `flags = AM_EV_FLAG_QUARANTINE_ASYNC`.
         - Core verifies `ev.origin_code_epoch == committed_code_epoch`, stages removal of `(kind, id)` from core's 256-slot pending-async set **WITHOUT invoking `update()`, `view()`, or layout** (zero trap possible, `0` patch ops, no `frame_seq` advance), and returns a 0-op `AmPatchEnvelope` carrying `consumed_async = [(kind, id)]`.
         - The host commits immediately (`am_app_commit(token) == AM_OK`, bypassing Pass 2 view mutation and `measure_env_gen` checks since `op_count == 0`), freeing BOTH core's and host's 256-slot queue entries for `(kind, id)` atomically and emitting `onCoreError(err_code)` so subsequent turns always make forward progress.
       - **Mandatory regression coverage**:
         - Scroll & rebase: full-span `W == max_window_span_q4` interior upward-drag, short/empty list zero-spurious-scroll, zero-height shrink-and-regrow at a deep offset `> S_phys`, zero-row-frame-op rebase, sub-row frame shrink emitting `OP_LIST_WINDOW`, shrink-then-regrow, jump-supersedes-drift.
         - Durability & validation: Pass-2 presentation-abort scroll-target preservation, uncovered-drag display clamping, covered-drag-survives-non-jump-FULL_RESET, acked-retry-without-OP_LIST_WINDOW-terminates, frame-only-resize-rejection, missing-row-child-rejection, out-of-range-restore-offset-rejection.
         - Quarantine & retries: poison-pill deterministic-trap quarantine, unacknowledged-in-flight-turn-preserves-newer-drag, and aborted-corrective-scroll retry across Pass 1 abort, `scroll_gen` bump, and `FULL_RESET`.

### 4.3 Ownership Table, Transitive Two-Space Old-Gen, Dual-Epoch FSM & Concurrency

**Arena & Buffer Ownership**:

- **`frame_arena`** (`4 MiB`)
  - **Owner & Lifetime**: Core scratch (`view()`, layout, diff, `AMMQ`, suspended measure state).
  - **Reset / Reclamation Rule**: Reset O(1) (`used = 0`) inside `am_app_step` AFTER copying `next_tree` to inactive nursery and encoding `out_patch_buf` (retained across `MEASURE_PENDING` within one turn).
- **`out_patch_buf`** (`4 MiB`)
  - **Owner & Lifetime**: Core output borrow returned by `am_app_step`.
  - **Reset / Reclamation Rule**: Valid until `am_app_commit`, `am_app_abort`, or `am_app_destroy`.
- **`out_effect_buf`** (`256 KiB`)
  - **Owner & Lifetime**: Pre-encoded inside `am_app_step`; exposed ONLY by `am_app_commit`.
  - **Reset / Reclamation Rule**: Retryably readable until explicit `am_app_ack_effects` (`step`, `hotReload`, AND `emitRecoveryReset` ALL return `AM_ERR_EFFECTS_PENDING` while `unacked_effects == true`).
- **`state_nursery[2]`** (`4 MiB` each)
  - **Owner & Lifetime**: Active (`state_active`, committed `State` ONLY) vs inactive (`1 - state_active`, staged `State` ONLY).
  - **Reset / Reclamation Rule**: Transitive graph evacuation copies staged `State` (incl. strings from retiring `code_str_arena`) inside `am_app_step`.
    - **Invariant**: `compacted_this_turn => state_changed_this_turn = true`: even on a logically unchanged state at compaction threshold, compaction stages and rewrites the state root into `state_nursery[1 - state_active]` so `state_active` and `old_active` always flip together.
    - `commit` flips `state_active ^= 1` **iff `state_changed_this_turn == true`**.
- **`tree_snapshot[2]`** (`6 MiB` each)
  - **Owner & Lifetime**: Active (`tree_active`, committed self-contained laid-out tree + bindings + committed scroll offsets + committed viewport geometry & `measure_env_gen`) vs inactive (`1 - tree_active`, staged tree snapshot).
  - **Reset / Reclamation Rule**: Flat self-contained arrays (ZERO pointers into `state_nursery` or `old_gen`), gated pre-staging by `snapshot_bytes(next_tree) <= 6 MiB` (`AM_ERR_FRAME_LIMIT`).
    - Normal `am_app_step` copies `next_tree` here before resetting `frame_arena` (`tree_changed_this_turn = true`).
    - `am_app_emit_recovery_reset` clones `tree_snapshot[tree_active]` into equal-sized `tree_snapshot[1 - tree_active]` while renumbering `u32` IDs `1..N` (`tree_changed_this_turn = true`, 0-byte size delta -> **mathematically guaranteed to fit** while leaving `state_nursery` and `old_gen` untouched).
    - `AM_EV_FLAG_QUARANTINE_ASYNC` sets `tree_changed_this_turn = false` (leaving `tree_snapshot[tree_active]` untouched). `commit` flips `tree_active ^= 1` **iff `tree_changed_this_turn == true`** in O(1).
- **`old_gen[2]`** (`2 x 16 MiB`)
  - **Owner & Lifetime**: Active (`old_active`) vs inactive (`1 - old_active`) immutable long-lived `State` spaces (`K = 4` survivors or `mob-freeze`).
  - **Graph-aware transitive Cheney evacuation** (runs ONLY during `step`/`hotReload`, never during snapshot recovery):
    - (a) On non-compacting steps, speculative promotions copy their full transitive closure above a snapshotted `old_used_watermark` in `old_gen[old_active]` (restored verbatim on abort/OOM, zero nursery/`code_str_arena` back-pointers).
    - (b) When `old_gen[old_active] > 80%`, compaction copies ALL live old-gen objects into **`old_gen[1 - old_active]`** using a side forwarding table (source stays 100% read-only).
      - Rewrites BOTH staged nursery roots (forcing `state_changed_this_turn = true`) AND internal pointer fields inside the destination copies, and sets `compacted_this_turn = true`.
    - If post-compaction occupancy still exceeds 80%, fail closed with `AM_ERR_OOM` before staging. `commit` flips `old_active ^= 1` **iff `compacted_this_turn == true`**; retired old-gen resets at start of a future step. Debug/ASan invariant: zero staged roots or reachable objects may point into any space retired by commit.

**Dual-Epoch Transactional State Machine (`view_epoch` vs `code_epoch`)**:
- **Initial state**:
  - `committed_view_epoch = 0`, `next_view_epoch = 1` (sole monotonic epoch allocator for ALL `FULL_RESET` paths, **never reused even when a staged `FULL_RESET` aborts in Pass 2**).
    - Fails closed with `AM_ERR_EPOCH_EXHAUSTED` if `next_view_epoch >= 0xFFFFFF00` before `u32` wrap, bounding unconditional snapshot recovery to `< 0xFFFFFF00` resets per session.
  - `committed_code_epoch = 1`, `committed_frame_seq = 0`, `committed_measure_env_gen = 0` (so bootstrap `EV_VIEWPORT` with `measure_env_gen >= 1` passes validation), `turn_state = IDLE`, `pending_token = 0`, `force_full_reset = true`, `unacked_effects = false`.
- **Turn & Effect-Ack Guards + Unified `AmPatchEnvelope`**:
  - State flow: `IDLE -> MEASURE_PENDING(token, round, turn_measure_env_gen) -> PATCH_PENDING(token) -> IDLE`.
    - Calling `step`, `hotReload`, or `emitRecoveryReset` when `turn_state != IDLE` returns `AM_ERR_PENDING`, and calling ANY of those three when `unacked_effects == true` returns `AM_ERR_EFFECTS_PENDING` (guaranteeing committed effects can never be overwritten or dropped before host acknowledgment).
  - **Whichever call transitions into `PATCH_PENDING`** (direct `am_app_step`, resumed `am_app_provide_measures`, `am_app_hot_reload`, or `am_app_emit_recovery_reset`, and their JNI counterparts) returns the single unified **`AmPatchEnvelope`** carrying:
    - `(pending_token, code_epoch, measure_env_gen, patch_bytes, consumed_count, consumed_async[(kind:u8, id:u32)], committed_text_rev_count, committed_text_revs[(field_id, rev)], committed_scroll_ack_count, committed_scroll_acks[(list_id, origin_scroll_gen, sample_seq)])`.
    - `consumed_count = 0, committed_text_rev_count = 0, committed_scroll_ack_count = 0` on recovery/reload or diverged-batch drops; recovery returns `tree_snapshot.measure_env_gen`. Calling `abort` from either `MEASURE_PENDING` or `PATCH_PENDING` discards any staged receipt cleanly.
- **Universal Pass 1 Freshness & Live-Scale Compatibility Check (Entire Candidate Tree)**:
  - Before Pass 2 mounts **any** candidate patch (normal, resumed from `MEASURE_PENDING`, deferred, reload, or recovery), Pass 1 checks at the **live host environment**:
    - (a) **`envelope.measure_env_gen == host_measure_env_gen`** (rejecting stale-scale or stale-font-scale patches, including pure cache-hit text-only patches and stale recovery snapshots).
    - (b) `(end_idx - first_idx) * item_h_q4 * host_display_scale_q4 <= 2097152 * 256` on **EVERY live `LAZY_LIST`** in the resulting candidate shadow tree (both updated and retained lists).
    - (c) `content_h_q4 * host_display_scale_q4 <= 4194304 * 256` on **EVERY live ordinary `SCROLL_VIEW`** in the candidate shadow tree.
  - If ANY check fails, Pass 1 rejects the patch cleanly (`am_app_abort(token, AM_ABORT_VALIDATION)`, 0 native mutations) and schedules the retained `EV_VIEWPORT(host_display_scale_q4, ..., host_measure_env_gen)` with `AM_EV_FLAG_REQUEST_RESET`.
    - Core flushes its text cache and recomputes scale/environment-compatible layout and scroll surfaces cleanly (fault-injection tested for display/font-scale changes between measurement pass 1 and pass 2 AND after cache-hit layout prior to Pass 1).
- **Direct Non-Failing Snapshot Recovery (`am_app_emit_recovery_reset`) & Geometry/Environment Change Retention**:
  - Whenever `force_full_reset == true` after a Pass 2 host-reset abort or host-sync mismatch (and a committed tree already exists), recovery leaves `state_nursery[state_active]` and `old_gen[old_active]` **completely untouched** (`state_changed_this_turn = false`, `compacted_this_turn = false`).
  - Clones the self-contained flat snapshot from `tree_snapshot[tree_active]` into equal-sized `tree_snapshot[1 - tree_active]` while deterministically renumbering live nodes `1..N` in pre-order (0-byte size change -> guaranteed to fit).
    - Remaps `(node_id, ev_kind) -> handler_id` bindings and `OP_PRESENT_STACK` `root_node_id`s identically, and rebases every `TEXT_FIELD`'s `PROP_TEXT_REV = 1`.
  - Emits `FULL_RESET` (carrying each `LAZY_LIST`'s committed `list_id`, `restore_scroll_y_q4`, and **rebased `scroll_gen = 0`**, matching `tree_snapshot[1 - tree_active]`) into `out_patch_buf` under fresh `staged_view_epoch = next_view_epoch++, staged_frame_seq = 1`.
    - Runs with **zero `update()`, zero `view()`, zero layout, zero measurement, guaranteed non-trapping**, consuming `0` async completions.
  - On `am_app_commit`, only `tree_active ^= 1` flips and the renumbered snapshot + bindings + rebased text revisions become authoritative atomically alongside `committed_view_epoch`. Recovery flag clears and mismatch damping `(last_mismatch_epoch, last_mismatch_seq)` records ONLY upon successful `commit` so failed recovery attempts stay retryable.
  - **Viewport / display-scale / font-scale change during recovery (Explicit Compatibility Boundary)**: the host retains the latest `pending_viewport` (`EV_VIEWPORT`, including `host_display_scale_q4` and `host_measure_env_gen`) separately from transient UI node events.
    - Zero-layout direct snapshot recovery applies strictly when the committed snapshot matches `host_measure_env_gen` AND its windows remain scale-compatible with the live host (`W * host_display_scale_q4 <= 2097152 * 256` for every `LAZY_LIST`, with the recovery surface sized at the live `host_display_scale_q4`).
      - Any pure viewport-size difference is immediately resolved on the very next `am_app_step` via the retained `EV_VIEWPORT`.
    - If a live display-scale or font-scale change bumped `host_measure_env_gen` or made a committed window exceed `2,097,152 px` at `host_display_scale_q4`, the host does **NOT** mount the incompatible old snapshot.
      - Instead it submits the retained `EV_VIEWPORT(host_display_scale_q4, ..., host_measure_env_gen)` directly with `AM_EV_FLAG_REQUEST_RESET` (**which takes explicit precedence over direct snapshot recovery even when the batch header carries a mismatched epoch/frame**, while still suppressing stale UI node events).
      - Core then invalidates its text cache and recomputes a valid `FULL_RESET` matching `host_measure_env_gen` and `host_display_scale_q4` cleanly.
- **Bootstrap, Normal Step, In-Sync `AM_EV_FLAG_REQUEST_RESET` & Universal `FULL_RESET` Rules**:
  - Every `FULL_RESET` (bootstrap, normal promotion, rollover, hot reload, AND snapshot recovery) allocates a fresh never-reused `staged_view_epoch = next_view_epoch++`, sets `staged_frame_seq = 1`, and restarts node IDs at `1`.
    - **Rebases every `LAZY_LIST`'s `scroll_gen = 0`** (snapshot recovery rebases `scroll_gen = 0` in `tree_snapshot[1 - tree_active]` identically) and **deterministically rebases every `TEXT_FIELD`'s `PROP_TEXT_REV = 1` (`last_core_rev = 1, last_host_rev = 0`)**.
  - Normal incremental steps keep `staged_view_epoch = committed_view_epoch` and advance `staged_frame_seq = committed_frame_seq + 1` (promoting automatically to `FULL_RESET` on `frame_seq >= 0xFFFFFF00` or oversized incremental diff).
  - When an in-sync `AMEV` batch sets `AM_EV_FLAG_REQUEST_RESET`:
    - If `event_count == 0` and a committed tree already exists (e.g., `pending_rollover_reset`), core executes the guaranteed non-trapping snapshot-recovery `FULL_RESET` path.
    - If `event_count > 0` (e.g., `EV_VIEWPORT`) or no committed tree exists yet, core runs admitted events and emits a recomputed `FULL_RESET`.
- **Hot Reload**:
  - `am_app_hot_reload` (and JNI `nativeHotReload`) accepts an optional `pending_viewport` (`EV_VIEWPORT` payload when present, or empty when unchanged).
  - After verifying the new `AMBC` bytecode and migrating `State`, if `pending_viewport` was supplied, core applies it (updating `staged_measure_env_gen`, `display_scale_q4`, and viewport geometry and flushing the text cache when `measure_env_gen` changed) BEFORE executing the new code's `view()` and layout.
    - Allows a fixed hot-reload bundle to recover directly even when old app code entered a Priority (1) deterministic environment-reset error state.
  - Hot reload stages new code + migrated state + `FULL_RESET` (`staged_view_epoch = next_view_epoch++, staged_code_epoch = committed_code_epoch + 1, staged_frame_seq = 1`, bound to the active/updated `turn_measure_env_gen`).
    - Runs through the exact same Pass 1/Pass 2 -> `commit` path (aborting cleanly with `AM_ABORT_VALIDATION` if `host_measure_env_gen` advances again mid-reload).
- **Commit (`am_app_commit(app, token)`)**:
  - Strictly **O(1), allocation-free, and non-failing** for valid `PATCH_PENDING(token)`; flips `tree_active ^= 1` **iff `tree_changed_this_turn`** (`false` on 0-op `AM_EV_FLAG_QUARANTINE_ASYNC`, preserving `tree_snapshot[tree_active]`, `committed_view_epoch`, `committed_frame_seq`, and `committed_measure_env_gen` untouched).
  - Flips `state_active ^= 1` **iff `state_changed_this_turn`**, flips `old_active ^= 1` **iff `compacted_this_turn`** (which guarantees `state_changed_this_turn == true`), publishes staged code/epochs/pending-async-set, sets `turn_state = IDLE`, and sets `unacked_effects = (effect_count > 0)`.
- **Abort (`am_app_abort(app, token, reason)`)**:
  - Valid from BOTH `MEASURE_PENDING` and `PATCH_PENDING`. `AM_ABORT_VALIDATION` (Pass 1, 0 native mutations) restores `old_used_watermark` and leaves committed state/tree/epochs/pending-async-set unchanged.
  - `AM_ABORT_HOST_RESET` (Pass 2, host invalidated & cleared views) restores `old_used_watermark` and sets `force_full_reset = true` for direct snapshot recovery (which allocates a fresh `next_view_epoch++`).
- **Separated Host Sync, Capture-Time UI Provenance, Presentation Pop Reconciliation & Token-Bound Async Receipts**:
  - **Host Sync Divergence** (`AMEV.view_epoch != committed_view_epoch || AMEV.last_applied_frame_seq != committed_frame_seq`):
    - Drops all stale UI node events from the diverged batch; if the batch carries a validated `EV_VIEWPORT` with `AM_EV_FLAG_REQUEST_RESET`, core takes the viewport-reset precedence path (recomputing `FULL_RESET` at the new scale/geometry).
    - Otherwise triggers direct snapshot recovery (damped on committed `(mismatch_epoch, mismatch_seq)`).
  - **UI Node Events (`EV_TAP`, `EV_LONG_PRESS`, `EV_TOGGLE`, `EV_SCROLL`, `EV_TEXT_CHANGE`, `EV_NAV_POP`)**:
    - Every platform callback registration per `(node_id, ev_kind)` mints a strictly monotonic, never-reused session-wide **`uint64_t bind_incarnation`** (`++host_bind_incarnation`) and stores it in **`live_node.active_bind_incarnation[ev_kind]`**.
      - Keyed per `(node_id, ev_kind)` so simultaneous handlers such as tap + long-press on the same node never invalidate each other.
    - Binds its immutable originating `(origin_view_epoch, node_id, ev_kind, handler_id, bind_incarnation)` **at view creation / `OP_BIND_EVENT` registration time**.
    - Callbacks never read mutable globals when firing, so even a delayed OS callback from a retired view after `FULL_RESET` OR an `A -> B -> A` handler rebind on the same `(node_id, ev_kind)` carries its original `origin_view_epoch` and superseded `bind_incarnation`, and is rejected before mutating any durable state.
    - Every queued transient UI event retains its captured `bind_incarnation` (plus `origin_scroll_gen` for `EV_SCROLL`). **At every host drain tick (including retries after aborts)** before serializing into `AMEV`:
      - Revalidate `ev.origin_view_epoch == host_committed_view_epoch`, `ev.node_id` is still live, **`ev.bind_incarnation == live_node.active_bind_incarnation[ev.kind]`**, `ev.handler_id == current_committed_handler_id(node_id, ev.kind)` (for handler-bound events), and `ev.origin_scroll_gen == host_scroll_gen` (for `EV_SCROLL`).
    - For `EV_NAV_POP`, also verify **`ev.host_resulting_depth + len(ev.captured_popped_entries) <= len(committed_active_present_stack)` AND `committed_active_present_stack[ev.host_resulting_depth .. ev.host_resulting_depth + len(ev.captured_popped_entries) - 1] == ev.captured_popped_entries`**.
      - Matches the exact removed entry sub-slice so chained swipes `[A,B,C]->[A,B]->[A]` BOTH stay valid before commit while already-satisfied truncations like `disp == cand == [A,B]` are dropped cleanly; drops any queued event superseded by an `A -> B -> A` rebind, scroll-gen advance, or committed stack truncation.
    - At every `FULL_RESET` commit, the host flushes all queued transient UI events with `origin_view_epoch < new_committed_view_epoch` (preserving async completions and durable `uncommitted_text_edits`/`pending_logical_scroll` state).
    - Core additionally verifies `ev.origin_view_epoch == committed_view_epoch` AND `(target_node_id, ev_kind) -> handler_id` matches the **committed** tree before invoking `update()`.
      - For `EV_SCROLL` targeting a committed `LAZY_LIST` or `SCROLL_VIEW`, core still updates the container's engine-managed scroll offset/window even when `handler_id == 0`, invoking `update()` only if a matching nonzero `handler_id` is bound.
  - **Presentation Admission, Lifecycle Deferral & Navigation Pop Reconciliation**:
    - **Admission gate, genuinely synchronous containment & pre-commit freshness boundary for ALL presentation-bearing patches (normal, reload, and recovery)**:
      - Before entering Pass 2 on any patch containing `OP_PRESENT_STACK`, check `can_commit_presentations()` (e.g., Android `!isStateSaved()`, iOS host container attached and not mid-external-transition).
        - If `false`, do **NOT** start Pass 2 and do **NOT** commit: abort cleanly with `AM_ABORT_VALIDATION` (0 native mutations, committed state intact), set `present_deferred = true`, and re-trigger the turn (or recovery) once lifecycle resumes (`onResumeFragments` / host container ready).
      - When `can_commit_presentations() == true`, Pass 2 executes **strictly synchronously on the owner UI thread without yielding to the RunLoop/Looper** using genuinely synchronous platform containment:
        - Android: `FragmentManager.commitNow()` / synchronous presentation overlay container.
        - iOS: UIKit child-`UIViewController` containment (`addChildViewController:`/`addSubview:`/`didMoveToParentViewController:` with `accessibilityViewIsModal = YES` for `NAV`/`SHEET`/`ALERT` overlays).
          - Avoids async `presentViewController:` whose completion is not guaranteed at method return (animated modal/nav transitions are deferred to §9).
      - Non-host text mutations are blocked at the native input boundary (`shouldChange` / `InputFilter`) for the entire duration of `apply_in_progress`.
      - **Final commit-boundary freshness & contamination revalidation**: immediately BEFORE calling `am_app_commit(token)` (after Pass 2 view and synchronous presentation containment complete), re-verify `!apply_contaminated`, `envelope.measure_env_gen == host_measure_env_gen`, and live-scale scroll-surface compatibility.
      - If a reentrant filter-bypassing text mutation contaminated Pass 2 or `host_measure_env_gen` / live display scale changed synchronously during Pass 2, do **NOT** commit:
        - Invalidate/clear native views, discard staged Pass 2 scroll outcomes, call `am_app_abort(token, AM_ABORT_HOST_RESET)`, and immediately retry (via Drain Priority (1) `EV_VIEWPORT` + `AM_EV_FLAG_REQUEST_RESET` if environment changed, or snapshot recovery otherwise).
        - A patch counts as applied ONLY once synchronous presentation containment and commit-boundary revalidation all succeed (falling back to `AM_ABORT_HOST_RESET` if the OS throws mid-apply).
    - **Native Navigation Pop Reconciliation (Pass 2 & Post-Turn Shared Supersession)**:
      - Hosts intercept back actions as requests whenever supported (Android `OnBackPressedCallback` / iOS back button) without mutating the stack first. When an OS interactive back-swipe completes on the host before `EV_NAV_POP` runs (including a second swipe queued while an earlier turn is in `MEASURE_PENDING`):
      - **(a) Pass 2 supersession**: if a candidate `OP_PRESENT_STACK` (`cand`) arrives on a non-`FULL_RESET` frame while a newer valid queued `EV_NAV_POP` (matching `view_epoch` and `active_bind_incarnation`, surviving under candidate binding) is waiting, suppress visual reinstallation of the already-popped suffix **ONLY iff ALL THREE hold**:
        - (i) `cand` is an ordered `(screen_id, root_node_id, pres_kind)` prefix of the **pre-turn committed `active_present_stack`** (guaranteeing ZERO new or replaced screens were pushed, so e.g. `[A, B, D]` is NEVER suppressed when pre-turn committed was `[A, B, C]`).
        - (ii) The host's currently displayed stack (`disp`) is a strict ordered prefix of `cand` (e.g., `pre_committed = [A, B, C]`, `cand = [A, B]`, `disp = [A]`).
        - (iii) The remaining valid queued `EV_NAV_POP`(s) match their exact removed entry sub-slices inside `cand`: `ev.host_resulting_depth + len(ev.captured_popped_entries) <= len(cand)` and `cand[ev.host_resulting_depth .. ev.host_resulting_depth + len(ev.captured_popped_entries) - 1] == ev.captured_popped_entries`.
          - The latest queued pop must reach `host_resulting_depth == len(disp) < len(cand)`.
        - When all three hold, Pass 2 applies all view/prop/destroy mutations cleanly (keeping `B`'s view tree ready in the shadow/view registry) without visually reinstalling `B`, commits `active_present_stack = cand`, and immediately drains any remaining valid queued `EV_NAV_POP`.
        - Whenever `cand` introduces ANY new or replaced entry not in `pre_committed` (e.g. `[A, B, D]` or pushing an alert `[A, B, Alert]`), Pass 2 **ALWAYS applies `cand` directly**.
          - Prepares any replacement nav-pop listener with `next_nav_incarnation = ++host_bind_incarnation` during Pass 2 BEFORE `am_app_commit` (zero fallible post-commit rebind).
          - On `am_app_commit`, infallibly in-memory publish `active_bind_incarnation[EV_NAV_POP] = next_nav_incarnation` and drop all pre-push queued `EV_NAV_POP`s so a stale pop captured before `D` was pushed can NEVER dismiss `D`.
      - **Unconditional post-commit & drain-time pop prune**: on EVERY `am_app_commit` (including non-push truncations where `disp == cand`, e.g., `[A, B, C] -> [A, B]`) AND at every drain tick, drop any queued `EV_NAV_POP` failing:
        - `ev.host_resulting_depth + len(ev.captured_popped_entries) <= len(active_present_stack)` OR `active_present_stack[ev.host_resulting_depth .. ev.host_resulting_depth + len(ev.captured_popped_entries) - 1] == ev.captured_popped_entries`.
        - Drops already-satisfied pops when `[A, B, C] -> [A, B]` while preserving a chained second swipe `(depth=1, entries=[B])` cleanly both before and after `[A, B]` commits.
      - **(b) Post-turn repair**: after every turn (commit or abort) **ONLY when no newer valid queued `EV_NAV_POP` remains pending to drain** (honoring the exact same supersession rule as §4.2 Step 3):
        - Compare the live displayed presentation stack against the committed `active_present_stack` by **ordered `(screen_id, root_node_id, pres_kind)` identity** (not depth alone; restoring `B` cleanly if the second pop was rejected or trapped).
        - While native repair is in-flight or deferred (`!can_commit_presentations()`), set `present_repair_pending = true` and defer starting any new `am_app_step` (queuing incoming events) until repair completes.
        - If native repair fails irreconcilably, reset native views and enter `am_app_emit_recovery_reset` (gated by `can_commit_presentations()`) to rebuild cleanly from the committed snapshot.
  - **Async Completions (`EV_TIMER`, `EV_EFFECT_RESULT`)**:
    - **256-slot dispatch-reserved completion table**: total live outstanding async operations are hard-capped at `<= 256` (`AM_ERR_EFFECT_CAP` on emission overflow); the host maintains a 256-slot table (`FREE -> OPEN -> READY -> FREE`) holding at most 1 slot per live `(instance_gen, code_epoch, kind, id)`.
    - **Per-operation & per-instance non-reuse freshness**:
      - The host mints a strictly monotonic, never-reused `uint64_t host_active_instance_gen` on every `AmApp` creation or clean restart.
      - Core allocates strictly monotonic `u32` `timer_id` / `effect_id` starting at `1` within each `code_epoch` (**never reused within a `code_epoch`**; checked exhaustion at `0xFFFFFF00` fails closed with `AM_ERR_EFFECT_CAP`).
        - Neither a late duplicate completion nor a delayed callback from a destroyed pre-restart `AmApp` instance (whose replacement starts at `code_epoch = 1`) can EVER collide with a live operation.
    - **Dispatch-time reservation & failure completion**: when the host dispatches an emitted `AMEF` operation, it reserves its slot in `OPEN` state under the queue mutex **at dispatch time**.
      - If host policy denies the operation OR synchronous platform startup fails before registering a callback, immediately transition that `OPEN` slot `OPEN -> READY` under the queue mutex as an explicit terminal failure.
      - Delivers `EV_EFFECT_RESULT(id, status=AM_ERR_POLICY_DENIED / AM_ERR_DISPATCH_FAILED)` through normal receipt retirement for effects, or retires via `AM_EV_FLAG_QUARANTINE_ASYNC` without firing a bogus timer tick for failed timers, so neither core's nor host's 256-slot capacity can EVER leak.
    - **Single-fill atomic enqueue & payload cap**:
      - Every async callback captures `(instance_gen, code_epoch, kind, id)` and, under that same queue mutex (or strictly serialized on the single owner UI thread), validates `(cb.instance_gen == host_active_instance_gen && cb.code_epoch == host_active_code_epoch)` **AND looks up the exact matching `OPEN` (unfilled) slot for `(kind, id)`**.
      - Validates any result payload is valid UTF-8 with `byte_len <= 65535`: converts any invalid-UTF-8 or `> 65535`-byte payload BEFORE publishing `READY` into a guaranteed-encodable bounded terminal error `EV_EFFECT_RESULT(id, status=AM_ERR_PAYLOAD_TOO_LARGE, "")` so an unencodable callback payload can NEVER strand a slot.
      - Transitions the slot atomically `OPEN -> READY`: callbacks NEVER allocate a new slot, so any late same-epoch duplicate after retirement, or any racing old-instance/old-epoch callback after purge/restart, finds no `OPEN` slot and is dropped with ZERO slot allocation.
    - **Epoch purge & token-bound receipts**: hot-reload `host_active_code_epoch` updates and clean-restart `host_active_instance_gen` increments close and free all prior-epoch/prior-instance slots under the same queue mutex.
      - Core stages removal of every eligible consumed `(kind, id)` during `am_app_step` and returns the exact typed token-bound receipt `consumed_async[(kind, id)]` inside `AmPatchEnvelope` (returned by `step`, resumed `provideMeasures`, or `AM_EV_FLAG_QUARANTINE_ASYNC`).
      - Upon `am_app_commit(token) == AM_OK`, the host closes and frees (`READY -> FREE` under the queue mutex) **strictly** the `(kind, id)` slots in that token's `consumed_async[]` receipt.
        - Zero extra allocation or JNI call on commit, zero ambiguity between `EV_TIMER` and `EV_EFFECT_RESULT` IDs, permanently preventing late duplicates from re-entering the table.
      - On `abort` or recovery, all `READY` completions remain queued and retry cleanly on the next in-sync `am_app_step`. Valid same-`(instance_gen, code_epoch)` completions process normally across unrelated frame commits and Pass 2 recovery resets.
- **Lifetime, Exclusive Admission & Adapter-Level Pass 2 Guard**:
  - **Raw C API (`AmApp *`)**: Requires externally synchronized owner-thread lifetime. Within a valid lifetime, `owner_tid` + atomic `busy` rejects wrong-thread (`AM_ERR_WRONG_THREAD`) and re-entrant (`AM_ERR_BUSY`) calls in both release and debug builds.
  - **Stable Handle Adapters (`AmJniSlot[64]` on Android & `AmHandleRegistry[64]` on iOS)**:
    - Pin lifetime under a static mutex via generation-checked opaque handles BEFORE dereferencing `AmApp *`.
    - Hold an adapter-level **`apply_in_progress` transaction guard across the entire apply-commit lifecycle**: Pass 2 through `am_app_commit`/`am_app_abort`, post-commit scroll-outcome publication, Phases A/B/C, and any Phase C recovery bookkeeping (without holding the mutex across host callbacks).
    - If a synchronous UIKit/Android callback invokes `destroy` during Pass 2 OR during Phase C, `destroy` sets `deferred_destroy = true` and defers teardown until the guarded transaction exits.
      - Cancels any remaining queued Phase C native writes immediately once `deferred_destroy == true`, queues/suppresses re-entrant callbacks cleanly, and never tears down live views mid-setter.
- **Controlled `TEXT_FIELD` First-Write, Odd/Even Revision, Core Admission & Atomic Acceptance Rule**:
  - Newly mounted `TEXT_FIELD` initializes `max_seen_rev = 0` (`uint32_t`) on host and `committed_last_host_rev = 0` per mounted `node_id` in core.
  - **Core `EV_TEXT_CHANGE` admission gate (blocks stale/duplicate revisions within a mounted lifetime)**:
    - During a batch, core initializes `staged_last_host_rev = committed_last_host_rev` per mounted `TEXT_FIELD` `node_id` (reset to `0` on any remount/new `node_id`).
    - Admits an `EV_TEXT_CHANGE(rev, text)` **iff `rev > 0`, `(rev & 1) == 0` (even), AND `rev > staged_last_host_rev`** (setting `staged_last_host_rev = rev`, published to `committed_last_host_rev` on `am_app_commit` and discarded on `abort`; stale or duplicate revisions are discarded cleanly before invoking `update()`).
  - Core allocates strictly positive **odd** programmatic revisions (`next_core_rev = (max(last_host_rev, last_core_rev) + 1) | 1`, starting at `1` on first mount so `1 > 0` always applies on a fresh field; rollover checked before `0xFFFFFF00` forces `FULL_RESET`, resetting `max_seen_rev = 0` on fresh mount).
  - **Atomic `(PROP_TEXT, PROP_TEXT_REV)` emission**:
    - Emitted on every text-changing operation on a `TEXT_FIELD` (`OP_UNSET_PROP(PROP_TEXT)` is forbidden in Pass 1): initial mount, programmatic update, clearing to `""`.
    - Also emitted **whenever a turn consumes `EV_TEXT_CHANGE(rev, submitted_text)` and the resulting `view(new_state)` text differs from `submitted_text`, even when it equals the previous committed tree's text** (e.g., when `update` rejects or normalizes invalid input). Exact host acceptance rule:
    - `incoming_rev < max_seen_rev`: **REJECT/IGNORE** (stale programmatic write; never overwrites newer edit).
    - `incoming_rev == max_seen_rev`: **NO-OP** (echo of applied revision; preserves cursor/selection).
    - `incoming_rev > max_seen_rev`: set `max_seen_rev = incoming_rev`:
      - **Unconfirmed local edit guard**: if `!is_hot_reload` (using the pre-Pass-2 latched `is_hot_reload`) AND `uncommitted_text_edits[field_id]` holds a local edit NOT confirmed by this turn's `AmPatchEnvelope.committed_text_revs`, do **NOT** overwrite the native widget's local text.
        - The programmatic write did not observe the newer local edit, which remains active and will execute on the next turn (`max_seen_rev` still advances monotonically).
        - On `is_hot_reload`, Pass 2 ignores old-code uncommitted edits so the new code's `PROP_TEXT` mounts cleanly while leaving `uncommitted_text_edits` untouched until commit succeeds.
      - **Byte-identical fast skip**: otherwise (no unconfirmed local edit exists, or `is_hot_reload`), **if the native widget's live UTF-8 text already equals `incoming_text` byte-for-byte**, do **NOT** call the native text setter or schedule a deferred write (preserving caret position and active IME composition on accepted keystrokes).
      - **Unbound vs bound IME handling**: if the widget's post-patch binding is unbound (`handler_id == 0`), cancel any active IME composition and apply `incoming_text` synchronously (clearing `pending_text`, never deferring behind a read-only lock).
        - Else if no IME composition is active, apply text directly (never emitting `EV_TEXT_CHANGE`); if IME composition is active on a bound widget, store `pending_text(text, incoming_rev)`.
      - **Unbind-in-Pass-2 sync restore**: whenever `OP_BIND_EVENT(EV_TEXT_CHANGE, 0)` unbinds a `TEXT_FIELD` in Pass 2 (even without a new `PROP_TEXT` or `uncommitted_text_edits` entry), cancel any active IME composition, clear `pending_text`, and apply the native read-only lock.
        - Restore the **candidate shadow tree's `PROP_TEXT`** synchronously (reflecting any `OP_SET_PROP_STR(PROP_TEXT)` emitted in Step 5a of this patch, never overwriting it with the stale pre-patch committed value).
      - **Composition end**: at `compositionEnd`, apply `pending_text` ONLY if `pending_text.rev == max_seen_rev`, no unconfirmed local edit exists for `field_id`, and live text differs from `pending_text.text`.
  - **Unified Uncommitted Text-Edit Retention, UTF-8 Cap & Remount Rebinding (Normal Edits, Incremental Remounts & `FULL_RESET`)**:
    - **Pre-mutation native input gate (`apply_in_progress`, unbound read-only & `<= 65535`-byte UTF-8 cap) + separated bypass-repair & synchronous provenance-first acceptance**:
      - Whenever a `TEXT_FIELD` is unbound (`current_committed_handler_id == 0`), both hosts mark the native widget non-editable (`editable = NO` / `userInteractionEnabled` read-only input lock on iOS; `keyListener = null` / non-editable on Android).
      - Install a pre-mutation native input gate on every `TEXT_FIELD` (`textField:shouldChangeCharactersInRange:replacementString:` / `textView:shouldChangeTextInRange:replacementText:` on iOS; `InputFilter` on Android).
        - **Rejects non-host edits BEFORE native widget mutation** whenever (a) `apply_in_progress == true`, (b) `current_committed_handler_id == 0` (unbound/read-only field), OR (c) the candidate resulting UTF-8 byte length exceeds `65535` bytes.
      - On both iOS (`UIControlEventEditingChanged` / `textViewDidChange`) and Android (`TextWatcher.afterTextChanged`), post-change callbacks execute **synchronously on the single owner UI thread** (suppressed during host programmatic writes) with **live-widget bypass repair strictly separated from event admission**:
      - **Step 1 (Stale-widget provenance drop)**: Verify `cb.origin_view_epoch == host_committed_view_epoch` (or `staged_view_epoch` when `apply_in_progress` is mutating a live widget) and `cb.node_id` is STILL the currently mounted live widget for `field_id`.
        - If the callback came from a retired/destroyed/replaced widget, drop immediately with ZERO durable-state mutation and ZERO live-widget touch.
      - **Step 2 (Guarded-apply & unbound bypass repair, NEVER admitting an event)**:
        - (i) If `apply_in_progress == true` (synchronous OS/IME mutation bypassed the pre-mutation filter on a live widget during apply): NEVER admit an event or mutate durable tables; set `apply_contaminated = true`.
          - Forces the pre-commit check in Pass 2 to abort cleanly with `AM_ABORT_HOST_RESET` (or if already in Phase C post-commit, triggers Phase C's view-invalidation + snapshot recovery reset).
        - (ii) Else if `current_committed_handler_id == 0` (OS/IME mutation bypassed the read-only lock on a live unbound field outside apply): NEVER admit an event or mutate durable tables.
          - Immediately restore the field's committed `PROP_TEXT` synchronously into the live native widget (with callbacks suppressed; if the restore setter throws, invalidate native views and schedule snapshot recovery).
      - **Step 3 (Binding incarnation gate & atomic bound-edit acceptance)**:
        - Verify `cb.bind_incarnation == live_node.active_bind_incarnation[EV_TEXT_CHANGE]` (non-reused session-monotonic `u64` incremented per `(node_id, ev_kind)` on EVERY `OP_BIND_EVENT` rebind, eliminating `A -> B -> A` ABA collisions).
        - Also verify `cb.handler_id == current_committed_handler_id && cb.handler_id != 0` (dropping any delayed pre-rebind callback with ZERO state mutation).
        - Immediately upon passing Step 3 in the same atomic UI-thread step, read the **native widget's current live UTF-8 text** (never a stale queued snapshot).
        - If an IME/autocorrect commit bypassed the pre-mutation filter and produced `utf8_byte_len > 65535`, compute the valid UTF-8 codepoint-boundary truncated string `<= 65535` bytes (or revert to the field's last accepted/committed text).
          - **Synchronously write that exact bounded string back into the native widget** (callbacks suppressed; snapshot recovery if the setter throws) BEFORE accepting it.
        - Skip enqueue if the restored string already equals the field's last accepted/committed text; for every accepted edit, clear `pending_text` and write `uncommitted_text_edits[field_id]` directly below.
    - Every accepted user edit clears `pending_text` and computes `next_rev = (max_seen_rev + 2) & ~1u`:
      - If `next_rev < 0xFFFFFF00`: set `max_seen_rev = next_rev` and write `uncommitted_text_edits[field_id] = (text, next_rev, node_id, needs_send=true)` (keyed by each `TEXT_FIELD`'s unique Pass-1-verified `PROP_FIELD_ID`).
        - Supersedes any older entry or pending replay and keeps the new entry **drain-eligible** until Phase A confirms `(field_id, next_rev)`.
      - If `next_rev >= 0xFFFFFF00` (host revision rollover): write `uncommitted_text_edits[field_id] = (text, 0, node_id, needs_send=false)` (no overflowing revision emitted) and set durable **`pending_rollover_reset = true`**.
        - Retried on every host drain tick by sending `AM_EV_FLAG_REQUEST_RESET`, cleared ONLY when a `FULL_RESET` commits, after which Phase B assigns `replay_rev = 2, needs_send = true`.
    - **Durable drain priority & strict infallible-metadata-then-native-write commit ordering (`FULL_RESET` OR incremental `node_id` remount)**:
      - The `uncommitted_text_edits` table IS the sole durable, retryable source for ALL accepted text edits (normal edits, superseded replays, rollover resets via `pending_rollover_reset`, and remount replays alike), paired with durable `pending_logical_scroll` (§4.2). On every host drain tick, apply strict 3-level priority:
      - **Priority (1): Environment-change viewport reset**: if `pending_viewport` carries a changed `host_measure_env_gen` or scale-incompatible `host_display_scale_q4`, emit `EV_VIEWPORT` with `AM_EV_FLAG_REQUEST_RESET` first (intentionally deferring `needs_send` text edits and `pending_logical_scroll` until the reset commits cleanly).
        - **Deterministic-failure escape & release-safe recovery (all attempts run at live `host_measure_env_gen`)**: if this environment-reset turn fails with ANY deterministic core error (e.g., `AM_ERR_OVERFLOW` on an oversized ordinary `SCROLL_VIEW` or `AM_ERR_VIEWPORT_ROWS` at the new scale):
        - (i) If ANY eligible UI/durable corrective inputs exist while the host is in-sync with committed state (queued UI events, eligible `uncommitted_text_edits` with `needs_send == true`, and active `pending_logical_scroll`, packed up to `1 MiB` with Priority (3)'s provenance tagging and receipt retirement):
          - First attempt ONE live-environment corrective batch pairing `EV_VIEWPORT` + `AM_EV_FLAG_REQUEST_RESET` with those **UI/durable inputs ONLY** (excluding retained async completions, which stay queued for Priority (3) isolation once the viewport commits).
          - Ensures a poison timer/effect can NEVER block multi-edit UI recovery and zero stale-environment probes are ever needed.
        - (ii) If that fails deterministically (or no UI/durable inputs exist, e.g., when a retained async completion itself repairs the layout, or one UI input poisoned the batch), attempt at live `host_measure_env_gen` one combined UI + retained async batch (`<= 1 MiB`).
          - If that also fails, try individual queued/durable/async entries paired with `EV_VIEWPORT` + `AM_EV_FLAG_REQUEST_RESET`.
        - (iii) If recovery still fails deterministically (including when simultaneous multi-field corrections exceed the `1 MiB` single-batch `AMEV` cap, or no corrective input exists), halt automatic Priority (1) retries immediately and enter a **recoverable host error state** (`onCoreError(err_code)` / native fallback):
          - Path 1: re-attempt `pending_viewport` upon a new viewport/scale change, new external/user input (including a new text edit or scroll), or dev hot reload.
          - Path 2: host-triggered **clean instance restart**, atomically incrementing `host_active_instance_gen` and purging/closing the destroyed instance's async queue under the queue mutex BEFORE creating the fresh `AmApp` from `init()`.
            - Bootstraps the fresh instance with live `pending_viewport` at `host_measure_env_gen` and `host_display_scale_q4`, clearing durable host tables cleanly.
      - **Priority (2): Rollover snapshot reset**: else if `pending_rollover_reset == true`, emit **strictly an empty (`event_count == 0`) `AMEV` batch with `AM_EV_FLAG_REQUEST_RESET`**.
        - Never bundles `pending_viewport`, so core executes the guaranteed non-trapping direct snapshot-recovery `FULL_RESET` path and can NEVER stall on a failing viewport resize.
        - Intentionally defers `pending_viewport`, other fields' `needs_send` entries, and `pending_logical_scroll` until the `FULL_RESET` commits and Phase B / §4.2 rebinds them cleanly.
      - **Priority (3): Normal combined drain**: else serialize compatible `pending_viewport`, queued UI events, active `uncommitted_text_edits` (`needs_send == true`, targeting `(node_id, committed_handler_id, committed_view_epoch)`), active `pending_logical_scroll` `EV_SCROLL` records (§4.2), and retained async completions (`<= 1 MiB` batches).
        - Automatically retries any transient abort without requiring another keystroke or scroll gesture.
        - If a compatible `pending_viewport` resize in Priority (3) deterministically traps even after running alongside queued corrective inputs, halt automatic retries of that failing `pending_viewport` into the recoverable host error state until a newer viewport/input/reload arrives.
      - Upon `am_app_commit(token) == AM_OK`, the host executes three strictly ordered phases (all infallible in-memory metadata transitions BEFORE any fallible native widget setter) before resuming platform callbacks:
      1. **Phase A (Infallible in-memory retirement BEFORE remapping)**:
         - If the pre-Pass-2 latched **`is_hot_reload == true`**, clear all old-code `uncommitted_text_edits` and `pending_rollover_reset = false` cleanly (new code's `PROP_TEXT` was already mounted in Pass 2; skip Phase B/C).
         - Otherwise, for each `(field_id, confirmed_rev)` in `AmPatchEnvelope.committed_text_revs`, retire `uncommitted_text_edits[field_id]` **iff** its current pre-remap stored `rev == confirmed_rev` (so a receipt for an older edit `(F, 2)` NEVER retires a newer edit `(F, 4)` entered during measurement suspension).
         - Discard entries whose `field_id` is absent from the newly committed tree OR whose `EV_TEXT_CHANGE` binding was unbound (`handler_id == 0`, queuing `(node_id, committed_text, force_cancel_ime=true)` into `post_commit_native_writes[]` if the widget still exists in the committed tree).
      2. **Phase B (Infallible in-memory remount/rebind promotion BEFORE any native write)**:
         - Clear `pending_rollover_reset = false` iff `is_full_reset == true`.
         - For **every** surviving bound (`handler_id != 0`) entry remaining in `uncommitted_text_edits` whenever **`is_full_reset == true` OR `new_node_id != entry.node_id` OR `new_handler_id != entry.handler_id`**:
           - Explicitly covers every `FULL_RESET` even when pre-order ID restart assigns the identical numeric `node_id` and `handler_id`; compute `replay_rev = (max_seen_rev + 2) & ~1u` (`2` after any `FULL_RESET` or incremental remount, or next even rev on handler-only rebind).
           - If `replay_rev >= 0xFFFFFF00` (handler-only rebind at rollover threshold), keep `(entry.text, 0, new_node_id, needs_send=false)` and set `pending_rollover_reset = true` without advancing `max_seen_rev`.
           - Otherwise set `max_seen_rev = replay_rev` and **immediately update `uncommitted_text_edits[field_id] = (entry.text, replay_rev, new_node_id, needs_send=true)` in place** (zero extra queue allocation, making the replay drain-eligible BEFORE any fallible native setter runs).
         - Whenever `is_full_reset || new_node_id != entry.node_id` (freshly mounted widget), append `(new_node_id, entry.text, force_cancel_ime=false)` to `post_commit_native_writes[]`.
      3. **Phase C (Fallible post-commit native text writes & recovery, still inside `apply_in_progress`)**:
         - Executes inside the adapter's `apply_in_progress` / `deferred_destroy` guard. Before each write in `post_commit_native_writes[]`, check `deferred_destroy`: if `true`, cancel remaining Phase C writes immediately and let teardown run cleanly upon exiting `apply_in_progress`.
         - Otherwise execute the native write synchronously without emitting `EV_TEXT_CHANGE` (clearing `pending_text`).
           - When `force_cancel_ime == true` for a newly unbound widget, explicitly finish/cancel active IME composition (`unmarkText`/`resignFirstResponder` on iOS; `InputMethodManager.restartInput`/clearing composing spans on Android) BEFORE writing committed `PROP_TEXT` synchronously (never deferring into `pending_text` behind a read-only lock).
         - Because `am_app_commit` already succeeded and ALL Phase A/B in-memory updates already completed (so every surviving rollover/remount edit is already drain-eligible with `replay_rev` and `needs_send=true`, or has `pending_rollover_reset=true`):
           - If ANY native text setter fails/throws OR `apply_contaminated == true` (from a synchronous filter bypass during Phase C) and `!deferred_destroy`, the host **preserves `uncommitted_text_edits` and `pending_logical_scroll` untouched** and invalidates/clears the native view hierarchy.
           - Schedules clean snapshot recovery (`am_app_emit_recovery_reset`, or Drain Priority (1)/(2) if active) on the next tick before exiting `apply_in_progress` so the remount restores and replays every edit cleanly.
         - **Fault-injection tested**: `FULL_RESET` identical-ID remount replay, incremental remount/handler-rebind replay, delayed retired-callback and `A -> B -> A` queued-event rejection, rollover reset repeatedly deferred by `!can_commit_presentations()`.
           - Also covers Phase C post-commit setter failure and `deferred_destroy` inside Phase C, `apply_in_progress` and unbound-field filter bypass repair, unbind-during-active-IME synchronous cancel+restore, and superseding-edit first-submission failure without another keystroke.

---

## 5. Frozen Native Host Adapters & Hot-Reload Security (`ext/touch/`)

### 5.1 iOS Host Adapter (`ext/touch/ios/`)
- **`am_ios_reconciler.c`**: Pure C11 two-pass `AMBP v1` validator (including paired `TEXT_FIELD` `(PROP_TEXT, PROP_TEXT_REV)` check) and shadow registry (main root, presentation-stack roots, parent/child pointers, cycles, depth `<= 256`).
  - Includes stable `AmHandleRegistry[64]` with Pass 2 `apply_in_progress` / `deferred_destroy` guard and `AMUIKitOps` vtable dispatcher; executed live on Linux under `-Wall -Wextra -Werror -fsanitize=address,undefined` via `AMUIKitMockRuntime.c`.
- **`AMUIKitHost.h` / `AMUIKitHost.m`** (`-fobjc-arc`): Thin UIKit implementation of `AMUIKitOps` (`#if defined(ALIEN_TOUCH_IOS_SHIM)` takes explicit precedence over `#elif defined(__APPLE__)`).
  - Cross-compiled on Linux with `clang --target=arm64-apple-ios17.0 -DALIEN_TOUCH_IOS_SHIM -fobjc-arc -c` to `Mach-O 64-bit arm64` `.o` (**shim-compiled, not Apple SDK-linked**).
- **`Package.swift` + `AppDelegate.m`**: Unverified scaffold for macOS/Xcode CI.

### 5.2 Android Host Adapter (`ext/touch/android/`)
- **`am_jni_bridge.c` (12 JNI Methods, Zero `GetPrimitiveArrayCritical`, Non-Blurring Commit + Effect Ack)**:
  - **Methods (core & reload)**: `nativeCreate`, `nativeLoadBytecode`, `nativeRegisterAot`, `nativeHotReload` (omitted in `-DALIEN_TOUCH_RELEASE`), `nativeStep`, `nativeProvideMeasures`, `nativeEmitRecoveryReset`, `nativeAbort`, `nativeDestroy`.
  - **Methods (commit & effects)**: `nativeCommit` (returns `int` status ONLY: **zero JNI allocation, zero failure ambiguity after host apply**), `nativeReadEffects` (retryable copy of committed frame's `AMEF` bytes), `nativeAckEffects` (acknowledges committed effects, unblocking next `nativeStep`).
  - **Universal staged-response rollback**: if ANY JNI allocation, copy, or envelope-construction failure occurs while returning a staged `MEASURE_PENDING` or `PATCH_PENDING` response from **any** entrypoint (`nativeStep`, `nativeProvideMeasures`, `nativeHotReload`, or `nativeEmitRecoveryReset`):
    - The C bridge calls `am_app_abort(app, token, AM_ABORT_VALIDATION)` BEFORE throwing the Java exception so no pending token is ever stranded.
  - **Safe JNI regions & handle slots**: uses bounded `GetByteArrayRegion` / `NewByteArray` + `SetByteArrayRegion` (checking `jsize`, OOM, `ExceptionCheck()`, `<= 16` local refs, zero cross-thread `JNIEnv*`).
    - Backed by `AmJniSlot[64]` stable generation-checked handles (`jlong = ((uint64_t)gen << 32) | slot_idx`) with exclusive `owner_tid`/`busy` admission and Pass 2 `apply_in_progress`/`deferred_destroy` guard.
  - Cross-compiled to `ELF 64-bit ARM aarch64` PIC `.o` (`clang --target=aarch64-linux-android29 -fPIC -DALIEN_TOUCH_ANDROID_SHIM -c`) AND compiled as Linux `libalien_touch_jni.so` executed live in JVM with `java -Xcheck:jni`.
- **Java Reconciler (`AlienViewReconciler.java`, `AlienTouchHost.java`)**:
  - Unsigned-safe LE decoder (`& 0xFF`, `u32` kept in `long`, narrowed only for checked array indices), two-pass shadow validation, and `HeadlessAndroidBackend.java` (live JVM JNI).
  - Includes `AndroidPlatformBackend.java` + `AlienLayoutViewGroup.java` (bounded rebased scroll surface + `onLayout` frame apply; requires `android.jar`, reports `[SKIP]` off-SDK; accompanied by `CMakeLists.txt`).

### 5.3 Dev Hot-Reload Protocol & Release-Build Exclusion (`dev_server.aln` + `am_reload.c`)
- **Compiled out completely in release (`-DALIEN_TOUCH_RELEASE`)**: `am_reload.c`, `am_app_hot_reload`, and JNI `nativeHotReload` are excluded from release builds; release audit verifies compile-time exclusion, exported symbol surface, and absence of any reload path (distinct from SHA-256 used for AMBC integrity).
- **True Mutual HMAC-SHA256 Challenge-Response (Dev Only, `127.0.0.1` Loopback)**:
  - Per-dev-build 32-byte random key (Simulator loopback, `iproxy`, or `adb forward`), 1 connection at a time, 5 s absolute transaction deadline, pre-body `<= 4 MiB` cap.
  - Host sends `nonce_h[16]`. Client sends `(nonce_c[16], reload_seq:u64, ambc_len:u32, client_mac[32], ambc_bytes)` with `client_mac = HMAC(key, "AM-RELOAD-C2H-V1" || nonce_h || nonce_c || reload_seq || ambc_len || sha256(ambc))` (constant-time compare, strict `reload_seq > last_reload_seq`).
  - Host replies with `host_mac = HMAC(key, "AM-RELOAD-H2C-V1" || nonce_h || nonce_c || reload_seq || status)`.
- **Transactional Reload + State Migration**:
  - Serializes committed `State` to `AMST v1` (copying all strings out of retiring AMBC pools), verifies new `AMBC v1` + `cap_mask ⊆ host_policy_mask`, and compares full canonical schema descriptors (using `schema_hash` only as fast reject).
  - Runs direct validated decode or `migrate(amst_val, old_schema_hex)` and stages the first `FULL_RESET` frame (`staged_code_epoch = committed_code_epoch + 1`, `staged_view_epoch = next_view_epoch++`) through the **exact same Pass 1/Pass 2 -> `am_app_commit`** transaction.

---

## 6. Formal Verification (`lib/touch/verify_touch.aln`)

Pure `--caps none` scalar integer kernels (zero floats, zero string ops), checked with both `build/alien --verify-native` and kernel-checked **Lean 4.36.0 (`0 sorry`, `0 sorryAx`)**.

An AST-equality check ties verified helpers to runtime counterparts in `layout.aln`/`reconcile.aln`, and a negative mutation test proves broken guards are rejected:

- **`mob-clamp`**
  - **Discharge Target**: `--verify-native` + Lean 4 (`omega`)
  - **Theorem Statement**: `lo <= hi => lo <= res <= hi` and monotonicity `x <= y => mob-clamp(x,lo,hi) <= mob-clamp(y,lo,hi)`
- **`mob-q4-clamp-size` / `mob-q4-safe-add`**
  - **Discharge Target**: `--verify-native` + Lean 4 (`omega`)
  - **Theorem Statement**: Non-negative sizes (`0 <= w <= 2^29 - 1`), coordinate envelope preservation
- **`mob-flex-avail` & `mob-flex-rem`**
  - **Discharge Target**: `--verify-native` + Lean 4 (`omega`)
  - **Theorem Statement**: Feasibility `pad + gap <= avail`, `free >= 0`, constant bounded `count` (`1..8` case-split): `avail - pad - gap >= 0` and `q * count + r == free /\ 0 <= r < count`
- **`mob-lazy-max-rows` / `mob-lazy-worst-vis` / `mob-lazy-check` / `mob-lazy-first` / `mob-lazy-end`**
  - **Discharge Target**: `--verify-native` (bounded `(display_scale_q4, item_h_q4)` tiers) + Lean 4 (`omega` + general `Int.ediv` theorems for all `display_scale_q4 in [16, 128]`, `item_h_q4 in [16, 65536]`)
  - **Preconditions**: `total in [0, 2^24]`, `viewport_h >= 0`, `overscan in [0, 64]`, `clamped_scroll = mob-clamp(raw_scroll, 0, max(0, total * item_h_q4 - viewport_h))` computed inside the verified helpers, and `vis_first = vis_end = first = end = 0` when `total == 0 || viewport_h == 0`.
  - **Definitions**: `max_rows = min(256, ((2097152 * 256) / display_scale_q4) / item_h_q4)`, `worst_vis_rows = (total == 0 || viewport_h == 0) ? 0 : min(total, ((viewport_h - 1) / item_h_q4) + 2)`.
  - **(a) Guard & offset-independence theorem**: `worst_vis_rows > max_rows => mob-lazy-check(...) = AM_ERR_VIEWPORT_ROWS`, and for ALL `raw_scroll : Int`, `vis_count(clamped_scroll) <= worst_vis_rows`.
  - **(b) Success-branch theorem**: assuming `worst_vis_rows <= max_rows`, proves for ALL `raw_scroll : Int` that `0 <= first <= end <= total`, `end - first <= max_rows <= 256`, and `(end - first) * item_h_q4 * display_scale_q4 <= 2097152 * 256`.
    - Guarantees physical window span `<= 2,097,152 px` (leaving `>= 1,048,576 px` scroll runway on both sides inside the `4,194,304 px` surface), `(total = 0 \/ viewport_h = 0) => first = 0 /\ end = 0`, and `(end - first) * item_h_q4 <= viewport_h + (2 * overscan + 2) * item_h_q4`.
- **`mob-cursor-advance` & `mob-live-node-step`**
  - **Discharge Target**: `--verify-native` + Lean 4 (`omega`)
  - **Theorem Statement**: Accepted record (`op_len >= 1`, `pos + op_len <= total`) implies `pos < pos + op_len <= total`; `CREATE` (+1) / guarded `DESTROY` (-1, `live >= 1`) preserves `live >= 0`

Verification gate asserts all named theorem symbols exist, inspects `#print axioms` (`0 sorry`, `0 sorryAx`), and keeps C11 equivalence explicitly as a differential-fuzzing claim.

---

## 7. Reproducible, Fair Benchmark Plan (`bench/touch/`)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/touch-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/touch-1-light.svg"><img src="assets/bench/touch-1-light.svg" alt="AlienTouch Live Device Hot Reload (ms)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/touch-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/touch-2-light.svg"><img src="assets/bench/touch-2-light.svg" alt="AlienTouch Live 10K Feed Latency (us p50)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/touch-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/touch-3-light.svg"><img src="assets/bench/touch-3-light.svg" alt="Direct ARM64 AOT Milestone 7 on Apple M1 (us)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/touch-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/touch-4-light.svg"><img src="assets/bench/touch-4-light.svg" alt="AlienTouch W1-W5 Engine Latency vs V8 JIT" width="390"></picture>
</p>

Charts are regenerated deterministically from [`bench/touch/head_to_head_report.json`](../bench/touch/head_to_head_report.json) via [`bench/touch/gen_bench_charts.aln`](../bench/touch/gen_bench_charts.aln) (`--check` verifies zero drift).

- **Engine W1-W5 headline results (30-run per-frame `p50`, best Alien arm `#1` on 5/5 vs fastest V8 arm; exact byte-identical `AMBP v1` trace hashes across all 9 Alien arms):**
  - `w1` (`flex-layout-500`): `alien-aot-release` **111.05 us** (`#1`) and pure-Alien `alien-native` **130.30 us** vs `js-boundary-v8-jit` `254.55 us` (`2.29x` / `1.95x`) and `pure-js-v8-jit` `350.84 us` (`3.16x` / `2.69x`).
  - `w2` (`tree-diff-1000`): `alien-aot-release` **132.64 us** (`#1`) and pure-Alien `alien-native` **149.58 us** (flat `!i64-vec` hash-table dryrun + matching + O(N) nid bucket sort + counted `AMBP` encoder) vs `js-boundary-v8-jit` `278.21 us` (`2.10x` / `1.86x`) and `pure-js-v8-jit` `370.86 us` (`2.80x` / `2.48x`).
  - `w3` (`lazy-list-10k-scroll`): `alien-aot-release` **9.17 us** (`#1`) vs fastest V8 `pure-js-v8-jit` `10.36 us` (`1.13x`, reference VDOM without `AMBP v1` wire framing) and `js-boundary-v8-jit` `44.33 us` (`4.83x`); pure-Alien `alien-native` runs in **11.88 us** (`3.73x` vs `js-boundary-v8-jit`, trailing `pure-js-v8-jit` by `1.52 us` due to immutable list-backed `AMBP` wire encoding).
  - `w4` (`single-row-bump-10k`): `alien-aot-release` **3.26 us** (`#1`) and pure-Alien `alien-native` **3.82 us** vs fastest V8 `pure-js-v8-jit` `5.45 us` (`1.67x` / `1.43x`) and `js-boundary-v8-jit` `15.15 us` (`4.65x` / `3.97x`).
  - `w5` (`streaming-chat-60fps`): pure-Alien `alien-native` **20.73 us** (`#1` overall) and `alien-aot-release` **21.93 us** vs fastest V8 `pure-js-v8-jit` `42.28 us` (`2.04x`) and `js-boundary-v8-jit` `46.08 us` (`2.22x`).
- **120 Hz `AM_VIEW_SCROLL_VIEW` intra-frame fast scroll (`0 B` slab growth across C11, Wasm32 AOT/VM, and pure Alien):**
  - 64-row `ScrollView` smooth scroll latency drops from `43.99 us` p50 to **0.24 us** (`240 ns` p50, **183.3x**) in C11 and from `16.44 us` avg to **0.99 us** avg (**16.6x**) in pure Alien, with byte-exact parity against the full reconcile slow path on clamps, abort rollback, jump-sequence clearing, and recovery `OP_SCROLL_RESTORE`.

All arms execute identical input traces, verify **per-frame output hashes** (not just final trees), and run warmup + `N >= 100` frames for per-frame p50/p95/p99 latency (plus `>= 30` full runs for run-level medians).

Engine-only vs end-to-end (including mock host apply) are reported separately alongside C-engine `state_bytes_copied`, `tree_bytes_copied`, `jni_transfer_bytes`, and `frame_arena_peak`.

### 7.1 Runtime Performance Workloads & Arms
Five workloads:
- `flex-layout-500`: 500-node nested feed cards x 200 updates.
- `tree-diff-1000`: 1,000-node keyed LIS diff x 100 frames.
- `lazy-list-10k-scroll`: 10,000-item fixed-height feed x 500 frames.
- `single-row-bump-10k`: single-row state update in a 10,000-item feed measuring O(1) incremental fast-path latency, inspired by `expo/exact`'s scaling suite.
- `streaming-chat-60fps`: bounded recent-messages `VStack` inside `SCROLL_VIEW` x 300 frames.

**Honest Arms**:
- **AlienTouch AOT (`aot_c11 -O2` + shared C11 layout/diff + mock host apply)**
- **AlienTouch Native (`build/alien -O2`, 100% pure Alien `layout.aln`/`reconcile.aln` + mock host apply)**
- **AlienTouch Dev VM (`am_vm` + `AMBC v1` + shared C11 layout/diff + mock host apply)**
- **JS + Native C11 Boundary Proxy (Node V8 JIT + N-API C11 addon calling the exact same C11 layout/diff engine)**: Labeled honestly as a **JS-to-native boundary proxy modeled on RN Fabric's architecture** (not claiming to benchmark upstream Yoga/React).
- **JS + Native C11 Boundary Proxy (`node --jitless`)**: Labeled transparently as a V8 `--jitless` sensitivity check (not claiming to be Hermes).
- **Pure-JS VDOM + JS Flexbox Proxy (`node` V8 JIT and `--jitless`)**: Labeled "Pure-JS Proxy (not RN Fabric)", reported for reference only.

### 7.2 Compile & Iteration Time Suite (Matched Endpoints on `pulse_feed`)
Report each stage separately (emit, compile, link, load, first applied patch) on identical `pulse_feed` showcase app implementations:
1. **Cold Clean Build** (source -> object/binary):
   - Alien `bc_emit` (`.ambc`), Alien `aot_c11` (emit time + `clang -O2` host & `arm64-apple-ios17.0`/`aarch64-linux-android29` object time reported separately), and Alien native (`build/alien -O1`/`-O2`).
   - Baselines: Plain C11 (`clang -O2`), C++ STL (`clang++ -O2`), ObjC iOS (`clang --target=arm64-apple-ios17.0 -fobjc-arc -O2`), Java/JNI (`javac` + `clang -O2`), Rust (`rustc -O0`/`-O`).
2. **Incremental 1-Line UI Edit -> Rebuild Target Artifact** (warm caches for all arms).
3. **Edit-to-Headless-Applied-Patch Iteration**: Alien Dev Hot-Reload (`bc_emit` -> mutual-HMAC reload -> applied `AMBP` on live host) vs Node HMR/Fast-Refresh proxy vs incremental native rebuild + restart (noting SwiftUI Previews / Compose Live Edit on macOS/Android Studio as off-host comparators).
4. **Headless Test Loop**: Alien `--fast` warm daemon vs C11/C++/Java/Rust compile+run.

---

<a id="8-phased-implementation-plan-4-implementation-phases--review-gate"></a>
## 8. Implementation Architecture & Verification Gates

AlienTouch is organized into four contract-first layers verified end-to-end by `tests/touch/run_touch_tests.aln`:

- **Frozen Wire Contracts & Golden Vectors**:
  - Headers and ID mirror: `ext/touch/core/{am_protocol.h,am_bc_spec.h,am_aot_rt.h,am_mem.h}` and `lib/touch/proto_ids.aln`, backed by valid/invalid golden vectors for `AMBP`, `AMEV`, `AMEF`, `AMMQ`/`AMMR`, `AMST`, and `AMBC`.
  - Tree & LIS coverage: root replacement, dismiss-sheet + destroy-root, main/presentation swap, and exhaustive LIS permutations `0..5` (including `[A,B,C]->[C,B,A]`, `[C,D,A,B]->[A,B,D,C]`, and `[A,B]->[N0,B,N1,A]`).
  - Wire, limit & verifier coverage: two-record `AMEV` with nonzero `arg4`, embedded-NUL UTF-8, `u32 > INT32_MAX`, numeric shift/mul boundaries, high-offset and over-cap `LazyList` frames, oversized-incremental-to-`FULL_RESET` promotion at 65,537 ops, always-resettable boundaries, and AMBC verifier rejection cases.
- **Reference Engines & Formal Proofs**:
  - Pure Alien reference engine (`lib/touch/{ui,layout,reconcile,codec,app}.aln`), freestanding C11 core (`ext/touch/core/{am_arena.h,am_val.h,am_layout.c,am_reconcile.c,am_codec.c,am_vm.c,am_reload.c,am_runtime.h,am_runtime.c}`), and formal proofs (`lib/touch/verify_touch.aln`, `lib/touch/verify_touch_theorems.lean`).
  - Verified by kernel differential fuzzing (`layout.aln == am_layout.c`, `reconcile.aln == am_reconcile.c`), nested-reference old-gen compaction + abort/OOM-mid-compaction tests, direct snapshot recovery, ASan/UBSan, `--verify-native`, and Lean 4 `0 sorry` proofs with negative mutation tests.
- **Shared Frontend, Dual Compilers & Platform Hosts**:
  - Checked frontend, dual compilers, and dev server (`lib/touch/{fe,fe_emit,bc_emit,aot_c11,dev_server}.aln`).
  - iOS Host (`ext/touch/ios/{am_ios_reconciler.c,AMUIKitHost.h,AMUIKitHost.m,AMUIKitMockRuntime.c,ios_shims.h,Package.swift,AppDelegate.m}`) and Android Host (`ext/touch/android/{am_jni_bridge.c,AlienViewReconciler.java,AlienTouchHost.java,HeadlessAndroidBackend.java,AndroidPlatformBackend.java,AlienLayoutViewGroup.java,CMakeLists.txt}`).
  - Verified by 3-way parity (`native_alien == am_vm == aot_c11`, including embedded-NUL strings and metered release-AOT infinite-loop / `fib(90)` / acyclic call-amplification tests) plus `Mach-O 64-bit arm64` and `ELF 64-bit ARM aarch64` cross-object builds.
  - Verified by live iOS C-reconciler ASan (including `destroy` inside Pass 2), live Android JVM `-Xcheck:jni` fault injection, release-build reload exclusion, and `qemu-aarch64`.
- **Showcase Apps, Full Test Runner & Benchmarks**:
  - `examples/touch/pulse_feed.aln`, `examples/alienpic/alienpic.aln`, and `tests/touch/run_touch_tests.aln` (3-way parity, memory-capped fuzzing, negative verifier/reload/codec/IME/commit/epoch tests, and hygiene gates).
  - `bench/touch/` perf suite (including Node N-API C11 boundary proxy and compile/iteration baselines) producing reproducible Markdown and JSON reports.

---

## 9. Production Capabilities & Remaining Roadmap

### Native Backends, Packaging & Platform Certification

- **Live Apple Silicon iOS & Android 15 SDK Certification**:
  - Real Apple Silicon Xcode/UIKit SDK link and iOS 26.2 Simulator 60 FPS certification, plus real Android 15 NDK/Gradle APK and Emulator certification with live differential hot reload (`hotReloadDiffWithBytecodeData:` / `hotReloadDiff`, §10).
  - Core AMEV/insets/deep-link admission, Android View Host (see [`TOUCH-WAVE3.md`](TOUCH-WAVE3.md)), smooth compositor/host transitions, hardened offline-first sync (`lib/touch/offline_sync.aln`), and pure-Alien `AlienPic` build/install scripts (zero `.sh`/`.py` wrappers).
- **Direct ARM64 AOT Backend (`lib/touch/aot_arm64*.aln`)**:
  - Zero-clang Mach-O/ELF64 codegen with bounded leaf inlining, Granlund-Montgomery `SMULH` const div/mod, and 64B `LDP`/`STP` copy loops.
  - Beats Clang C11 `-O2` across all 6 benchmarks on live Apple Silicon M1 (`224.3 KB` iOS dylib, `210.8 KB` Android `.so`), and runs **1.076x** faster than Clang `-O2` (`0.542 us` vs `0.583 us` p50) over 2,000 live LTR/RTL wrap toggles.
- **Direct Wasm32 AOT Backend (`lib/touch/aot_wasm32*.aln`)**:
  - Pure-Alien zero-clang Wasm32 backend with zero-spill operand-stack helpers (`VNode2..7`, `Vec5..6`, `Struct1..4`), constant folding, and reachable-call DCE.
  - Produces an `11.41 KiB` (`11,679 B` gz9) `alienpic.aot.wasm`, `30.23 KiB` (`30,959 B` gz9 / `67.0 KB` raw) `alien_touch_core.wasm`, and a **`64.80 KiB`** (`66,357 B <= 65.0 KiB` gz9) cold PWA UI shell (`71.18 KiB` / `72,891 B` gz9 lazy `alienpic_db.wasm`), live on GitHub Pages `/alienpic/` and `/touch/`. See [Quickstart & Production Shipping Guide](TOUCH-QUICKSTART.md) for zero-to-running `touch_cli.aln init` / `pack` onboarding.
- **Standalone Native Swift 6 + SwiftUI & Kotlin + Jetpack Compose Backends (`lib/touch/aot_swift*.aln`, `lib/touch/aot_kotlin*.aln`, `lib/touch/native_project.aln`)**:
  - Pure-Alien (`--strict-types --caps none`, 0 `!dyn`) source-code backends `#5` (`--target swiftui`) and `#6` (`--target compose`) lowering `MIR-Mob` directly to zero-Alien-runtime Swift 6 + SwiftUI and Kotlin + Jetpack Compose Material 3 source or ejected SwiftPM/XcodeGen and Android SDK 35 Gradle projects (`0 B` diff on `ext/touch/core/` and existing compiled backends).
  - Verified byte-exact across 4/5 engines (`AMBC v1` == `C11 AOT` == `[ARM64 AOT]` == `swiftc` Swift 6 == `kotlinc` + JVM 21 Kotlin) via `ATOB v2` (`make test-touch-native-codegen`), stripped `iphoneos` ARM64 Mach-O binaries (`885.7 KiB` raw / `353.7 KiB` gz9 `PulseFeed`, `1,143.2 KiB` raw / `495.7 KiB` gz9 `AlienPic`, Xcode 27.1 `swiftc -Osize` + `strip -x`), and Android SDK 35 R8 Compose APKs (`1.18 MiB` APK / `1.98 MiB` DEX `PulseFeed`, `1.21 MiB` APK / `2.06 MiB` DEX `AlienPic`, excluding demo assets). Serves as AlienTouch's zero-lock-in escape hatch (`--mode eject` for standalone Xcode/Android Studio handoff, `--mode codegen` for drop-in embedding inside existing SwiftUI/Compose apps without C FFI/JNI/NDK), with default directional slide transitions on `PRES_NAV` detail panes (honoring explicit `0=none` snap and `1=fade`) and opt-in slide transitions on nav-bar tab hosts. See [Native SwiftUI & Compose Codegen Guide](TOUCH-NATIVE-CODEGEN.md).
- **Zero-VM Release AOT Packaging & `AMBS v2` Streaming (`am_vm.c`, `ext/touch/core/am_ambp_stream.{h,c}`, `lib/touch/ambp_stream.aln`)**:
  - Under `-DALIEN_TOUCH_AOT_ONLY` (`629 KB` widget slab trim, `touch_cli.aln build --release --aot-only`), the bytecode verifier, VM dispatch, reload, and tape paths dead-strip completely (`0` VM/reload/tape symbols).
  - Ships compact 16 B/site `O(log N)` AOT source line maps (`app.linemap.tsv`) and `touch_cli.aln symbolicate`.
  - **iOS 26 Release (`iPhone 17 Pro` Apple Silicon):** cold-start TTFF is **119.5 ms** (**1.49x** faster than SwiftUI `178.1 ms`); peak RAM is **19.38 MiB** (**-60.6%** vs SwiftUI `49.23 MiB`).
  - **Android 15 Release (NDK r27b ARM64 `.so`):** **87.6 KiB** (`89,752 B`) runtime core, or **167.3 KiB** (`171,344 B`) with all 42 `AlienPic` AOT functions retained.
  - **Fail-closed `AMBS v2` Streaming:** supports multi-chunk `CONTINUES` with sticky atomic abort (rejected chunk 0 binds no frame state) across iOS, Android, and Web/Wasm32 ([`docs/TOUCH-PROTOCOL-V2-DESIGN.md`](./TOUCH-PROTOCOL-V2-DESIGN.md)).
  - **Shared `AmAmbsHostGate`:** enforces monotonic `(epoch, seq) > max(applied, inflight)` admission, envelope-vs-`AMBP` header binding, and validate-before-mutate atomicity.

### Incremental Hot-Reload, Authenticated Push & DevTools

- **Incremental Mobile Iteration Engine (`lib/touch/inc_compile.aln`, `examples/touch/touch_dev_daemon.aln`, `examples/touch/touch_dev_posix.c`, `ext/touch/core/am_reload.c`, `ext/touch/android/sdk/java/com/alien/touch/sdk/AlienDevPushClient.java`)**:
  - Per-`def` pure-Alien incremental compiler ([`bench/touch/bench_inc_iteration.aln`](../bench/touch/bench_inc_iteration.aln), [`bench/touch/iteration_scaling_report.json`](../bench/touch/iteration_scaling_report.json)): **0.03 ms** on `AlienPic`, **0.22 ms** at 10k LOC, and **0.46 ms** at 25k LOC (**186.5x** faster than cold).
  - Multi-file incremental builds (`inc-compile-modules` / `inc-update-modules`): SHA-256 hashes each module, skips unchanged files, and reuses per-`def` caches (**14.6 us** median 1-function edit in a 10-module / 30-function app).
  - Mode classification & reader guards: `State` struct/ADT edits report `INC-MODE-SCHEMA`, body/constant edits report `INC-MODE-FAST`, incomplete forms fail closed with the module's own error, and only the first module may start with `#!`.
  - Compact `AMDP v1` delta patches (**104 B-820 B**, verified byte-exact by freestanding C11 `am_bc_apply_delta`) with zero-poll `inotify`/`kqueue` watch and persistent `AMDV` TCP push (**0.98 ms** save-to-socket).
  - Structural field-name `State` auto-migration (`AM_RELOAD_FLAG_AUTO_MIGRATE`, zero view resets across `State` edits) and non-destructive error HUD across iOS, Android, and Web (zero symbols under `-DALIEN_TOUCH_RELEASE`).
- **Deterministic 64-Turn `AmDevTape` Gesture Replay**:
  - `touch_dev_daemon --replay` broadcasts `AMDV_KIND_REPLAY_AMBC` (4) with the full AMBC, and every dev host replays its recorded tape against it.
  - Host entrypoints: iOS (`am_ios_host_tape_*`, `-startGestureTape`, `-hotReloadReplayTapeWithBytecodeData:flags:`), Android (`nativeTape*`, `AlienTouchHost.startGestureTape`, `hotReloadReplayTape`, `AlienDevPushClient.HostListener`), and Web (`am_wasm_tape_*`, `am_wasm_hot_reload_live`, `am_wasm_apply_delta` via `am_web_dev_client.mjs`).
  - Only committed turns are recorded, a trapping replay rolls back cleanly to the exact prior frame, and release builds contain zero tape or reload symbols.
- **Authenticated `AMDV v2` Push & Reconnect Catch-Up (`examples/touch/touch_dev_posix.c` `push-hub`)**:
  - Requires a per-session 32-byte key from `--key-out KEY` (mode `0600`) or `--key KEY`, forwarded by `touch_dev_daemon`.
  - Handshake: connections receive `HELLO` (version 2, session id, hub nonce) and must reply within 2 s with HMAC-SHA256 `AUTH` before entering one of 16 broadcast slots (up to 16 pending sockets, oldest evicted).
  - Per-frame MAC: every subsequent frame carries a 32-byte tag `HMAC(Kc, counter || header || SHA-256(payload))` bound to both nonces.
  - Client timeout & resilience: `AlienDevPushClient(port, key, listener)` and the Web client (`connectDevClient({ amdvKey })` / `aw-dev-cfg`) drop connections on a bad tag or if no frame verifies within 5 s; until the first verified frame, `HELLO` mutates no resume state and never resets reconnect backoff.
  - Catch-up ring: the hub retains the newest full AMBC (seeded at epoch 0 and attached to every `DELTA_AMDP`) plus the last 64 frames (8 MiB cap). Reconnecting hosts send their session id and last seq, receive missed frames in order (or the newest full image first when evicted), and conclude catch-up on a `PING` carrying head seq.
  - Regression coverage: `tests/touch/test_touch_dev_push.c`, `tests/touch/test_touch_dev_push_web.mjs`, `tests/touch/AlienDevPushClientLoopCheck.java`, and JVM/daemon suites in `tests/touch/test_touch_cli.aln`.
- **Live Streaming DevTools Visual Inspector (`lib/touch/devtools.aln`, `touch_dev_daemon.aln --inspect`)**:
  - Zero-import pure-Alien companion emitting a self-contained zero-CDN HTML/JS inspector (`0 B` release impact) over loopback `devtools-http` (`GET /`, `GET /api/snapshot`, `POST /api/scrub?turn=N`).
  - Displays a live Widget & `q4` Flexbox SVG overlay, 120 Hz & `am_anim` telemetry, `State AUTO_MIGRATE` diff viewer, interactive 64-turn `AmDevTape` scrubber with device rewind, and deterministic `.aln` regression exporter.
- **Live Browser Playground (`examples/alienpic/playground/touch_compiler_wasm.aln`, live on `/playground/`)**:
  - Stateless GC-safe `ambc_inc_diff` Wasm32 compiler: `262.5 ms` cold, `3.3 ms` noop, and `27.96 ms` for a 1-function `176 B AMDP` delta verified byte-exact by `am_wasm_apply_delta`, with in-place `State` auto-migration and `AmDevTape` replay.

### 120 Hz Physics, Layout Engine v2, Primitives & `AlienPic` Ecosystem

- **120 Hz Interruptible Physics & Hero Engine (`ext/touch/core/am_anim.{h,c}`, `lib/touch/anim.aln`)**:
  - Freestanding 0-malloc 0-libc `7,192 B` 64-slot engine supporting analytical under-/critically-/over-damped springs, velocity-preserving retargeting, fling decay, Apple rubber-band overscroll, detent snapping, and `AmHeroRect` transitions.
  - Throughput: **0.194 us** for 1 spring, and **5.91-9.99 us** for 64 simultaneous springs (**0.071%-0.15%** of the 8.33 ms 120 Hz budget).
  - Wired onto lazy iOS ProMotion `CADisplayLink` (via weak `AMUIKitDisplayLinkProxy`, zero retain cycles, 0% idle CPU when settled), Android JNI (`AlienTouchHost.tickPhysics`), and Wasm32 `AlienWebPhysics` (exact `12,704 B` stack witness, live on `/playground/`).
- **Layout Engine v2 & 5-Backend Parity (`ext/touch/core/am_layout_v2.{h,c}`, `lib/touch/layout_v2.aln`, `lib/touch/fe.aln`, `lib/touch/fe_emit.aln`)**:
  - Freestanding 0-malloc 0-libc `O(log N)` Fenwick variable-height `LazyList` (`AmVarList`: `am_varlist_set_height_anchored`, `am_varlist_window_checked`) with scroll-anchor stability.
  - Multi-line `flex-wrap` (`NOWRAP`/`WRAP`/`WRAP_REVERSE` + all 6 `align-content` and `justify-content` modes) and single-pass clamped RTL/Bidi horizontal mirroring & logical insets (`AmLayoutStyle.layout_flags`, `18`-arg `make-style`).
  - Range-checked dynamic `(pack-layout-flags wrap align-content rtl)` is wired identically across all 5 backends (AMBC VM, C11 AOT, Direct Wasm32 AOT, Direct ARM64 AOT, and `fe_emit`).
  - Hardened against signed overflow and visible-row drops (`AM_MAX_LAZY_ROWS` / `AM_ERR_VIEWPORT_ROWS` matching §4.2, flush `space-between` remainder): passes **60/60** C11-vs-Alien parity vectors, 10,000-item stress, trapping UBSan, Valgrind, and ASan+UBSan.
- **Consumer Mobile Primitives, Host Wiring & CLI `a11y-lint` (`lib/touch/primitives.aln`, `ext/touch/core/am_primitives.{h,c}`, [`docs/TOUCH-VARLIST-PRIM-DESIGN.md`](./TOUCH-VARLIST-PRIM-DESIGN.md))**:
  - Virtualized 10K 2D Grid (`O(1)`) & Masonry (`O(log N)`), envelope/sort-guarded sticky headers with push-up collision math, rich multiline UTF-8/emoji wrapping, and zero-alloc `pull`/`sheet`/`swipe` gesture reducers.
  - Accessibility & form/lifecycle controls: VoiceOver/TalkBack/ARIA focus-trap and WCAG/44pt linter (`33/33` Alien-vs-C11 parity; zero-release-bloat `touch_cli.aln a11y-lint [--strict]`), backward-compatible `AM_PROFILE_UI_V1` form props (`AM_PROP_INPUT_TYPE=30` text/email/number/search/password, `AM_PROP_RETURN_KEY=31` default/done/next/search/send, `AM_PROP_FOCUSED=32` declarative focus/blur, DSL `p-input-type`/`p-return-key`/`p-focused`), Web IME `compositionstart`/`compositionend` guard, and singleton `AM_EV_LIFECYCLE=19` (foreground/background/memory-warning/theme-change) across C11, Pure Alien, iOS UIKit, Android Views, and Web DOM (`0 B` slab growth).
  - Host wiring: iOS (animation-safe transform/alpha deduplication, `NSNull` sheet placeholders, staged Pass-1 scale validation), Android JNI & SDK (Java 8 `--release 8 -Xlint:all -Werror` + zero-alloc 63-bit UTF-8 input guards + fail-closed `Error`-precedence cleanup + modular `AndroidViewBackend` / `AndroidViewTypes` / `AndroidViewChromeStyle` / `AndroidViewModalPresenter` with bounded `GradientDrawable[128]` and `RoundRectOutlineProvider[96]` pools, `PooledButton` typography/color deduplication and constructor-time `StateListAnimator` disable for explicit AlienTouch styling, `beginApplyBatch`/`endApplyBatch` coalesced dirty-background commit flushes, solid-rect `setBackgroundColor` fast path, and in-place `AlienLayoutParams` frame updates; Android NDK r27b `arm64-v8a` + SHIM clean; 100% of AlienTouch source files `<= 2,000 LOC`), and Web/Wasm32 (`-Oz -flto --lto-O3 --merge-data-segments` with `AM_WASM_OUTLINE_HELPERS` deduplication: `<= 43.0 KiB` gz9 release VM with `13,536 B` stack witness, `0 B` slab growth; AOT core `30,959 B` / `30.23 KiB <= 30.25 KiB` gz9 (including 120 Hz `AM_VIEW_SCROLL_VIEW` fast scroll; clang 21.1.0); pure-Wasm32 core modules `16.80 KiB` / `18.90 KiB` = `17,208 B` / `19,358 B <= 24 KiB` gz9 with `poly_rt_hits = 0`).
- **`AlienPic 2.2` with Pure `AlienDB Mobile` (ADML v1 + HLC Sync + BM25 Search) & `AlienPic Studio` (`examples/alienpic/`)**:
  - Standalone `AlienPic` across Web PWA (`https://alienlang.github.io/alien/alienpic/`), iOS, and Android persists likes, unlikes, bookmarks, follows, and comments via pure `lib/db_mobile/{log,registers,search_norm}` (zero desktop `db.store`): salted CRC32C `ADML v1` WAL, live `fold-v1` BM25 search bar (`>= 44 pt`, `Top #<id>` jump + `Clear`), Pull-to-Refresh offline multi-device 60-bit HLC LWW register merge (`ADML-OP-SYNC-MERGE`), feed-card swipe-right Like & swipe-left Bookmark, `AM_PRES_SHEET` comment drawer, sticky world header, and live `LTR/RTL` flex-wrap chips.
  - **Footprints:**
    - Cold UI shell: `66,357 B` (`30,959 + 11,679 + 17,900 + 5,819 = 66,357 B` / `64.80 KiB <= 65.0 KiB`, including 120 Hz `AM_VIEW_SCROLL_VIEW` fast scroll, clang 21.1.0; `7-module` combined Web JS `23,265 B` gz6 `<= 24.0 KiB`).
    - Consolidated core JS: shared pure bundler `lib/touch/web_bundle.aln` (binding-safe leading-prelude `ALL_CAPS` & comma-grouped `export const` integer constant folding with TDZ/destructuring/regex/update/pow guards, dead `AM.*` alias pruning, provenance-exact slim internal mangling, reachability tree-shaking, fail-closed JS-lexical `bundle-core-js-slim` legacy `boot()` removal, top-level static import/re-export rewriting & ASI/regex/template/url/CSS-escape-safe minification) emits single-file `alien_touch_web.mjs` (`17,900 B <= 17.50 KiB`) for both AlienPic and Playground, eliminating 6 cold-start HTTP fetches; Playground Wasm+JS/CSS compaction saves `543.7 KiB` (`556,771 B`) raw / `251.2 KiB` (`257,192 B`) gz9, and `playground_app.mjs` is modularized (`1,366 LOC` + `playground_live_host.mjs` `674 LOC`).
    - Wasm artifacts: `93,841 B` raw / `43,696 B` gz9 release `alien_touch_vm.wasm`, `67,033 B` raw / `30,959 B` gz9 AOT-only `alien_touch_core.wasm` (bulk-memory `memory.copy`/`memory.fill`, zero-SHA-256 AOT-only core, LE `__builtin_memcpy` unaligned loads/stores, 3-tier `slab_cfg_ok`, `-inline-threshold=-10`), `11,679 B` gz9 `alienpic.aot.wasm` (full global `cur_ctx`/`cur_err` ABI, compact 2-byte `u16` cstr offset table, `local.set+get -> local.tee` & `block`-tail `br_if 0` peepholes, compact `i32` `vec-get-i`/`eq-i32`/`add-i`/`mk-effect-ic`/`mk-vnode-n` & `MK-PAIR-{II,I,ICSTR,CSTR}` helpers; live Bun 1.3 full turn **`50.2 us` min / `55.9 us` p50** and Node v24 **`52.1 us` min / `57.3 us` p50**), and `71.18 KiB` (`72,891 B` gz9) zero-float lazy `alienpic_db.wasm`.
  - **Verification gates:** `0` issues under `touch_cli.aln a11y-lint --strict` on both `alienpic.aln` and Playground `alienpic_live.aln`, `28/28` AlienPic E2E PASS, `15/15` Playground E2E PASS, `119/119` Web host PASS (`191` golden vectors, form/keyboard/IME composition, `AM_EV_LIFECYCLE` singleton, unreachable-node/zero-id AMEF/epoch-pinned tap/modal-dispose/dispatch containment guards), `54/54` Wasm32 AOT adversarial parity PASS, `IP_HITS = 0`, automated `test_touch_size_budgets.aln` 65-file zero-core-bloat gate, and 3-platform iOS/Android/Web `touch.bridge.db.v1` parity (verified live on `iPhone 17 Pro` `iOS 26.2`).
  - Opt-in companion pillar bridges (`lib/touch/bridges.aln`, `touch.bridge.{ml,audio,media,db}.v1`, `0 B` core slab bloat when unimported) drive `examples/alienpic/studio/`.
- **Live App Shootout & Multi-Framework Comparators ([`bench/touch/app_shootout_report.json`](../bench/touch/app_shootout_report.json))**:
  - **iOS 26 Reload:** `AMUIKitHost.m` `CATransaction` batching + `UIColor`/SF-Symbol caching + property deduplication cut live M1 `104 B AMDP` reload to **2.12 ms cold**, **0.76 ms warm**, and **0.12 ms same-theme** (and full `29.6 KiB` `alienpic.ambc` simulator hot reload to **6.26 ms** with animation-safe deduplication).
  - **iOS 26 `AlienPic` vs SwiftUI (startup & RAM):** cold-start TTFF **156.0 vs 178.1 ms** (`1.14x`; **119.5 ms** zero-VM AOT) and peak RAM **38.1 vs 49.2 MiB** (`-22.7%`; **19.38 MiB** zero-VM AOT).
  - **iOS 26 `AlienPic` vs SwiftUI (240-frame runtime):** p50 **0.23 vs 0.75 ms** (`3.34x`), p99 **3.31 vs 4.42 ms**, and 120 Hz jank **0.00% vs 0.83%**.
  - **Android 15 `AlienPic` vs Native SDK:** cold-start TTFF **203 vs 738 ms** (`3.64x`), peak PSS **56.1 vs 90.3 MiB** (`-37.9%`), and live touch-to-frame **0.29 ms** p50 / **1.90 ms** max across 169 frames (`100%` under the 120 Hz budget).
  - **Direct ARM64 & Zero-VM AOT Pinch vs Comparators (Apple Silicon M4 Pro):**
    - `AlienPic 2.2` `am_app_step` pinch: **9.17 us** min / **9.67 us** p50 (**1.13x** p50 vs accelerated Clang `-O2` `10.88 us`; prior RN/V8 reference `22.49 us` p50); `w3_lazy10k` **1.46 us** min / **1.58 us** p50 (**1.06x** p50 vs Clang `-O2` `1.67 us`); `w1_flex500` **43.25 us** min / **45.58 us** p50 (**1.16x** p50 vs Clang `-O2` `52.75 us`); `w2_diff1k` **58.88 us** min / **63.62 us** p50 (**1.13x** p50 vs Clang `-O2` `72.17 us`).
    - Engine optimizations: O(1) prop LUTs, scalar-hoisted nursery/string-arena (`spaces[3]`) provenance (`vn_get_vec_fast`/`vn_get_str_fast`) + native-only `AM_LAY_NATIVE_LE_FAST` layout provenance (0 B Wasm32 growth), `spaces[1]` committed-state nursery peel, 8-byte `AmTProp` compare, ordered-children `rec_emit` skip, fused `LDRH` halfword kind/arena & `AmCodeSlot` checks, exact inline 1-work metering, inline exact 59-bit constant shifts (`0` `am_rt_i59_op` relocs in `AlienPic 2.2`), `CMN` negative immediate comparisons/`case`/`+`/`-` across `[-511, 511]`, zero-spill leaf allocators (`STUB-MK-VEC1..6`, `STUB-MK-STRUCT1..6`, `STUB-MK-VNODE` argc 2..6 with fast-fail, `STUB-STRUCT-PRED`, `STUB-FREEZE`, `STUB-MK-EFFECT`, `STUB-STR-BYTE-LEN`, `STUB-STRUCT-TAG-OF`), zero-spill all-atom reverse-register staging (`n <= 6`), and pure leaf-frame elision (`leaf-no-frame` + `emit-cold-stubs-leaf`).
    - Verified parity: bit-identical AMBP output on `AlienPic`, `w1`, `w2`, and `w3_lazy10k`, plus live `qemu-aarch64` exact work-budget (`0..75`), OOM slow-path (`cap 16..512`), 59-bit shift & `CMN` negative-immediate edge cases, `spaces[0..3]` provenance guards, and frameless-leaf cold-trap parity on `vec1..6`/`struct1..6`.
  - **Direct ARM64 10K LazyList & Comparators:** `w3_lazy10k` runs in **1.46 us** min / **1.58 us** p50 on Apple Silicon M4 Pro (**1.06x** p50 vs Clang `-O2` `1.67 us`) with byte-identical AMBP + AMEF parity, alongside matched Jetpack Compose (`bench/touch/comparators/android-compose/AlienPicComposeActivity.kt`) and React Native (`bench/touch/comparators/react-native/AlienPicRNApp.js`) comparators.
- **All-Pillar `AlienPic Studio` v12 (`examples/alienpic/studio/`):**
  - Exercises all 4 companion mobile pillars end-to-end with `0 B` core bloat in `lib/touch/` or `ext/touch/core/` (65 core files audited):
    - `ml_mobile`: `131 KiB` vision AMPK v1 + streaming XXH64 `ampk_verify_hash` integrity/tamper checks, `Q8_0`/`A8_32` inference, `ampk_metal_qual_table` qualification metadata verification, pure Alien-native `ml_mobile.kernels_q8` non-power-of-two f16 `Q8_0` x `A8_32` verified **0-ULP bit-exact** across direct `u8-vec`, 4-wide SIMD `i32-vec`, multi-row GEMV, and independent `ml_mobile.ref_numerics`, plus 3 live 1-layer GGUF v3 text families (**Llama 3.2**, **Qwen3**, **SmolLM2**) verified 0-ULP bit-exact between native C11 and browser **Wasm32 SIMD128**.
    - `db_mobile`: `ADML v1` WAL recovery, `SimFs` reboot open, budgeted AQL query & grouped analytics, reactive live-query SHA-256 dedup, 120-bit XOR Merkle `sync_tree`, 2-device Phone/Tablet Merkle sync over `ADMC v1`, `ADGP`/`ADSM` binary codec round-trips, `ADMF v1`/`ADMD v1` search segments, `CompactSeg` CSR BM25, local HNSW `ADMV v1` + RRF, **ADRS v2 zero-copy sorted row-segment views** (`row_seg_view.aln`: exact `O(log N)` get, `O(log N + K)` range+limit, delta/tombstone overlay, ADMS CRC32C 1-bit tamper rejection), and Native C11 vs Web OPFS SDK CRC32C/ADMF wire parity.
    - `audio_rt` & `mobile_media`: shutter DSP, lookahead comp/limiter, 8-section stereo biquad, 48 kHz WebRTC AGC2 (480/480 0-ULP C11 == Wasm32 + AArch64), delayed feedback cycle (64/64 3-way 0-ULP C11 == Wasm32 == AArch64 NEON + hostile FPCR/FPSR isolation), **3D Binaural HRTF + LR4 Multiband Comp**, **certified zero-alloc neural `RNN-VAD` (`W7` + `W10b_full`) across all 4 backends (C11, audited Wasm32, Direct AArch64 NEON, and Direct x86-64 AVX2/FMA ELF64)**, JPEG (`640x480`) -> `64x64` RGBA + `32x32` crop -> RFC 9649 VP8L preset 0/4 lossless WebP, and **33-point G5 3D tetrahedral LUT + integer Contrast/Vignette camera filters** (`media_lut`, `media_filter`, 100% alpha preservation).
- **Formal Verification & Multi-Target CLI (`lib/touch/verify_touch_theorems.lean`, `examples/touch/touch_cli.aln`):**
  - **Lean 4 proof count:** **475 public / 504 total** zero-sorry Init-only axiom-audited Lean 4 v4.36.0 core/host theorems (`lib/touch/verify_touch_theorems.lean`, `min-touch-theorems = 475`) plus **35** compiler-extracted kernel theorems (`bench/verify/touch/TouchExtractedProof.lean`, `0`-byte `--touch-extract` drift; **510** combined public theorems verified via `make verify-touch`, `#print axioms` clean).
  - **Core & AOT proof coverage:** operational models, inductive invariants, and specification/arithmetic lemmas covering core protocol/layout/AOT, `State` auto-migration, `AmDevTape` rollback, Layout v2, `AMBS v2`, `AmVarList`/primitives, O(1) LUTs (including extended 33-entry `1..32` scalar prop monotonicity), nursery/`spaces[3]`/32-bit LE pack-extract bijectivity & ordered-children `rec_emit` fast paths, Direct ARM64/Wasm32 leaf stubs (`STUB-MK-VEC1..6` & `STUB-MK-STRUCT1..6` fast-slow equivalence & 16-byte stack alignment, `CMN` negative-immediate signed comparison/equality/rewrite & `cmp-cc-swap` involution, reverse-register staging non-clobber bijection, bidirectional exact 59-bit `shl`/`shr`, frameless-leaf LR/SP/sticky-trap preservation, sticky `*cur_err` consistency, `UInt32` saturating `__w_leave`, clamped `nspaces <= 8`, masked `u32-leb <= 5 B`, normalized `s32-leb`, dual-toolchain witness no-blend), Desktop unconditional transparent RGBA clear over arbitrary prior memory & post-destroy effect-dispatch halt, SwiftUI `SeqBox` stale-update drop & Compose `DisarmableEmitter` teardown ordering, iOS strict decimal digit parser, missing-only photo prefetch & HUD trace reattach, RFC 4648 base64 SRI length, segment-boundary `out-overlaps-repo?`, 1-based caret diagnostic line/col bounds, form props `30..32`, `AM_EV_LIFECYCLE (19)` profile/OOB/singleton-drain/signed-Int codec semantics, Web IME composition shield & mid-composition type-change reset, non-integer `amPropI32Default` guard, and AOT linemap symbolication soundness/membership/maximality/none-completeness.
  - **Host, bundler & Studio proof coverage:** bundler ASCII-identifier/EOL/parenthesization/filter/ASI, `ALL_CAPS` const-fold guard specification, dead export filtering, JS-lexical slim `boot()` tail, regex-vs-division sentinel disjointness, mutually-recursive nested-brace ternary stack preservation & `U+2028`/form-feed/after-brace guards, Web `memory.grow` generation tracking, rAF receiver binding, wheel-guard & `begin()` ledger retirement, UTF-8 continuation boundary clamping, Android teardown order, UI_V1 `PROP_NAV_TRANSITION` shadowing, deferred presentation-root destroy ordering, bounded `ViewPool`, host skip/sync predicates, inductive UTF-16->UTF-8 lower bound & 3-segment surrogate carry, source-preserving cleanup `Error` precedence, iOS `NSNull` modal ID alignment, HTTPS + allowlist-subset monotonicity & scale rollback, AlienOS boot-ID fencing, Mach-O `sizeofcmds`/`LC_BUILD_VERSION` size & uniqueness, 3-way 0-ULP DSP transitivity, `BitVec 32` raw bit-pattern metric (`d=0 ↔ a=b`, needed for 0-ULP parity) & 2-block delay swap, `BitVec 64` AArch64 FPCR/FPSR isolation round-trip, zero-growth Wasm32 LLM memory invariants, `CompactSeg` CSR delete preservation & bounded 6-section ADMF sum, bit-level 4-byte LE `ADGP` `groupId` encode/decode round-trip & `ADSM` length guard, RGBA `image-crop` sub-rect index bounds, zero-core-bloat namespace disjointness, exact cold-shell/reload budget arithmetic checks, and `ADMC v1`/`ADMF`/`ADMD`/ADMP I61-U60 bounds/consensus RRF/`SmolLM2` sparse-vocab/`audio_rt` LICM & delay-echo/crossfade monotonicity.
  - **Multi-target CLI (`touch_cli.aln`):** `init DIR [--name AppName]` (accessible starter app + `smoke.tape` + manifest), `pack APP.aln --target ios|android|web|all --out DIR [--name AppName] [--allow-a11y-warn]` (drop-in iOS SwiftPM package + `AMSwiftUIBridge.swift` + zero-VM Mach-O `.o`, Android Gradle/Compose AAR 16 KB-aligned CMake + 15 Java host classes + `AlienComposeBridge.kt` + ELF64 `.o`, and SRI-pinned Web/PWA dist with `sri-manifest.json`), `build --target ambc|aot-c11|ios-arm64|ios-sim|android-arm64|android-apk|wasm|all [--profile legacy|wave3|ui-v1] --release --aot-only [--direct-arm64] --a11y-strict` (`ios-arm64.o` `85,903 B` / `83.9 KiB`, `ios-sim.o` `PLATFORM_IOSSIMULATOR = 7` verified live under Apple `ld64 -Wl,-fatal_warnings` against Xcode iOS 27.1 Simulator SDK on iPhone 17 Pro / iOS 26.2 Simulator runtime, `android-arm64.o` `99,256 B` / `96.9 KiB`, `app.aot.wasm` `11,679 B` gz9, `64.80 KiB` / `66,357 B` cold shell with `17,900 B <= 17.50 KiB` `core-js`, `0` VM/reload/tape symbols; `--profile` requires `--direct-arm64` and emits `0`/`1`/`2` into `<prefix>_surface_profile`), `doctor`, `bench` (4/4 backends), fail-closed gesture-tape `replay [--expect-sig HEX]`, `symbolicate`, lexically scoped `a11y-lint --strict`, and `file:line:col` caret diagnostics with actionable fix hints (`fe/fe-format-diag`).

### Remaining Roadmap

- Physical iPhone / Pixel 120 Hz head-to-head device measurements against matched release SwiftUI, Jetpack Compose, Flutter, and React Native Fabric/Hermes builds.
- Core `src/xa_be_a64.aln` `libSystem`/`bionic` runtime backend integration for full standalone shared-library emission and full DWARF/dSYM unwinding integration.

---

## 10. Live 60 FPS `AlienPic` Showcase & High-FPS Capture Pipeline

The [`examples/alienpic/alienpic.aln`](../examples/alienpic/alienpic.aln) editorial 10,000-photo journal runs end-to-end on real Apple Silicon **iPhone 17 Pro** (`iOS 26.2`, SF Symbols + `UIVisualEffectView` glass) and **Android 15** (`SDK 35`, Material 3 bars + VectorDrawables), demonstrating three stages:

1. Virtualized 10K scroll across 240 bespoke alien photos (`40` per world across 6 alien locations) and 12 dedicated creator portraits in [`examples/alienpic/assets/`](../examples/alienpic/assets/).
2. GPU pinch-to-zoom (`1.0x -> 2.4x`), pan, and double-tap heart burst animation.
3. A 1-line live Native Light -> Native Dark hot reload mid-zoom preserving scroll, zoom, and like state.

![AlienPic vs Native SwiftUI (iOS 26.2): 50 FPS Live Capture](assets/touch-iteration-ios.gif)

![AlienPic vs Native Android 15: 50 FPS Live Capture](assets/touch-iteration-android.gif)

**Headline live-capture results (60 FPS continuous capture):**

- **iOS 26 (`iPhone 17 Pro` Apple Silicon M4 Pro Simulator, SF Symbols):**
  - **Touch->frame:** **0.024 ms** (`24.3 us`) p50 (`0.24 ms` / `242.8 us` max, 194 frames).
  - **10K scroll:** **0.21 ms** (`208.6 us`) p50 / **2.72 ms** (`2,723.2 us`) max (128 frames, **0.00%** 120 Hz jank).
  - **1-line live reload:** **5.58 ms** (`0.06 ms` inc compile + `0.02 ms` TCP push of `176 B` `AMDP v1` + `5.50 ms` synchronous `hotReloadDeltaAmdp` including full UIKit theme trait cascade) vs **1.48 s** (`1,481.6 ms`: `765.2 ms` warm `swiftc` + `296.9 ms` install + `419.4 ms` launch, **266x** faster, zero polling), preserving state (`2.4x` pinch zoom + likes).
- **Android 15 (`SDK 35` Emulator, Material 3):**
  - **Touch->frame:** **0.28 ms** (`277.0 us`) p50.
  - **10K scroll:** **0.45 ms** (`452.5 us`) p50.
  - **1-line live reload:** **1.28 ms** (`0.03 ms` inc compile + `0.32 ms` TCP push of `104 B` `AMDP v1` + `0.93 ms` `applyDeltaAmdp` + `hotReloadLive`) vs **5.91 s** SDK (**4,613x** faster), preserving state (`#13`, `2.4x`, `1285`).

<details>
<summary>Full 60 FPS AlienPic live capture breakdown (iOS 26 & Android 15)</summary>

- **iOS 26 (`iPhone 17 Pro` Apple Silicon M4 Pro Simulator, SF Symbols):**
  - **Touch->Frame (Pinch/Pan/Heart):** **0.024 ms** (`24.3 us`) p50 (`0.24 ms` max, 194 frames)
  - **Fast 10K Scroll:** **0.21 ms** (`208.6 us`) p50 / **2.72 ms** max (128 frames, **0.00%** 120 Hz jank)
  - **1-Line Live Reload vs. Native:** **5.58 ms** (`176 B` `AMDP` TCP push) vs. **1.48 s** warm SwiftUI rebuild + install + launch (**266x**)
  - **State After Edit:** **Preserved** (`2.4x` zoom + likes)
- **Android 15 (`SDK 35` Emulator, Material 3):**
  - **Touch->Frame (Pinch/Pan/Heart):** **0.28 ms** p50 (171 frames)
  - **Fast 10K Scroll:** **0.45 ms** p50 (106 frames)
  - **1-Line Live Reload vs. Native:** **1.28 ms** (`104 B` `AMDP` TCP push) vs. **5.91 s** SDK (**4,613x**)
  - **State After Edit:** **Preserved** (`#13`, `2.4x`, `1285`)

</details>

Reproduce and verify the committed 50 FPS GIFs, 60 FPS Full-HD compositor ([`bench/touch/render_iteration_video.c`](../bench/touch/render_iteration_video.c)), and JSON timings ([`iteration_timings_ios.json`](../bench/touch/iteration_timings_ios.json), [`iteration_timings_android.json`](../bench/touch/iteration_timings_android.json)):

```sh
build/alien-run bench/touch/render_iteration_gif.aln --check
build/alien-run bench/touch/render_iteration_gif.aln \
  --mp4-ios /path/to/alienpic_ios_60fps.mp4 \
  --mp4-android /path/to/alienpic_android_60fps.mp4
build/alien-run bench/touch/render_iteration_gif.aln --combine
```

---

## Using AlienMVC with AlienTouch (`mvc` + `touch`)

AlienTouch pairs directly with **[Universal AlienMVC](ALIEN-MVC-GUIDE.md)** so iOS, Android, and Web PWA clients share the same domain models, `Changeset` validators, canonical deep-link routes, and live `mvc-delta-v1` sync protocol as AlienWeb servers, Native Desktop apps, and AlienOS domains:

1. **AOT (`--out-obj`) and `wasm32-web` builds**:
   - Import `mvc.{core,changeset,schema,universal,sync}` (and shared `db.store` modules) directly alongside `touch.ui` / `touch.layout`.
   - Use `mvc.universal/defui-view` to author flat `:keyword` UI trees targeting `AM_PROFILE_UI_V1 = 2`, `mvc-caps->touch-mask` for explicit capability translation (keeping `CAP-DB-READ` strictly separate from `AM-CAP-STORAGE`), and `mvc.sync/SyncCursor` for gap-free delta sync.
2. **Standalone `.ambc` Pure Profile builds**: because `lib/touch/fe.aln` disallows modules, imports, generics, maps, and user macros, generate a self-contained monomorphic projection with:
   ```sh
   ./build/alien-mvc gen touch-schema Photo title:str caption:str likes:i64 --table-id 10 > photo_touch.aln
   ```
3. **Native Desktop reuse**: [`ext/touch/desktop/am_desktop_host.h`](../ext/touch/desktop/am_desktop_host.h) drives the exact same `AM_PROFILE_UI_V1` `.ambc` bytecode on desktop with the full 4-phase commit/recovery protocol.

See the **[AlienMVC User Guide (§9)](ALIEN-MVC-GUIDE.md#9-universal-alienmvc-alientouch-web-pwa-native-desktop--alienos)**, **[Alien App Builder Guide](ALIEN-APP-BUILDER-GUIDE.md)**, and the runnable **[Universal AlienPic Touch App](../examples/alienpic/mvc/touch_app.aln)**.
