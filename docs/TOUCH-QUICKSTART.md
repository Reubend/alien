# AlienTouch Quickstart & Production Shipping Guide

> **Evaluating AlienTouch for iOS or Android?** Read the **[AlienTouch Mobile FAQ](TOUCH-FAQ.md)** for objective answers on native views, hot reload vs. zero-VM AOT release builds, 120 Hz feeds, incremental adoption, hardware SDKs, and debugging.

Build one pure, strictly typed (`--strict-types --caps none`) mobile app in Alien and ship native UIKit on iOS, native Views on Android, and a zero-framework Wasm32 PWA on the Web.

## 1. Five-Minute First App

All commands below run from the repository root after building the Alien toolchain (`make build/alien-compiler build/alien build/alien-run`).

- **Check host prerequisites (Clang, Wasm, Android SDK, Xcode):**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln doctor
  ```
- **Scaffold a new multi-target project (accessible starter app, deterministic replay tape, manifest):**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln init /tmp/my_touch_app --name OrbitNotes
  ```
- **Run strict accessibility linting (WCAG / 44 pt touch targets / VoiceOver & TalkBack labels):**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln a11y-lint --strict /tmp/my_touch_app/app.aln
  ```
- **Replay a deterministic gesture tape against the freestanding C11 engine:**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln replay /tmp/my_touch_app/app.aln /tmp/my_touch_app/smoke.tape
  ```
- **Start live hot-reload development (`AMDP v1` incremental edits preserve live `State` across saves):**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln dev /tmp/my_touch_app/app.aln
  ```
- **Emit drop-in production packages for iOS, Android, and Web/PWA:**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln pack /tmp/my_touch_app/app.aln \
    --target all --out /tmp/orbit_dist --name OrbitNotes
  ```

## 2. Core App Structure & Production Form/Lifecycle APIs

Every AlienTouch app declares one root `(struct State ...)` and three pure functions: `(def init () -> State ...)`, `(def update ((s State) (ev Event)) ...)`, and `(def view ((s State)) ...)`. Side effects leave `update` purely as typed `Effect` records; syntax, type, schema, and purity errors report exact `file:line:col` carets and fix hints.

- **Layout & coordinates:** All layout geometry uses deterministic signed `Q4` fixed-point pixels (`16 = 1 pt`), `Q8` opacity/scale (`256 = 1.0x`), and packed `RGBA` colors so iOS, Android, and Web layout agree bit-for-bit without floating-point drift.
- **Text input, keyboard & IME (`AM_PROFILE_UI_V1`):**
  - `AM_PROP_INPUT_TYPE` (`30`, DSL `p-input-type`): `0` plain text, `1` email (disables autocapitalization/autocorrect on iOS, sets `type="email"` on Web), `2` numeric (`UIKeyboardTypeNumberPad`, `TYPE_CLASS_NUMBER`, `inputMode="numeric"`), `3` search, `4` password (`secureTextEntry`, `TYPE_TEXT_VARIATION_PASSWORD`, `type="password"`).
  - `AM_PROP_RETURN_KEY` (`31`, DSL `p-return-key`): `0` default, `1` done, `2` next, `3` search, `4` send (`UIReturnKeyType`, `EditorInfo.IME_ACTION_*`, `enterKeyHint`).
  - `AM_PROP_FOCUSED` (`32`, DSL `p-focused`): `0` blur, `1` focus (deferred safely when mounted off-window on iOS/Android).
  - Active CJK and dead-key IME compositions are shielded across iOS (`markedTextRange`), Android (`EditText` composing span), and Web (`compositionstart`/`compositionend` guard).
- **App lifecycle (`AM_EV_LIFECYCLE = 19`):**
  - Delivered as a singleton `flags=0` event (`node_id = 0`, `handler_id = 0`, stamped with `committed_code_epoch`) carrying `arg0`: `0` foreground, `1` background (flush local WALs / pause work), `2` memory warning, `3` system light theme, `4` system dark theme.
  - Native dispatch entrypoints: `am_ios_host_send_lifecycle` (iOS), `AlienTouchHost.sendLifecycle` (Android), and `host.lifecycle(k)` (Web).

## 3. Brownfield Integration (Existing Apps)

`touch_cli.aln pack --target all` produces self-contained drop-in directories with zero VM, reload, or dev-tape symbols compiled into release artifacts (`-DALIEN_TOUCH_RELEASE -DALIEN_TOUCH_AOT_ONLY`).

- **iOS (UIKit & SwiftUI via SwiftPM `ios/`):**
  - Add the generated `ios/` directory as a local Swift Package in Xcode (`AlienTouchCore` + `AlienTouchSwiftUI`).
  - Link `ios/Artifacts/<slug>_ios_arm64.o` (Direct ARM64 Mach-O zero-VM AOT object) in Other Linker Flags.
  - Mount `AMUIKitViewController` on `AM_PROFILE_UI_V1` and register optional native SwiftUI escape-hatch views via `AMSwiftUIBridge.register(on:kind:content:)` (Swift 6 strict-concurrency verified).
- **Android (Views & Jetpack Compose via Gradle/AAR `android/`):**
  - Include the generated `android/` module in `settings.gradle`; `build.gradle` enables `com.android.library`, `org.jetbrains.kotlin.android`, Jetpack Compose, `minSdk 29`, `compileSdk 35`, and `arm64-v8a` with 16 KB ELF page-size alignment (`-Wl,-z,max-page-size=16384`).
  - `src/main/cpp/CMakeLists.txt` compiles the freestanding C11 core and `am_jni_bridge.c` against `Artifacts/<slug>_android_arm64.o`.
  - Mount `AlienTouchHost` and register optional native Composable views via `AlienComposeBridge.register(...)`.
- **Web / PWA (`web/`):**
  - Deploy `web/` directly to any static HTTPS host (`index.html`, `boot.mjs`, `alien_touch_web.mjs`, `alien_touch_core.wasm`, `app.aot.wasm`, `manifest.webmanifest`, `sw.js`, `sri-manifest.json`).
  - `index.html` pins `alien_touch_web.mjs` and `boot.mjs` with `integrity="sha256-..." crossorigin="anonymous"`, `boot.mjs` verifies both Wasm fetches via Subresource Integrity, and `sw.js` precaches the exact versioned asset set.
- **Standalone zero-Alien-runtime SwiftUI & Jetpack Compose Eject (`--target swiftui|compose --mode eject`):**
  - Emit a self-contained Swift 6 + SwiftUI (SwiftPM + XcodeGen) or Kotlin + Jetpack Compose Material 3 (Android SDK 35 Gradle KTS) project with zero Alien runtime dependency:
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln build /tmp/my_touch_app/app.aln \
    --target swiftui --mode eject --app-name OrbitNotes --out /tmp/orbit_swiftui
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln build /tmp/my_touch_app/app.aln \
    --target compose --mode eject --app-name OrbitNotes --package com.example.orbitnotes --out /tmp/orbit_compose
  ```
  - See [Native SwiftUI & Compose Codegen Guide](TOUCH-NATIVE-CODEGEN.md) for headless parity, atomic no-replace/--force publishing, and benchmark figures.

## 4. Crash Symbolication & Debugging

Every `touch_cli.aln build` and `touch_cli.aln pack` emits a compact `app.linemap.tsv` source table (compiled into `16 B` binary `AotLineEntry` records in memory) alongside the compiled AOT artifact.

- **Resolve a production AOT trap `(fn_id, pc_offset)` back to source `file:line`:**
  ```sh
  ./build/alien-run --lib-dir lib examples/touch/touch_cli.aln symbolicate /tmp/orbit_dist/web/app.linemap.tsv 1 0
  ```
- **Inspect live state, layout boxes, 120 Hz physics, and 64-turn `AmDevTape` history:**
  - Start `examples/touch/touch_dev_daemon.aln --inspect` during development for the local zero-CDN DevTools HUD (compiled out completely in release builds with `0 B` overhead).

## 5. Production Release Checklist

Before shipping to the App Store, Google Play, or production Web:

- **Accessibility:** `touch_cli.aln a11y-lint --strict <APP.aln>` passes with `0` findings.
- **Deterministic replay:** `touch_cli.aln replay <APP.aln> smoke.tape --expect-sig <HEX>` passes with exact patch digest parity.
- **Zero-VM release audit:** Built via `touch_cli.aln pack` or `build --release --aot-only` with `0` VM, hot-reload, or dev-tape symbols (`am_reload_*`, `am_dev_tape*`, `am_vm_invoke` absent).
- **Android 16 KB page alignment:** Verify `CMakeLists.txt` links with `-Wl,-z,max-page-size=16384` (required by Google Play on Android 15+).
- **Web security & Mobile Safari verification:** Confirm `sri-manifest.json` digests match deployed files, strict CSP (`script-src 'self' 'wasm-unsafe-eval'`, zero inline script) is active, and the live bundle boots cleanly with zero horizontal overflow in iOS Mobile Safari.
- **Keep optional pillars opt-in:** Use `lib/touch/bridges.aln` (`touch.bridge.{db,ml,audio,media}.v1`) only when needed so core UI bundles stay minimal (`0 B` core bloat).

## Related Documentation

- [AlienTouch Architecture & Reference](TOUCH.md)
- [Direct ARM64 AOT & Product Widgets Spec](TOUCH-WAVE3.md)
- [AlienPic Showcase & Studio](../examples/alienpic/README.md)
- [CLI & Tooling Reference](cli-and-tooling.md)
- [Verification & Security](verification-and-security.md)
