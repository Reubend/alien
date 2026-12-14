# AlienTouch Mobile FAQ

Objective engineering answers for iOS (`UIKit` / `SwiftUI`) and Android (`Views` / `Jetpack Compose`) developers evaluating [AlienTouch](TOUCH.md) alongside first-party native toolkits, React Native, and Flutter. Every performance figure below comes from checked-in benchmarks ([`bench/touch/head_to_head_report.json`](../bench/touch/head_to_head_report.json), [`bench/touch/app_shootout_report.json`](../bench/touch/app_shootout_report.json)) and live simulator/emulator captures ([`iteration_timings_ios.json`](../bench/touch/iteration_timings_ios.json), [`iteration_timings_android.json`](../bench/touch/iteration_timings_android.json)).

For hands-on setup and CLI commands, see the [AlienTouch Quickstart & Production Shipping Guide](TOUCH-QUICKSTART.md). For binary wire specs and formal verification details, see the [AlienTouch Architecture Guide](TOUCH.md).

## Contents

1. [Native Views vs. Custom Canvas & New OS Features](#1-native-views-vs-custom-canvas--new-os-features)
2. [Hot Code Reload, Dev Bytecode VM, Release Overhead & App Store Compliance](#2-hot-code-reload-dev-bytecode-vm-release-overhead--app-store-compliance)
3. [How Language Semantics Enable Safe, State-Preserving Hot Reload](#3-how-language-semantics-enable-safe-state-preserving-hot-reload)
4. [120 Hz Interactive Gestures, Animations & Large Variable-Height Feeds](#4-120-hz-interactive-gestures-animations--large-variable-height-feeds)
5. [Incremental Adoption Inside Existing Large iOS and Android Apps](#5-incremental-adoption-inside-existing-large-ios-and-android-apps)
6. [Hardware & Platform SDKs (Camera, Metal/Vulkan, VoIP, Background Tasks, Keychain/Keystore, Billing)](#6-hardware--platform-sdks-camera-metalvulkan-voip-background-tasks-keychainkeystore-billing)
7. [Debugging, Profiling & Crash Symbolication](#7-debugging-profiling--crash-symbolication)
8. [Objective Decision Guide: When AlienTouch Fits vs. Staying 100% Swift/Kotlin](#8-objective-decision-guide-when-alientouch-fits-vs-staying-100-swiftkotlin)

---

## 1. Native Views vs. Custom Canvas & New OS Features

### Does AlienTouch draw its own custom canvas (like Flutter), or render real platform views?

AlienTouch renders **real native platform views** on both mobile operating systems rather than re-implementing widgets on a custom GPU canvas:

- **iOS (`ext/touch/ios/`):** [`am_ios_reconciler.c`](../ext/touch/ios/am_ios_reconciler.c) validates binary `AMBP v1` patches and drives [`AMUIKitHost.m`](../ext/touch/ios/AMUIKitHost.m), which mounts native `UIKit` controls (`UIScrollView`, `UILabel`, `UIButton`, `UITextField`, `UISwitch`, `UIImageView`, and native `UISheetPresentationController` sheets) with `CATransaction` batching and Core Animation compositing. Navigation pushes and pops use a host-managed Core Animation stack ([`AMUIKitHostPresent.h`](../ext/touch/ios/AMUIKitHostPresent.h)) rather than `UINavigationController`.
- **Android (`ext/touch/android/`):** [`am_jni_bridge.c`](../ext/touch/android/am_jni_bridge.c) and [`AndroidViewBackend.java`](../ext/touch/android/sdk/java/com/alien/touch/sdk/AndroidViewBackend.java) mount real Android Material 3 views (`AlienLayoutViewGroup`, pooled drawables, native scroll containers, inputs, and dialogs).
- **What stays authentic out of the box:** native scroll deceleration and bounce physics, platform IME composition and default spellcheck, Dynamic Type / font scaling, VoiceOver, TalkBack, and GPU-composited native transitions.

### What happens when Apple or Google ships a brand-new OS UI capability?

This is an honest trade-off of any cross-platform view abstraction:

- AlienTouch's core protocol ([`ext/touch/core/am_protocol.h`](../ext/touch/core/am_protocol.h)) defines 12 portable UI primitives (`AM_VIEW_BOX` through `AM_VIEW_SPACER`) plus an explicit native escape hatch (`AM_VIEW_NATIVE`, kind 12).
- Several platform-specific UI details are not automatically available in portable `.aln` code:
  - Explicit autofill and password-manager hints (`UITextContentType` on iOS, `autofillHints` on Android) are not yet exposed as portable view props (only the OS's default heuristics on native text fields apply today).
  - On iOS, because navigation is host-managed rather than backed by `UINavigationController`, system navigation bars, large collapsing titles, and interactive edge-pan pop gestures are not provided automatically unless you embed screens inside a native `UINavigationController`.
  - Brand-new OS surfaces (iOS Widgets, Live Activities, App Intents, newly introduced sheet detents, or platform-specific Material components) require either a thin binding in the native host shell (`AMUIKitHost.m` / `AndroidViewBackend.java`) or mounting the native view directly inside an `AM_VIEW_NATIVE` slot using Swift/SwiftUI or Kotlin/Compose.

---

## 2. Hot Code Reload, Dev Bytecode VM, Release Overhead & App Store Compliance

### How does hot code reload work on both iOS and Android without JIT?

During development, AlienTouch compiles your `.aln` screen into **verified `AMBC v1` fixed-frame register bytecode** (`lib/touch/bc_emit.aln`) and executes it inside a small freestanding C11 interpreter ([`ext/touch/core/am_vm.c`](../ext/touch/core/am_vm.c)):

- **Zero `W^X` JIT:** Because the dev engine interprets verified register bytecode rather than generating executable machine code at runtime, it runs identically on iOS devices/simulators, Android devices/emulators, and WebAssembly without special entitlements.
- **Incremental delta pushes:** On file save, the dev daemon emits compact **`AMDP v1`** binary deltas (**104 B-820 B**, verified byte-exact by `am_bc_apply_delta`) over a persistent TCP connection (`AMDV`), applying updates directly to the running host while keeping scroll position and app state intact.
- **Measured save-to-frame iteration times (live simulator/emulator captures):**
  - **iOS 26.2 Simulator (M4 Pro, 10,000-photo `AlienPic`):** **5.58 ms** end-to-end stateful hot reload (`0.06 ms` compile + `0.02 ms` TCP push of `176 B AMDP` + `5.50 ms` device apply), **265.5x faster** than a SwiftUI warm rebuild, install, and cold relaunch (`1,481.6 ms`, which discards state). On Apple Silicon M1 iOS 26.2, batched `AMUIKitHost.m` reloads reach **2.12 ms cold / 0.76 ms warm / 0.12 ms same-theme** for a `104 B AMDP` edit.
  - **Android 15 Emulator (SDK 35, Material 3, 10,000-photo `AlienPic`):** **1.28 ms** end-to-end stateful hot reload (`0.03 ms` compile + `0.32 ms` push of `104 B AMDP` + `0.93 ms` apply), **4,613x faster** than a native javac/d8/APK-sign rebuild, `adb install`, and cold relaunch (`5,905.2 ms`, which discards state).
  - **Baseline note:** Those `265.5x` and `4,613x` multipliers measure full native warm rebuild, install, and relaunch cycles (which reset app state). They are not direct comparisons against Xcode Previews, Jetpack Compose Live Edit, or Android Studio Apply Changes, which handle narrow UI edits without full relaunches when applicable.

### Does the bytecode VM ship in production or risk App Store rejection?

No. **Release builds strip the VM and every reload symbol completely at compile time:**

- Compiling for production with `--release --aot-only` (`-DALIEN_TOUCH_RELEASE -DALIEN_TOUCH_AOT_ONLY`) excludes `am_vm.c`, `am_reload.c`, `am_app_hot_reload`, dev tape code, and JNI `nativeHotReload` completely.
- Your application logic compiles ahead of time into static **ARM64 Mach-O (iOS)** or **ARM64 ELF `.so` (Android)** machine code linked straight into the app binary, carrying **0% VM execution overhead** and **0 dynamic code loading paths**, designed to align with Apple App Store Guideline 2.5.2 and Google Play's dynamic-code policies (no interpreter or downloaded executable code in release builds).
- A release symbol audit (`zero_vm_symbols_audit: PASS`) verifies that zero VM, reload, or dev-tape symbols exist in stripped release binaries:
  - **Android ARM64 release `.so` (`-Os --gc-sections`, 16 KiB page aligned):** **`87.6 KiB`** (`89,752 B`) core runtime (`24.4%` smaller than the **`115.9 KiB`** / `118,648 B` VM-enabled release `.so`), and **`167.3 KiB`** (`171,344 B`) including the full 42-function `AlienPic` app.
  - **iOS ARM64 release Mach-O (`-Os -Wl,-dead_strip`):** **`329.7 KiB`** (`337,632 B`) stripped binary including the full `AlienPic` app; **`119.5 ms`** median cold-start TTFF (**1.49x faster** than SwiftUI) and **`19.38 MiB`** peak physical footprint (**60.6% lower** than SwiftUI).

### How much faster and smaller is Release AOT compared to Dev VM and JS-bridge engines?

Measured on the `W1` benchmark suite in [`bench/touch/head_to_head_report.json`](../bench/touch/head_to_head_report.json) (identical FNV-1a trace `6c1e8d2ff7c86d80` across all Alien and JS-boundary arms):

- **Execution latency (`W1`, core turn):**
  - **Alien AOT Release:** **`111.05 us`** p50 / **`132.96 us`** p99 (`115.95 us` p50 / `157.65 us` p99 end-to-end), **2.13x faster** p50 and **2.20x faster** p99 than **Alien Dev VM** (`236.56 us` p50 / `292.81 us` p99).
  - **Comparison to V8 JS-boundary engines:** Alien AOT Release is **2.29x faster** p50 and **4.89x faster** p99 than **V8 JIT JS-boundary** (`254.55 us` p50 / `650.78 us` p99), and **22.8x faster** p50 / **25.9x faster** p99 than **V8 JIT-less JS-boundary** (`2,537.39 us` p50 / `3,449.09 us` p99, approximating iOS non-JIT JS execution, though Hermes on iOS uses a bytecode interpreter rather than V8 JIT-less).
- **Pre-allocated static memory slab tiers (Zero-VM AOT-Only vs. Dev/VM Release):**
  - `AM_SLAB_WIDGET`: **`614.3 KiB`** (`629,056 B`) AOT-only vs **`886.8 KiB`** (`908,096 B`) with VM (`-30.7%`).
  - `AM_SLAB_COMPACT`: **`1.99 MiB`** (`2,086,208 B`) AOT-only vs **`2.94 MiB`** (`3,086,144 B`) with VM (`-32.4%`).
  - `AM_SLAB_FEED`: **`4.89 MiB`** (`5,129,536 B`) AOT-only vs **`6.14 MiB`** (`6,440,768 B`) with VM (`-20.4%`).
  - `AM_SLAB_MAX`: **`94.56 MiB`** (`99,157,312 B`) AOT-only vs **`110.44 MiB`** (`115,803,968 B`) with VM (`-14.4%`).

---

## 3. How Language Semantics Enable Safe, State-Preserving Hot Reload

### Why is hot reload in AlienTouch predictable across edits?

Mutable object graphs make live code replacement tricky because closures, hidden singletons, or partially migrated references can survive across reloads. AlienTouch avoids those failure modes by enforcing a strict pure-value UI contract:

- **Checked pure UI profile (`lib/touch/fe.aln`):** App logic runs under `--strict-types --caps none` with pure-value immutable `State` and explicit `(update state event)` and `(view state)` entrypoints. Closures inside `State`, unordered maps, and hidden mutable globals are rejected statically by the frontend.
- **Canonical `AMST v1` state snapshots:** Before swapping bytecode, the runtime serializes the committed `State` into `AMST v1` (copying all live strings out of retiring bytecode string pools). Traversal is strictly bounded by depth and size caps; exceeding a cap returns `AM_ERR_STATE_TOO_LARGE` transactionally without disturbing the running screen.
- **Schema verification and structural migration:** The runtime verifies the incoming `AMBC v1` module (36-opcode fixed-frame ISA, register bounds, capability subset check) and compares canonical schema descriptors. With `AM_RELOAD_FLAG_AUTO_MIGRATE`, adding, removing, or reordering fields in `State` migrates live values structurally by field name without resetting mounted views. Any verification error leaves the previous valid code and state untouched and surfaces a non-destructive dev HUD overlay.
- **Honest trade-off:** That determinism comes directly from a restricted programming model. Because `State` cannot hold closures, reference-counted service handles, or arbitrary mutable singletons, developers must model stateful resources explicitly as data IDs and side-effect commands rather than capturing objects directly in view closures.
- **Same model on the server:** Alien applies the same explicit-state hot-reload discipline to tail-recursive server actors in [`lib/acr_reload.aln`](../lib/acr_reload.aln) (see the [ACR Concurrency Guide](ACR.md)).

---

## 4. 120 Hz Interactive Gestures, Animations & Large Variable-Height Feeds

### How does AlienTouch hit 120 Hz frame budgets without a JavaScript bridge?

At 120 Hz, each frame has an **`8.33 ms`** total budget across event dispatch, layout, diffing, and GPU commit.

- **Direct C-ABI ARM64 calls in Release AOT:** There is no JS VM, no JSON serialization bridge, and no asynchronous bridge queue. On the 10,000-photo `AlienPic` interactive pinch turn (update + layout + diff + wire apply), Zero-VM AOT runs in **`34.14 us` p50** (`0.41%` of an `8.33 ms` frame) / **`51.43 us` p99** (`0.62%` of an `8.33 ms` frame). Compared to a V8 JSON-bridge arm (`22.49 us` p50 / `132.0 us` p99), V8 JIT is faster at median (`1.52x`), while Alien Zero-VM AOT cuts the **p99 tail latency by 2.57x** (`51.43 us` vs `132.0 us`).
- **Dedicated 120 Hz animation engine:** `AmAnimEngine` runs spring and interpolation ticks directly in native code (`CADisplayLink` on iOS with `0%` idle CPU; per-slot `tickPhysics` on Android). Stepping **64 simultaneous 120 Hz springs** takes **`5.91 us` p50 / `6.93 us` p99** (`0.071%` of an `8.33 ms` frame).
- **Intra-frame scroll fast path & live simulator/emulator captures:**
  - `AM_VIEW_SCROLL_VIEW` smooth scroll takes **`0.24 us`** p50 in C11 (`183.3x` faster than full layout rebuild `43.99 us`).
  - Live **iOS 26.2 Simulator (M4 Pro, 10,000-photo 120 Hz scroll):** **`0.21 ms`** (`208.6 us`) p50 / **`2.72 ms`** max (**40x** under the `8.33 ms` 120 Hz budget, `0.00%` jank); interactive gesture frames run at **`24.3 us`** p50 / **`242.8 us`** max.
  - Live **Android 15 Emulator (SDK 35, 10,000-photo 60 FPS scroll):** **`0.45 ms`** (`452.5 us`) p50 (**18.4x** under `8.33 ms`; **`8.46 ms`** max on software-emulated host); interactive gesture frames run at **`277.0 us`** p50 / **`10.26 ms`** max (exceeding an `8.33 ms` 120 Hz slice on worst-case emulator frames).

### How are large variable-height feeds measured without frame drops?

- **Window-relative `AM_VIEW_LAZY_LIST` virtualization:** Core only invokes `render-row(state, list_id, idx)` for the visible viewport window plus overscan, keeping per-frame work O(visible rows) regardless of whether the backing dataset has 100 or 100,000 rows.
- **Batched native text measurement (`AMMQ v1` / `AMMR v1`):** Rather than bouncing across FFI once per string, layout caches measured text metrics and emits uncached strings in batched `AMMQ` requests (up to `512` strings per batch, generation-tagged with `measure_env_gen` so font-scale or rotation changes cleanly discard stale measurements).
- **Honest trade-offs to watch:**
  - **Complex velocity-coupled multi-gesture choreography** (for example, nested scroll views handing off live momentum seamlessly into a custom spring-driven full-screen media transition) can require tighter synchronous coordination with `UIGestureRecognizer` / `NestedScrollingParent3` than a purely declarative event loop provides; placing that specific interactive surface inside a thin native `AM_VIEW_NATIVE` host keeps gesture handoff crisp.
  - **Dense, variable-height feeds with heavy multi-style spanned rich text on low-end Android devices** still depend on Android's native `StaticLayout` text shaping cost during cold cache misses (`TextMeasureCache` amortizes repeat measurements, while worst-case first-scroll shaping remains bounded by the platform text engine).

---

## 5. Incremental Adoption Inside Existing Large iOS and Android Apps

### Do we have to rewrite our app, or can we adopt AlienTouch one screen at a time?

AlienTouch is designed for **bidirectional incremental embedding** inside existing native apps:

- **Embed AlienTouch screens inside existing native navigation:**
  - **iOS:** Mount `AMUIKitViewController` directly inside any existing `UINavigationController`, `UITabBarController`, or SwiftUI view hierarchy via [`AMSwiftUIBridge.swift`](../ext/touch/ios/swiftui/AMSwiftUIBridge.swift) (verified under Swift 6 strict concurrency). `touch_cli.aln pack --target ios` emits a drop-in SwiftPM package.
  - **Android:** Mount `AlienTouchHost` inside any existing `Activity`, `Fragment`, or Jetpack Compose screen via [`AlienComposeBridge.kt`](../ext/touch/android/compose/AlienComposeBridge.kt). `touch_cli.aln pack --target android` emits a 16 KiB-aligned Gradle/CMake AAR module.
- **Embed existing native widgets inside AlienTouch screens:** Use `AM_VIEW_NATIVE` to mount existing UIKit, SwiftUI, Android View, or Jetpack Compose components inside an AlienTouch layout tree. Registries (`AlienNativeRegistries` on Android, `AMSwiftUIBridge.register(on:kind:content:)` on iOS) are default-deny per host instance and communicate through typed `AM_EV_NATIVE_EVENT` events and `AM_EFF_NATIVE` effects.
- **Or eject to standalone zero-Alien-runtime SwiftUI / Jetpack Compose source:** If a team wants pure Swift 6 + SwiftUI or Kotlin + Jetpack Compose Material 3 source with zero Alien runtime dependency, run `touch_cli.aln build APP.aln --target swiftui|compose --mode eject` (`examples/touch/emit_swift.aln` / `emit_kotlin.aln`). See the [Native SwiftUI & Compose Codegen Guide](TOUCH-NATIVE-CODEGEN.md) for parity guarantees and release binary sizes.
- **Honest integration considerations for large existing codebases:**
  - Adopting AlienTouch screen-by-screen means building and maintaining thin typed bridges to your app's existing networking client, authentication/session layer, analytics/logging pipeline, and feature-flag system.
  - That bridge layer stays small when screens communicate via coarse-grained domain commands (`AM_EFF_NATIVE`) rather than mirroring dozens of fine-grained native singletons across the boundary.

---

## 6. Hardware & Platform SDKs (Camera, Metal/Vulkan, VoIP, Background Tasks, Keychain/Keystore, Billing)

### How should we handle hardware-heavy and OS-privileged SDKs?

Keep hardware-bound and OS-privileged APIs in thin, idiomatic **Swift** and **Kotlin** rather than trying to wrap every platform framework inside a portable UI DSL:

- **What belongs in thin native Swift/Kotlin adapters:** `AVFoundation` / `CameraX` capture sessions, custom Metal or Vulkan render pipelines, `CallKit` / `ConnectionService` VoIP integration, `BGTaskScheduler` / `WorkManager` background execution, iOS Keychain / Android Keystore biometric custody, and StoreKit 2 / Google Play Billing flows.
- **How they connect cleanly to AlienTouch:** Native view surfaces (camera preview, video player, map, Metal/Vulkan view) mount in an `AM_VIEW_NATIVE` leaf slot; asynchronous OS operations (purchase confirmation, biometric sign, background upload) trigger via `AM_EFF_NATIVE` and deliver typed results back through `AM_EV_NATIVE_EVENT` (or standard C FFI).
- **What can move into shared pure Alien alongside UI:** Once raw frames, encrypted blobs, or records cross into pure logic, Alien ships zero-dependency cross-platform modules for the compute-heavy layers that native apps typically duplicate across C++/Swift/Kotlin:
  - Offline crash-safe storage & vector/FTS search ([`AlienDB Mobile`](ALIEN-DB-MOBILE-GUIDE.md))
  - Pure image codecs & camera pixel pipelines ([`Alien Mobile Media`](MEDIA-GUIDE.md))
  - Constant-time cryptography (`lib/crypto.aln`) and on-device ML inference (`lib/ml_mobile/`)

---

## 7. Debugging, Profiling & Crash Symbolication

### How do Xcode Instruments, Android Studio Profiler, Perfetto, and crash symbolication work?

- **Standard native binaries and profilers (C11 AOT path):** Because C11 AOT builds compile through Clang/Xcode (iOS) and Android NDK (Android) into ordinary ARM64 Mach-O and ELF `.so` libraries, native symbols and Clang-generated DWARF/dSYM tables work directly in **Xcode Instruments**, **LLDB**, **Xcode Organizer**, **Android Studio Profiler**, and **Perfetto** without custom VM profilers.
- **Compact source line maps & offline deterministic replay:**
  - AlienTouch emits compact `16 B/site` `O(log N)` source line maps (`app.linemap.tsv`) that resolve function IDs and offsets via `touch_cli.aln symbolicate` ([`TOUCH-QUICKSTART.md`](TOUCH-QUICKSTART.md)).
  - Deterministic event-tape recording and fail-closed replay (`touch_cli.aln replay --expect-sig HEX`) let engineers reproduce state-dependent UI bugs identically on a laptop without needing to recreate device timing manually.
- **Bounded, predictable slab memory:** All runtime state, layout trees, and patch buffers live inside pre-allocated static slabs (`AM_SLAB_WIDGET`..`AM_SLAB_MAX`) with no background or stop-the-world heap GC. Each state-changing turn runs a bounded two-space copy of live `State` inside the slab ([`ext/touch/core/am_rt_gc.h`](../ext/touch/core/am_rt_gc.h), already included in the measured turn latencies), while the scroll fast path and animation ticks allocate nothing.
- **Honest limitations today:**
  - **Direct zero-Clang ARM64 AOT (`--direct-arm64`):** Emits standalone Mach-O/ELF `.o` files in microseconds (`11 us` Mach-O / `18 us` ELF in-process p50) and uses `app.linemap.tsv` / `touch_cli.aln symbolicate`; full native DWARF/dSYM stack-unwinding integration for the direct ARM64 backend is still on the [remaining roadmap](TOUCH.md#remaining-roadmap).
  - **IDE ergonomics:** First-party Swift (Xcode) and Kotlin (Android Studio) still offer richer autocomplete, automated refactoring, and inline debugger UX than Alien's younger toolchain. For code review and onboarding, [`alien-render`](cli-and-tooling.md) renders `.aln` modules into idiomatic Swift and Kotlin views so reviewers unfamiliar with S-expressions can inspect changes cleanly.

---

## 8. Objective Decision Guide: When AlienTouch Fits vs. Staying 100% Swift/Kotlin

### When AlienTouch is a strong fit

- **Shared product surfaces across iOS, Android, and Web/PWA:** Teams maintaining feature-parity screens across two or three platforms that want genuine UIKit and Android Views (not custom canvas widgets) from one codebase.
- **High-churn UI iteration without sacrificing native release performance:** Workflows that benefit from sub-6 ms stateful hot reload during development (`265x-4,613x` faster than full native rebuild+relaunch cycles) while shipping `0%` VM overhead in release AOT binaries.
- **Tight binary size, memory, and cold-start budgets:** Apps where an `87.6 KiB` Android core `.so`, `329.7 KiB` stripped iOS Mach-O app binary, `19.38 MiB` peak iOS footprint (`60.6%` less RAM than SwiftUI on `AlienPic`), or `64.8 KiB` (`66,357 B`) gzipped Web/PWA cold shell materially matters.
- **High-assurance shared state and logic:** Teams that value compile-time capability confinement (`--caps none`), deterministic replay testing, and machine-checked Lean 4 verification (`510` public theorems verified via `make verify-touch`).

### When staying 100% Swift/Kotlin makes more sense

- **Single-platform apps:** If you only ship on iOS or only on Android, adding a cross-platform layer brings bridge overhead with no cross-platform reuse payoff.
- **Day-zero OS surface adoption:** Apps centered around platform-exclusive extensions (Widgets, Live Activities, App Intents, CarPlay, watchOS, Wear OS, visionOS) where every feature depends directly on the newest Apple or Google SDKs.
- **Hardware-dominant apps with thin UI:** Pro camera/video editors, custom Metal/Vulkan graphics apps, or low-level BLE/VoIP utilities where 80%+ of engineering effort lives inside platform hardware SDKs.
- **Mature native design systems with zero parity pressure:** Organizations with dedicated iOS and Android teams already productive in SwiftUI/UIKit and Jetpack Compose that value first-party IDE refactoring, previews, and hiring ecosystems over sharing UI code.
