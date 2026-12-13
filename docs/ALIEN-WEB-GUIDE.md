<p>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/alien-web-banner-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="assets/alien-web-banner-light.svg">
    <img src="assets/alien-web-banner-light.svg" alt="AlienWeb: High-Performance Verified Web Stack" width="440">
  </picture>
</p>

# AlienWeb User Guide (`web`)

AlienWeb is an opt-in web stack built on [ACR](ACR.md). Use the same typed request and response values for a JSON API, server-rendered HTML, or HTTP-encapsulated RPC, served over HTTP/1.1, TLS 1.3 + HTTP/2 or HTTP/3 over QUIC.

The native server and wire codecs are written in Alien and need no C library or reverse proxy. The browser client uses an Alien Wasm codec and a small JavaScript transport bridge.

Pure modules add JWT, CSRF, PKCE and rate limiting, streaming multipart uploads, byte ranges with precompressed variants, and W3C Trace Context with Prometheus metrics and health probes.

This guide describes the checked-in APIs. The [design](ALIEN-WEB-DESIGN.md) also describes proposed integrations and protocols that are not turnkey in the current implementation.

## Quick Start: HTTP/1.1, JSON, and HTML

Run from the repository root on Linux with `build/alien` available. See the [repository quickstart](../README.md#quickstart) if you need to build the compiler first. Save this as `web-demo.aln`:

```lisp
(import result :as res)
(import web.types :as web)
(import web.router :as route)
(import web.html :as html)
(import web.server :as server)

;; Compile routes once, then serve escaped HTML and a JSON endpoint.
(def xa-cli-main () -> i64 (!io !fs-ro !actors)
  (match (route/router-build
           (list (route/make-routespec "GET" "/" 1)
                 (route/make-routespec "GET" "/api/users/:id<i64>" 2)))
    ((res/Err e) (print (web/web-err-msg e)) 1)
    ((res/Ok routes)
     (match (server/web-server-start 0
              (lambda ((req web/WebReq) (env web/ReqEnv)) -> web/WebResp
                (match (route/router-match-with-head routes (web/webreq-method req) (web/webreq-path req))
                  ((route/RouteHit m)
                   (if (fx= (route/routematch-id m) 1)
                     (web/resp-html-safe 200 nil (html/html-render-safe
                       (html/h-el 'h1 nil (list (html/h-text "Hello <AlienWeb>")))))
                     (web/resp-json 200 (cat "{\"id\":\"" (cdr (at (route/routematch-params m) 0)) "\"}"))))
                  ((route/RouteMethodNotAllowed allow)
                   (web/resp-with-header (web/resp-text 405 "Method Not Allowed") "allow" allow))
                  ((route/RouteNotFound) (web/resp-text 404 "Not Found")))))
       ((res/Err e) (print e) 1)
       ((res/Ok srv)
        (print (cat "Listening on port " (str (server/web-server-port srv))))
        (recv-match ('stop 0)))))))
```

```bash
./build/alien --acr --strict-types --lib-dir lib --file web-demo.aln --out-elf web-demo
ALIEN_ACR_WORKERS=4 ./web-demo
```

Port `0` chooses a free loopback port. In another terminal, set `PORT` to the printed number, then try:

```bash
curl -fsS "http://127.0.0.1:$PORT/"
# <h1>Hello &lt;AlienWeb&gt;</h1>
curl -fsS "http://127.0.0.1:$PORT/api/users/42"
# {"id":"42"}
curl -fsSI "http://127.0.0.1:$PORT/"
# 200, no body
curl -si -X POST "http://127.0.0.1:$PORT/api/users/42"
# 405, Allow: GET
```

Stop the demo with Ctrl+C. [`web-server-start`](../lib/web/server.aln) creates four `SO_REUSEPORT` listeners by default, with one acceptor actor per listener, so it is not necessary to run four processes.

The handler itself is pure; the server owns networking, time and actor lifecycle. In a longer-running application, keep the handle and use `web-server-stop` to request shutdown of the acceptors.

## Typed Routing and Canonical Paths

[`web.router`](../lib/web/router.aln) compiles a list of method, pattern and handler-ID triples at startup. Dispatch returns a `RouteHit` with the ID and captured strings, `RouteMethodNotAllowed` with an `Allow` value, or `RouteNotFound`.

The router does not invoke your handler or rewrite the request. The quick start dispatches by ID; the digit-only constraint is what makes its direct JSON interpolation safe. Use a JSON encoder for general strings.

- **`/users/me`:**
  - **Matches:** Exact literal path
  - **Captures:** None
- **`/users/:id<i64>`:**
  - **Matches:** One segment of 1 to 18 ASCII digits
  - **Captures:** `id` as a string, not an integer
- **`/users/:slug` or `/users/:slug<str>`:**
  - **Matches:** One nonempty segment
  - **Captures:** `slug` as a string
- **`/static/*path`:**
  - **Matches:** A trailing path such as `/static/css/app.css`
  - **Captures:** `path` as `css/app.css`

Exact routes take precedence over parameter routes, which take precedence over wildcard routes when both match. The builder rejects duplicate routes and ambiguous sibling parameter patterns for the same method.

`router-match-with-head` tries an explicit `HEAD` route, then falls back to `GET`; the server suppresses the body for `HEAD`.

Pass the path without the query string. Paths with `//`, literal `.` or `..` segments, or a trailing slash other than `/` are rejected before route selection, not redirected.

This is not a filesystem safety check or a URL decoding API. Don't decode a wildcard into a filename; use a startup asset manifest instead. To see a literal dot segment reach the router (curl otherwise removes it):

```bash
curl --path-as-is -si "http://127.0.0.1:$PORT/api/./users/42"
# 404
```

The [pure web suite](../tests/web/pure_web_test.aln) has runnable route registrations for all four forms, precedence, and conflict checks.

## Safe Server-Rendered HTML

[`web.html`](../lib/web/html.aln) exposes the `SafeHtml` type, but not its constructor. `RespHtml` requires that type, so an ordinary string cannot be passed to this response variant. Escaping and checks on dynamic values happen at render time.

This version uses constructors rather than an HTML template macro. Treat rendered values as opaque and use them unchanged: the current boxed representation is not a security boundary against application code that deliberately manipulates struct fields with generic vector operations.

- **`h-text`:** Literal text, including untrusted user input. The renderer escapes it.
- **`h-el`:** An element with a symbol tag, typed attributes and child nodes. Tags and attributes are allowlisted.
- **`h-frag`:** A list of sibling nodes without a wrapper tag.
- **`h-json-script`:** Non-executable JSON data with a reserved `aw-` ID. JSON is validated and script-sensitive characters are escaped.
- **`h-bootstrap`:** An external script looked up by asset symbol in an operator-owned `ScriptManifest`. Only approved local URLs and a valid CSP nonce are accepted.

The closed `HtmlNode` ADT has no raw HTML branch. Use `html-render-safe` with `resp-html-safe` as in the quick start, or use `resp-html` with a node, manifest and request environment so the renderer takes the nonce from the request:

- **ID & name prefixing:** ordinary `id` and `name` values are stripped of control bytes and prefixed with `u-` (with special handling for recognized `meta` names), keeping them out of the reserved `aw-` namespace.
- **URL allowlisting (`AUrl`):** admits HTTP(S), `mailto:`, single-slash local paths, `./`, `../`, fragments and query references; substitutes `#blocked-url` for disallowed input, including control bytes, backslashes and protocol-relative URLs.

The HTTP serializers reject active HTML, XML and SVG content types on ordinary byte responses. `resp-raw-html-unsafe` is an explicit opt-out, not a sanitizer; keep it out of untrusted data paths. Vetted static assets have a separate opt-in for active formats.

### Streaming `SafeHtmlBuilder`

For hot pages, `SafeHtmlBuilder` emits the same escaped output as the tree renderer without allocating an `HtmlNode` tree. Each call returns a new builder value, and `html-sb-finish` closes any open elements and seals the result as `SafeHtml`.

The builder applies the same tag and attribute allowlists, void and RCDATA rules, `u-` ID prefixing, URL gate and depth bound as `html-render-safe`; the [HTML equivalence suite](../tests/web/html_perf_test.aln) checks that the two paths produce the same bytes.

- **`html-builder-new`:** Empty builder.
- **`html-sb-open` / `html-sb-end-open`:** Start an element by symbol tag, then finish its start tag. Disallowed tags drop their whole subtree.
- **`html-sb-attr` / `html-sb-attr-url` / `html-sb-attr-id`:** Plain (`AAttr` rules), URL (`AUrl` rules) and `u-`-prefixed `id` attributes, all attribute-escaped.
- **`html-sb-text` / `html-sb-int`:** Escaped text and decimal integers.
- **`html-sb-close` / `html-sb-finish`:** Close the innermost element; close everything and seal to `SafeHtml`.

`html-render-table-page-safe` renders a whole escaped table page straight into one presized `!strbuf` (the W4 benchmark path).

### Compile-Time `SafeHtml` Views (`web.view`)

For full SSR pages without manual builder calls, [`web.view`](../lib/web/view.aln) provides pure (`--caps none --strict-types`) compile-time HTML templates that fuse adjacent static markup into one `web.html` direct program (`DxPlan`) streamed through SIMD `bytes-find-html-special` into a single `!strbuf`:

- **`defhtml` / `defhtml-layout`:** Define escaped `SafeHtml` view and layout functions with `(:for ...)`, `(:if ...)`, `(:embed ...)`, `(:yield)`, and zero-allocation `(cat "prefix-" (str id))` attribute streaming.
- **`defhtml-plan` / `defhtml-layout-plan`:** Pre-compile the opaque `html/DxPlan` once at boot and pass it to `html-dx-exec-compiled` on every request with zero per-request plan compilation.
- **`html-doc`:** Inline compile-time `SafeHtml` expression backed by batched `SafeHtmlBuilder` programs.

Save as `builder.aln`:

```lisp
(import web.html :as html)

;; Stream an escaped list straight into a sealed SafeHtml without building an HtmlNode tree.
(def main () -> str
  (let* ((b0 (html/html-sb-end-open (html/html-sb-attr-id (html/html-sb-open (html/html-builder-new) 'ul) "users")))
         (b1 (html/html-sb-close (html/html-sb-text (html/html-sb-end-open (html/html-sb-open b0 'li)) "Ada <admin>")))
         (b2 (html/html-sb-end-open (html/html-sb-attr-url (html/html-sb-open b1 'a) 'href "javascript:alert(1)")))
         (b3 (html/html-sb-int (html/html-sb-text b2 "row ") 2)))
    (html/safehtml-bytes (html/html-sb-finish b3))))
```

```bash
./build/alien --strict-types --caps none --lib-dir lib --file builder.aln --run main
# "<ul id=\"u-users\"><li>Ada &lt;admin&gt;</li><a href=\"#blocked-url\">row 2</a></ul>"
```

## Security Middleware and Static Assets

[`web.mw`](../lib/web/mw.aln) wraps a handler without adding effects. Put authentication and authorization before protected business logic; the presence of a middleware module does not enable it globally.

- **CORS:** Build a policy with `cors-cfg-build`, then wrap with `mw-cors`.
  - Prefer exact origin strings including scheme and port; wildcard with credentials is rejected.
  - Ordinary denied requests lose downstream `Access-Control-Allow-*` headers; denied preflights get `403`. CORS does not authenticate a request or prevent all cross-origin writes.
- **Security headers and CSP:** `mw-security-headers` adds `nosniff`, frame denial, referrer policy and CSP, with HSTS when configured for TLS.
  - The TLS server derives a per-request 128-bit nonce value from kernel CSPRNG output; if there is no valid nonce (including on the plain HTTP listener), CSP uses `script-src 'none'`. Render bootstrap scripts using the same request environment that the middleware sees.
- **Profile A Wasm CSP (opt-in):** a `CspCfg` selects the policy (`default-csp-cfg` keeps the strict policy above).
  - `wasm-csp-cfg` sets `allow-wasm-eval` and produces `default-src 'none'; script-src 'self' 'wasm-unsafe-eval'; ...` (never `'unsafe-eval'`).
  - Pass a port from 1 to 65535 to add `ws://127.0.0.1`, `ws://localhost` and `ws://[::1]` on that port to `connect-src` for a dev reload socket; `0` adds none. Use `mw-security-headers-opt` or `mw-csp-header-wasm` to apply it, and `csp-policy-str-opt` to inspect the exact string. Enable it only for routes that load Wasm.
- **JWT:** `mw-jwt-auth` uses a pinned `JwtProfile` and a separate application authorization predicate.
  - Configure nonempty issuer and audience expectations; the verifier requires expiration and a subject, and refuses tokens when trusted Unix time is unavailable. A valid signature is not authorization to access an object.
- **Cookies & compact sessions:** `cookie-seal` and `cookie-open` use ChaCha20-Poly1305 AEAD. Configure TLS for `__Host-` naming and secure attributes, bind to the expected host, and supply a fresh 12-byte CSPRNG nonce to each seal. For high-throughput session cookies, `cookie-seal-session` and `cookie-open-session` pack `SessionPayload` into a compact `30-81 B` payload (`39 B` typical for anonymous/small-uid sessions, fitting one 64 B ChaCha20 block; up to `81 B` / two blocks for max 18-digit fields) without JSON parsing, and `req-cookie-get-unique` scans request headers in one pass while rejecting duplicate cookies (cookie tossing).
- **CSRF, Origin & SWAR form decoding:** Wrap cookie-authenticated mutations with `mw-csrf`, or compose `req-origin-same-p` (single-pass singleton `Origin` / `Sec-Fetch-Site: same-origin` check rejecting `Origin: null`), `req-header-unique` / `req-form-content-type-p` (strict singleton header and `application/x-www-form-urlencoded` media-type checks), `web-parse-form` / `web-parse-form-unique` (bounded 7-byte SWAR ASCII form parsers with optional `u-` prefix stripping, spelling-conflict rejection, and strict duplicate-scalar rejection in `web-parse-form-unique`), `csrf-verify-mac` + `csrf-remask` (5-op SWAR `push-xor32!` with single-HMAC 422 re-masking), `static-security-headers` (startup-frozen header lists hitting `web.server`'s `HdrCache` by pointer identity), and `entropy-expand-chacha20` (ChaCha20 CSPRNG batch expansion from a fresh single-use 32-byte seed). Keep `GET`, `HEAD` and `OPTIONS` non-mutating.
- **Compression:** Enable `mw-gzip` only for public byte responses; eligible gzip and identity variants carry `Vary: Accept-Encoding`.
  - Auth state, cookies, credentials, peer certs and recognized sensitive response headers (including `Set-Cookie`, `X-CSRF-Token` and `X-Aw-Grant`) suppress compression.
  - The guard cannot identify a secret embedded only in a body; don't opt such routes in. HTML and asset response variants are not compressed by this middleware.
- **Static assets:** Build a startup map of public asset IDs to `VerifiedAsset` values with `verified-asset-create` and pass it through `web-opts-with-assets` to `web-server-start-opts`.
  - Return `resp-asset-id` for an allowlisted ID, not a user-provided filesystem path. The plain HTTP server uses `sendfile`, manifest MIME type and ETag.
  - The builder checks metadata and path syntax, not the on-disk bytes or symlink targets: use an operator-owned immutable directory and verify file size/content at deployment. The TLS frontend does not serve this asset variant; for whole Wasm or SPA bundles, use `web.static_bundle` below.

For HS256 tokens, double-submit CSRF, OAuth2 PKCE and rate limiting without the `JwtProfile` machinery, see the pure [`web.auth`](#auth-csrf-pkce-and-rate-limiting) module below.

### Opt-in response compression and request decoding

- **Route-audited response compression ([`web.compress`](../lib/web/compress.aln)):**
  - Configure a validated `CompressCfg` and a method-qualified route audit from `route-inventory`; unclassified routes never compress.
  - `CompressPublic` asserts the response is identical across clients and secret-free (the only policy that permits HTML). `CompressExplicitOptInNoSecrets` allows private or `no-store` non-HTML responses while still refusing credentials, sensitive headers, CSRF markers, and `no-transform` (a marker scan is not a proof of safety).
- **Middleware placement:** install `mw-compress` outside the router as the sole owner of `GET` and `HEAD` validators.
  - Never stack `mw-compress` with `mw-gzip` (which could encode a secret marker before the guard inspects it) or `mw-conditional` (which would run preconditions twice); use standalone `mw-conditional` when compression is off. For `HEAD` with matching `GET` metadata and length, leave body suppression to the transport.
- **Content negotiation & validators:**
  - The shared negotiator joins repeated `Accept-Encoding` fields, excludes `q=0`, and picks identity for absent, empty, or oversized input (sending identity rather than `406` when no offered coding is acceptable).
  - Eligible responses merge `Vary: Accept-Encoding` even when sent uncompressed. `EtagWeaken` shares one weak validator; `EtagVariantHash` hashes exact encoded bytes. Compression strips the identity body's `Content-Length`, `Content-Digest`, and `Repr-Digest` from headers and trailers.
- **Bounded request decoding ([`web.compress_req`](../lib/web/compress_req.aln)):**
  - Install `mw-decompress-req` after rate admission and never inside `with-arena` (the same arena rule applies to `req-decode` and `req-decode-body`, using trap mode 0 or 3). Reject active codings in pre-body hooks that bypass the decoder.
  - Refuses stacked codings; accepts one gzip member, one non-skippable zstd frame, or (when opted in via `CodingBr` in `ReqDecodeCfg.allow`, off by default in `req-decode-cfg-default`) one RFC 7932 Brotli stream via [`brotli`](../lib/brotli.aln), enforcing input, output, window, ratio, and work limits.
  - **Ratio & block caps:** the default 100:1 ratio can reject legitimate repetitive bodies with `413` (output cap floor: 64 bytes). Data blocks cap at `1 + cap / 1024`; empty stored/fixed DEFLATE flush blocks do not spend the empty table-building budget. After decoding, the middleware sets one decoded `Content-Length` and strips `Transfer-Encoding` and old digests.
  - **Brotli budget compatibility limit:** [`brotli`](../lib/brotli.aln) enforces output (`<= 64 MiB`), window (`1 KiB..16 MiB`, `WBITS 10..24`; large-window headers return `BrotliUnsupported "large-window"`), and work (`8 * len(s) + 4 * max-out + 65536`) budgets.
    - Also caps auxiliary-table + scratch at `1,048,576` entries (8 MiB) and empty/metadata blocks at `0..64` (default `8`), rejecting hostile or extreme streams.
  - **Hostile decode benchmark:** [`w7_hostile_decode_bench.aln`](../bench/web/w7_hostile_decode_bench.aln) checks seven 256 KiB workloads at default limits with `--bench` and `--gc-stats` (plus a fixture-only control and optional small-nursery run; process counters do not isolate decoder builder allocations).

### Verified Static Bundles

[`web.static_bundle`](../lib/web/static_bundle.aln) serves a pure, startup-manifest bundle for Alien-UI and WebAssembly apps:

- **Registration:** start from `static-bundle-empty` (Profile A Wasm CSP on, `/` mapped to `/index.html`) and register assets with `static-bundle-add-asset` (in-memory body) or `static-bundle-add-manifest-asset` (disk-backed, served through `resp-asset-id`).
  - Both go through `verified-asset-create`, so traversal and raw SVG are rejected at startup, and HTML must be opted in per asset.
- **Responses & caching:** `static-bundle-handle-req` (or the `static-bundle-handler` adapter for `web-server-start`) answers `GET` and `HEAD` with exact MIME types, `nosniff`, `ETag`, frame denial, and the bundle's `CspCfg`. `If-Match` uses strong comparison and can return `412`; `If-None-Match` uses weak comparison and can return `304`.
  - Sets generation-aware `Cache-Control`: `no-cache` for HTML, manifests and service-worker files, and immutable for hashed `/v/` assets.
- **Policy setters & aliases:** `static-bundle-with-csp`, `static-bundle-with-sw-scope` and `static-bundle-with-default-index` adjust the policy (`static-bundle-new` and `static-bundle-serve` are aliases of `static-bundle-empty` and `static-bundle-handle-req`).

In-memory assets also support byte ranges and precompressed variants:

- **Range (RFC 9110):**
  - A `GET` with one `Range: bytes=S-E`, `S-` or `-N` range gets `206 Partial Content` with `Content-Range: bytes S-E/TOTAL`; a range starting at or past the end gets `416` with `Content-Range: bytes */TOTAL`.
  - Multi-range, malformed or reversed specs, and two or more `Range` field lines (RFC 9110 5.3 joins them into one multi-range list), fall back to a full `200`, and so does an `If-Range` that is weak or does not match the strong ETag.
  - A non-zero suffix range of an empty asset is satisfiable per RFC 9110 but has no `206` form, so it also gets the full `200`; `bytes=-0` and every `S-` or `S-E` range of an empty asset get `416`. `static-parse-byte-range` returns the `ByteRange` ADT (`RangeValid`, `RangeUnsatisfiable`, `RangeIgnore`) for your own handlers.
- **Pre-compressed br, zstd and gzip:**
  - [`static-bundle-add-precompressed`](../lib/web/compress_static.aln) builds gzip and verifies offline zstd variants against registered in-memory identity bytes; [`static-bundle-add-precompressed-br`](../lib/web/compress_static.aln) verifies offline Brotli variants via [`brotli`](../lib/brotli.aln) (`brotli-decompress-limits`).
  - Only strictly smaller variants that decode byte-identically are registered (with strong tags of their encoded bytes); a verified variant that is not smaller removes any prior variant of that coding without affecting siblings.
  - `static-bundle-add-encoded` (deprecated for `br`; prefer `static-bundle-add-precompressed-br`) attaches an unverified variant with a derived weak tag such as `W/"v1-js-br"`, which never satisfies `If-Range`. `static-bundle-add-encoded-tagged` instead accepts a distinct strong tag whose byte accuracy is the caller's responsibility.
  - **Bounded-chunk streaming compression ([`web.compress_stream`](../lib/web/compress_stream.aln)):** affine `!record` `CStream` (`cstream-new`, `cstream-push!`, `cstream-finish!`) over `deflate/deflate-compress-chunk` across 1..65,535-byte chunks with zero spurious empty blocks.
    - Includes `compress-stream-decide` (`CompressPublic` + BREACH Tier-1 floor), RFC 9112 chunked framing, and an O(1)-memory chained 64 KiB SHA-256 digest.
  - **Offline gzip sidecars ([`web.compress_stream_io`](../lib/web/compress_stream_io.aln)):** `compress-stream-file` writes atomic content-addressed gzip sidecars.
    - `compress-stream-register-sidecar` / `compress-stream-register-sidecar-routes` admit them at boot only under `SidecarPolicy.public-prefixes` on `CompressPublic` routes (refusing `CompressNever` and `CompressExplicitOptInNoSecrets`) after [`inflate_stream`](../lib/inflate_stream.aln) verifies exact identity equality.
  - **Serving sidecars:** pass `(sidecar-server-assets bundle)` into `WebServerOpts.assets` (`web-opts-with-assets`) so plaintext HTTP/1.1 `sendfile` serves registered variants while preserving all `StaticBundle` security headers (`Cache-Control`, `X-Content-Type-Options`, `X-Frame-Options`, `Referrer-Policy`, `Content-Security-Policy`, and `Service-Worker-Allowed`).
  - **Sidecar deployment & transport invariants:**
    - Nothing user-specific, generated per request, or confidential may live under `SidecarPolicy.public-prefixes`.
    - The static root directory must remain immutable while the server runs and serves sidecars (identity and sidecar files are read from disk at request time after boot-time verification).
    - `RespAssetId` manifest sidecars are served on the plaintext HTTP/1.1 server only; TLS 1.3, HTTP/2, and HTTP/3 frontends answer `501 Not Implemented` for `RespAssetId`.
  - The shared negotiator uses the lowest weight among duplicates and prefers `br`, then `zstd`, then `gzip` for equal weights. The selected representation's headers include canonical `Vary: Accept-Encoding`; a `304` retains that field and the selected ETag, not `Content-Encoding`. Re-registering the base asset invalidates its encoded variants.

Save as `bundle.aln`:

```lisp
(import result :as res)
(import web.static_bundle :as sb)
(import web.server :as server)

;; Register two in-memory assets at startup, then serve them with ETag, nosniff and the Wasm CSP.
(def- build-bundle () -> (res/Result sb/StaticBundle str)
  (match (sb/static-bundle-add-asset (sb/static-bundle-empty) "/srv/app" "/index.html"
           "<!doctype html><script type=\"module\" src=\"/app.js\"></script>" "\"v1-index\"" t)
    ((res/Err e) (res/Err e))
    ((res/Ok b) (sb/static-bundle-add-asset b "/srv/app" "/app.js" "console.log('hi')" "\"v1-js\"" nil))))

;; Start the plain HTTP server with the bundle as its pure handler.
(def xa-cli-main () -> i64 (!io !fs-ro !actors)
  (match (build-bundle)
    ((res/Err e) (print e) 1)
    ((res/Ok b)
     (match (server/web-server-start 0 (sb/static-bundle-handler b))
       ((res/Err e) (print e) 1)
       ((res/Ok srv)
        (print (cat "Listening on port " (str (server/web-server-port srv))))
        (recv-match ('stop 0)))))))
```

```bash
./build/alien --acr --strict-types --lib-dir lib --file bundle.aln --out-elf bundle
./bundle
# In another terminal, with PORT set to the printed port:
curl -si "http://127.0.0.1:$PORT/"                                # 200, Profile A CSP, etag: "v1-index"
curl -si -H 'If-None-Match: "v1-js"' "http://127.0.0.1:$PORT/app.js" # 304 Not Modified
```

To exercise the policies in isolation, run the [pure web suite](../tests/web/pure_web_test.aln). It includes independent clock, entropy and request fixtures for JWT, encrypted cookies, CSRF and gzip, so it does not need a listener or credentials:

```bash
./build/alien --strict-types --caps none --lib-dir lib --file tests/web/pure_web_test.aln --run main
# 42
```

## Native TLS 1.3 and HTTP/2

[`web.tls_split`](../lib/web/tls_split.aln) advertises `h2` and `http/1.1` via ALPN and routes both to the same `WebReq` and `WebResp` handler. HTTP/2 uses the [ACR HPACK implementation](../lib/acr_h2_hpack.aln) with RFC 7541 Huffman coding.

The standalone [`acr_huff`](../lib/acr_huff.aln) codec implements the same Huffman codebook and is independently exercised by the web tests.

The TLS entry point here is for buffered requests and responses, not a promise of every streaming mode in the design. Use `Content-Length` for HTTPS HTTP/1.1 uploads; chunked uploads are not implemented on that frontend.

Save as `tls-demo.aln`. The self-signed certificate and `curl -k` are **only for this loopback demo**.

This entry point accepts a single DER certificate and the matching 32-byte Ed25519 seed, not PEM files, alternate key algorithms or a configurable intermediate chain. Use a certificate your clients can verify before deploying, and leave client verification enabled.

```lisp
(import result :as res)
(import acr_tls :as tls)
(import web.types :as web)
(import web.tls_split :as server)

;; Stand up a local TLS listener with the same handler for both ALPN protocols.
(def xa-cli-main () -> i64 (!io !fs-ro !actors !try)
  (let ((cert-key (tls/acr-tls-self-signed-cert)))
    (match (server/tls-web-server-start 0 2 (car cert-key) (cdr cert-key)
             (lambda ((req web/WebReq) (env web/ReqEnv)) -> web/WebResp
               (web/resp-text 200 "Hello over TLS")))
      ((res/Err e) (print e) 1)
      ((res/Ok srv)
       (print (cat "Listening on port " (str (server/tls-web-server-port srv))))
       (recv-match ('stop 0))))))
```

```bash
./build/alien --acr --strict-types --lib-dir lib --file tls-demo.aln --out-elf tls-demo
./tls-demo
```

Set `PORT` to the TLS port in another terminal. Use `curl -V` to check for the `HTTP2` feature before using the second command.

```bash
curl -ksi --http1.1 "https://127.0.0.1:$PORT/"
curl -ksi --http2 "https://127.0.0.1:$PORT/"
```

Both should return `Hello over TLS`; check that the second status line says `HTTP/2`. Stop the demo with Ctrl+C.

## HTTP/3 over QUIC

[`web.h3_server`](../lib/web/h3_server.aln) serves the same `WebHandler` over RFC 9114 HTTP/3 (ALPN `h3`) on the pure-Alien [`acr_quic`](../lib/acr_quic.aln) and [`acr_h3`](../lib/acr_h3.aln) transports.

Start from `h3-default-cfg` (loopback host, ephemeral port, fresh Ed25519 identity, 64 connections x 100 streams, 30 s idle timeout, the default body limit, `Alt-Svc` `ma=86400`, security headers with the default CSP) and adjust it with the `h3servercfg-with-*` setters; `h3-validate-cfg` checks every bound. Save as `h3-demo.aln`:

```lisp
(import result :as res)
(import acr_h3 :as h3)
(import web.types :as web)
(import web.h3_server :as h3s)

;; Serve one AlienWeb handler over HTTP/3, then fetch it with the pinned in-process client.
(def xa-cli-main () -> i64 (!io !fs-ro !actors !try)
  (match (h3s/h3-server-start (h3s/h3-default-cfg)
           (lambda ((req web/WebReq) (env web/ReqEnv)) -> web/WebResp
             (web/resp-json 200 "{\"proto\":\"h3\"}")))
    ((res/Err e) (print e) 1)
    ((res/Ok srv)
     (let ((cl (h3s/h3-client-connect "127.0.0.1" (h3s/h3-server-port srv) (h3s/h3-server-pub srv) 5000)))
       (if (null cl)
         (progn (print "connect failed") 1)
         (let ((r (h3s/h3-client-get cl "/" 5000)))
           (print (if (null r) "no response" (cat (str (h3/h3response-status r)) " " (h3/h3response-body r))))
           (h3s/h3-client-close cl)
           (h3s/h3-server-stop srv)
           0))))))
```

```bash
./build/alien --acr --strict-types --lib-dir lib --file h3-demo.aln --out-elf h3-demo
./h3-demo
# 200 {"proto":"h3"}
```

Every request is admitted fail closed by `h3-admit-request`, in this order:

1. **Method filter (`405` / `501`):** `TRACE` returns `405`; `CONNECT` returns `501`.
2. **Request target (`400`):** rejects targets in neither origin-form (a path starting with `/`) nor `*` for an `OPTIONS` request without a query (RFC 9114 Section 4.3.1, checked here for every `:scheme`; `acr_h3` checks it only for `http` and `https`).
   - Also rejects a path or query outside visible ASCII or with a `%` not followed by two hex digits, matching the HTTP/1.1 server's rule (RFC 3986 Section 2.1).
3. **RFC 9114 fields (`400`):** `h3-validate-fields` / `h3-forbidden-header-p` enforce lowercase token names, no connection-specific fields, `te` only `trailers`, no CR/LF/NUL/CTL, and known unique pseudo-headers first.
4. **RFC 8470 replay gate (`425`):** `h3-check-early-data` / `h3-0rtt-safe-p` allow early data, or any `Early-Data` field, only for `GET`, `HEAD` and `OPTIONS` when `allow-0rtt-idempotent` is set.
5. **Authority allowlist (`421`):** rejects `:authority` outside a nonempty `strict-host-allowlist` (`h3-host-allowed-p`).
6. **Body limit (`413`):** rejects bodies above `max-body-bytes`.
7. **Concurrency cap (`503`):** rejects in-flight handler calls above `max-conns x max-streams-per-conn`.

Handler execution and lifecycle helpers:

- **Fault isolation:** each handler call, together with rendering and finalizing its response (a deferred `SafeHtml` table page runs its cell functions only then), runs under `xa-try`, so a crash yields `500` on its own stream only.
- **Finalization (`h3-finalize-resp`):** maps a status outside 200..599 (`h3-final-status`), invalid header bytes or active HTML outside `RespHtml` to `500` and `RespAssetId` to `501`, strips hop-by-hop fields, and sets `nosniff` and `Alt-Svc`.
- **Routing & requests:** `h3-routed` dispatches through an `web.router` with `404` and `405` plus `Allow`; `h3-to-webreq` builds a `ProtoH3` request, splitting a query off origin-form targets only.
- **Telemetry, shutdown & `Alt-Svc`:** `h3-server-stats` returns an `H3Stats` snapshot (requests, in-flight and peak, status classes, panics, `425`/`413`/`503`/`421`/`400` counts), and `h3-server-stop` sends `GOAWAY`, drains, and closes the UDP socket.
  - To advertise HTTP/3 from an HTTP/1.1 or TLS listener, wrap its handler with `h3-mw-alt-svc` (or format the value with `h3-alt-svc-header`).

Limits today and test coverage:

- **0-RTT, connection cap & oversized bodies:** `acr_quic` does not implement 0-RTT, so every request arrives as 1-RTT data and the replay gate applies to forwarded `Early-Data` fields.
  - `max-conns` bounds in-flight handler calls rather than QUIC connections, and bodies far above the limit are reset with `H3_EXCESSIVE_LOAD` instead of answered with `413`.
- **Test client & suite:** the client helpers (`h3-client-connect` with a raw Ed25519 key pin, `h3-client-req`, `h3-client-get`, `h3-client-close`) are for tests and benchmarks. The [HTTP/3 suite](../tests/web/h3_server_test.aln) covers small-frame streaming and live loopback requests, including 24 multiplexed streams with a crashing sibling.
- **Frame budget:** only empty DATA and ignored extension frames count toward the 8,192-frame limit; nonempty DATA remains subject to byte caps. [`acr-h3-request-cap-result`](../lib/acr_h3.aln) reports `Err 'frame-budget` separately and cancels only the affected stream (the optional-response client API returns `nil` on failure).
  - With dynamic QPACK, interim response, final response, and trailer field sections decode under the request deadline; a parse cut short reports `Err 'timeout'`.

## Production Batteries: Auth, Uploads and Observability

Three pure modules (`--caps none --strict-types`) cover the usual production needs without new effects. Each one returns `Result` values or plain responses and is wired in as `PureMiddleware` or as a route handler.

### Auth, CSRF, PKCE and rate limiting

[`web.auth`](../lib/web/auth.aln) is fail closed throughout and compares secrets with the constant-time `auth-ct-eq`:

- **HS256 JWT:** `jwt-sign-hs256` and `jwt-verify-hs256` (secret, token, trusted Unix time, optional expected issuer and audience) require a secret of at least 32 bytes, `alg` exactly `HS256`, canonical base64url, an `exp` claim, valid `nbf`, and a positive trusted clock.
  - `none`, a wrong algorithm or extra segments are rejected. A valid token is still not object authorization.
- **CSRF:** `csrf-cfg-build` takes a 32-byte-plus secret, cookie name, header name and expected Origin.
  - `csrf-token-make` mints an HMAC-bound `<nonce>.<mac>` token for a session ID and a fresh nonce of at least 16 bytes, and `csrf-verify` checks it in constant time.
  - `csrf-middleware` passes `GET`, `HEAD` and `OPTIONS` (`csrf-safe-method-p`), requires same-origin `Sec-Fetch-Site` or the exact Origin, and answers `403` unless the cookie and header (or `csrf_token` form field) tokens match and verify for the session your function returns.
- **OAuth2 PKCE (RFC 7636):** `pkce-verifier-valid-p` enforces 43 to 128 unreserved characters, `pkce-code-challenge-s256` computes `BASE64URL(SHA256(verifier))`, and `pkce-verify-s256` compares in constant time.
- **Rate limiting:** `rate-limiter-new` validates a `RateLimitCfg` (capacity, refill per second, at most 65,536 keys) into an immutable `RateLimiter`.
  - `rate-limiter-check` returns a `RateLimitRes` with the allowed flag, the next limiter, `retry-after-ms` and remaining tokens; the oldest key is evicted at `max-keys`.
  - `rate-limit-handle` and `rate-limit-middleware` thread the limiter through a handler and answer `429` with `Retry-After` and `X-RateLimit-Remaining`. Keep the limiter in the actor that owns the listener state.

### Streaming multipart uploads

[`web.upload`](../lib/web/upload.aln) parses RFC 7578 `multipart/form-data` incrementally:

- **Streaming & one-shot API:** `multipart-extract-boundary` validates the `Content-Type` boundary; `multipart-stream-new`, `multipart-stream-feed` (any chunk size down to one byte; tiny feeds are merged so dribbling costs no per-feed heap), and `multipart-stream-finish` parse incrementally.
  - Returns the `MultipartPart` list (name, sanitized filename, content type, data); `multipart-parse` does it in one call.
- **Bounds & errors (`MultipartCfg`):** bounds parts, bytes per part, total bytes and header bytes and can restrict content types. `multipart-default-cfg` allows 64 parts, 1 MiB per part, 4 MiB total and 8 KiB of headers; errors are a `MultipartErr` with status `400` or `413`.
- **Strict parameter & header grammar:** quoted parameter values may contain `;` (`filename="a;b.txt"`), and every `Content-Type` and `Content-Disposition` parameter, known or not, must be a token name with a token or quoted-string value.
  - An unclosed or misplaced quote is a `400`, so no parameter can hide a later `boundary=` or `filename=` that a `;`-splitting proxy would see.
  - Part headers containing control bytes are rejected, and RFC 2046 transport padding (up to 256 spaces or tabs) after a boundary delimiter is accepted.
- **Filename sanitization:** `upload-sanitize-filename` strips path separators, `..` (also when it only appears after other bytes are stripped), control bytes, quotes and angle brackets. Never use a client filename as a path; store uploads under your own generated names.

### Trace Context, Prometheus and probes

[`web.otel`](../lib/web/otel.aln) implements W3C Trace Context Level 1, metrics, and probes:

- **Trace Context:** `otel-parse-traceparent` accepts only lowercase `00-<32 hex>-<16 hex>-<2 hex>` (exactly 55 bytes) with nonzero IDs, parses a future version `01` to `fe` by its version-00 prefix keeping only the sampled flag, and rejects the reserved `ff`.
  - `otel-format-traceparent` prints a `TraceContext`, and `otel-middleware` continues an incoming trace (or starts one) with a deterministic child span from `otel-new-trace-id` / `otel-new-span-id` and echoes a valid `tracestate`.
- **Metrics registry (`OtelRegistry`):** `otel-registry-new`, `otel-record-req`, `otel-set-active-conns`, and `otel-inc-active-conns` keep request counts per method, route and status class (at most 2,048 label sets, then one bounded `__overflow__` series), a 14-bucket latency histogram with saturating counters and an active-connection gauge.
- **Prometheus & probes:** `otel-render-prometheus` emits text format 0.0.4 with escaped labels (`otel-prom-escape-label`), and `otel-metrics-handler`, `otel-healthz-handler` and `otel-readyz-handler` (`200` or `503`) serve `/metrics` and probes with `no-store` and `nosniff`.
  - The registry is a value: record into it from the actor that owns it, then hand a snapshot to the metrics handler.

Save as `batteries.aln` to try the three modules together:

```lisp
(import result :as res)
(import web.auth :as auth)
(import web.upload :as up)
(import web.static_bundle :as sb)
(import web.otel :as otel)

;; Exercise PKCE, rate limiting, a split multipart upload, byte ranges and Prometheus output in pure code.
(def main () -> (list str)
  (let* ((rl (match (auth/rate-limiter-new (auth/make-ratelimitcfg 2 1 1024)) ((res/Ok r) r) ((res/Err e) (error e))))
         (r1 (auth/rate-limiter-check rl "ip:1" 1000 1))
         (r2 (auth/rate-limiter-check (auth/ratelimitres-limiter r1) "ip:1" 1000 1))
         (r3 (auth/rate-limiter-check (auth/ratelimitres-limiter r2) "ip:1" 1000 1))
         (body "--XB\r\nContent-Disposition: form-data; name=\"f\"; filename=\"../../etc/passwd\"\r\nContent-Type: text/plain\r\n\r\nhello\r\n--XB--\r\n")
         (st0 (match (up/multipart-stream-new (up/multipart-default-cfg) "XB") ((res/Ok s) s) ((res/Err e) (error (up/multiparterr-msg e)))))
         (st1 (match (up/multipart-stream-feed st0 (sub body 0 40)) ((res/Ok s) s) ((res/Err e) (error (up/multiparterr-msg e)))))
         (st2 (match (up/multipart-stream-feed st1 (sub body 40 (len body))) ((res/Ok s) s) ((res/Err e) (error (up/multiparterr-msg e)))))
         (parts (match (up/multipart-stream-finish st2) ((res/Ok ps) ps) ((res/Err e) (error (up/multiparterr-msg e)))))
         (reg (otel/otel-record-req (otel/otel-registry-new) "/api" "GET" "2xx" 1200)))
    (list (str (auth/pkce-verify-s256 "dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk"
                                      "E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM"))
          (str (list (auth/ratelimitres-allowed r1) (auth/ratelimitres-allowed r2) (auth/ratelimitres-allowed r3)))
          (cat (up/multipartpart-filename (car parts)) "=" (up/multipartpart-data (car parts)))
          (match (sb/static-parse-byte-range "bytes=2-4" 10) ((sb/RangeValid s e) (cat (str s) "-" (str e))) (_ "other"))
          (match (sb/static-parse-byte-range "bytes=20-" 10) ((sb/RangeUnsatisfiable) "416") (_ "other"))
          (let ((p (otel/otel-render-prometheus reg))) (sub p (string-find p "http_requests_total{" 0) (string-find p "\n# HELP http_request_duration" 0))))))
```

```bash
./build/alien --strict-types --caps none --lib-dir lib --file batteries.aln --run main
# ("t" "(t t nil)" "passwd=hello" "2-4" "416" "http_requests_total{method=\"GET\",route=\"/api\",status_class=\"2xx\"} 1")
```

The third call is denied because the bucket of capacity 2 is empty at the same timestamp, and the traversal filename is reduced to `passwd`.

## Standalone signed webhooks

- **Inbound signature verification ([`web.webhook_core`](../lib/web/webhook_core.aln)):**
  - Verify the **raw** request body before decoding. `webhook-verify-request` rejects duplicate signature or ID headers and returns the authenticated `X-Alien-Webhook-Id`.
  - Senders sign `id.timestamp.payload` with HMAC-SHA256 using a distinct secret of at least 32 bytes per subscription (or `.len:metadata.id.timestamp.payload` when authorizing on shared canonical metadata bytes).
  - The verifier accepts the previous key only through its configured Unix expiry, with a default 300-second freshness window and 30 seconds of future skew.
- **Replay deduplication:** freshness alone does not stop replay within the window. Atomically deduplicate on **(subscription scope, authenticated delivery ID)** in durable storage for the full retry and replay horizon.
  - `webhook-dedup-check` provides a single-owner immutable check-and-insert helper (rejecting new IDs when full) and does not replace durable storage or replica coordination.
- **Outbound delivery ([`web.webhook`](../lib/web/webhook.aln), opt-in `--acr` with no AlienMVC dependency):**
  - Start a pool with `webhook-breaker-start` (global and per-tenant concurrency caps) and stop with `webhook-breaker-stop` after active leases drain.
  - Call `webhook-deliver` once per attempt with an unchanged logical ID (it stamps a fresh timestamp and signs with the active key).
  - Schedule retries via `webhook-backoff-ms` (optionally honoring `Retry-After` seconds) on `WebhookRetryable`, never retrying `WebhookPermanentFail` or `WebhookDelivered`. A valid final `2xx` head counts as delivered even if the bounded response snippet is incomplete.
- **Network & SSRF policy:**
  - Defaults to HTTPS on port 443 with zero redirects; if enabled, at most three same-origin `307`/`308` hops can follow one `Location`. Every hop validates the entire DNS answer set and connects to a checked IP while keeping the original TLS identity and HTTP authority.
  - Add private/VPC CIDRs to the denylist and enforce network egress controls independently. An empty CA argument uses the system trust store (failing closed if unavailable), IPv6-only TLS endpoints fail closed until the TLS client dials IPv6, and test loopback/HTTP overrides (`ALIEN_WEBHOOK_ALLOW_LOOPBACK_TEST=1`) must stay disabled in production.
- **Origin pool quotas & eviction:**
  - Each pool tracks up to 1,024 canonical origins (at most 64 slots per tenant from trusted subscription config). At quota, a tenant recycles only one of its own eligible slots; below quota, it takes a free slot or evicts an eligible slot from the tenant holding the most slots (falling back to its own).
  - A slot is eligible only with zero active connections and an available circuit (healthy or past cooldown); otherwise the new origin returns busy.
- **Circuit & deadline budgets:** the default circuit opens after 3 failures for 30 s, with a 3 s connect budget, 10 s attempt deadline, and 16 KiB snippet cap. The deadline bounds the response read loop (underlying TLS handshake, write, and close calls keep their own fixed timeouts).

## Resilient Outbound HTTP/1.1+TLS Client

[`web.client_core`](../lib/web/client_core.aln) (pure, `--caps none --strict-types` and `wasm32`) and [`web.client`](../lib/web/client.aln) (`--acr --strict-types`, over [`acr_http_pool`](../lib/acr_http_pool.aln) `http-pool-request-pinned-ex`) provide a bounded, SSRF-hardened outbound HTTP/1.1 and HTTPS client with zero `monitor` registrations:

- **Defaults (`client-cfg-default`, `client-cfg-validate`):**
  - **Transport & timeouts:** HTTPS port 443 only, up to 5 redirects, 2 retries (200 ms to 10 s capped jitter), and a 30 s absolute request deadline.
  - **Size & pool caps:** 16 KiB wire header cap, 4 MiB response cap, 1 MiB request cap, 8 workers, 64 queued calls, 16 MiB queued bytes, 64 global / 16 per-scope physical keys, and 4 concurrent hops per key.
- **Request validation & credential partitioning (`client-req-validate`):**
  - Lowercases header names once and rejects case-folded duplicates plus framing/tracing headers (`host`, `content-length`, `transfer-encoding`, `connection`, `te`, `upgrade`, `trailer`, `proxy-*`, `traceparent`).
  - Callers sending credentials in the body or custom headers (such as OIDC `ClientSecretPost`) must set trusted `ClientReq.cred-scope` so sockets partition under `"aw8c:<cred-scope>"`; credentialed requests without `cred-scope` run with `no-reuse = t`.
- **Single cross-origin redirect invariant (`client-redirect-next`):**
  - Follows `301`/`302`/`303`/`307`/`308` with exactly one `Location`, always refuses HTTPS-to-HTTP downgrades (`ClientErrRedirect "downgrade"`), and rewrites `POST` to bodiless `GET` on `301`/`302`/`303` (dropping representation and `Expect` headers).
  - On cross-origin hops, refuses unsafe methods (`PUT`, `PATCH`, `DELETE`, `307`/`308` `POST`) and non-empty bodies (`ClientErrRedirect "unsafe-resend"`), forwarding only the allowlist minus `sensitive-headers` into the uncredentialed `"aw8"` partition.
- **Retries (`client-retry-next`):**
  - Only idempotent methods (`GET`, `HEAD`, `OPTIONS`, `PUT`, `DELETE`) retry under the shared budget on plaintext `PoolErrConnect`, `PoolErrReset0` (zero response bytes), and `429`/`502`/`503`/`504`, honoring `Retry-After` outside worker slots (or returning the response as-is if the retry-timer table is full).
  - Resets after response bytes (`PoolErrReset`), TLS failures, trust refusals, timeouts, oversize responses, and local refusals never retry.
- **Per-hop circuit breakers (`breaker-admit`, `breaker-record`):** up to `CLIENT-MAX-BREAKERS` (1,024) entries with deterministic eviction preferring idle closed origins; generation-fenced half-open probes release on worker exit or `breaker-tick`.
- **Per-hop SSRF, reservation handoff & wedged-worker retirement (`client-start`, `client-request`, `client-stop`, `client-stats`):**
  - Every redirect hop and retry re-validates literals and DNS answers (unwrapping IPv4-mapped IPv6 and mapping `> 16` answers to `ClientErrSsrf`) before dialing the checked IPv4 literal, emitting a fresh W3C `traceparent` span ID per call and hop.
  - Body-bearing calls reserve bytes before enqueuing `CgCall` and route timed-out waits or refused sends through an acknowledged `CgCancel` handoff with a 256-entry early-cancel tombstone table.
  - Workers complete a fenced `(worker-id, assign-gen)` `CgAck` closing handshake; workers wedged past `deadline + 1 s` are replaced up to cap `K` while pinning `CgAckRetire` until `__acr_rt_pid_alive` confirms exit.
  - `client-stop(c, deadline-ms)` takes a relative drain duration, closes the pool once, and caches the first stop result (`t` vs `nil`) via a zero-capture sentinel actor. Never enable `allow-http-for-test` or `ALIEN_WEB_CLIENT_ALLOW_LOOPBACK_TEST=1` in production.

## Pure-Alien Typed RPC

[`web.aln_rpc`](../lib/web/aln_rpc.aln) provides `ALNR` v1 binary framing, stream-state and credit primitives, and bounded `ABV1` codecs. The 16-byte little-endian frame header carries magic, version, kind, flags, stream ID and payload length.

Multiplexing is part of the framing model. The checked-in [`web.rpc_net`](../lib/web/rpc_net.aln) server/client implement **unary** calls over loopback TCP with stream IDs, not a general streaming or raw TLS deployment path.

[`web.rpc_dsl`](../lib/web/rpc_dsl.aln) provides `defmsg` for a typed struct and its ABV1 encoder, and `rpc-service-build` for a registry of explicitly declared methods. The registry invokes handlers on payload bytes; keep validation and decoding at the boundary and pass typed values to business logic.

`rpc-call-local` skips the network hop but still takes a payload string; call your underlying typed business function directly to skip serialization too. Method authority and idempotency fields describe policy, not an automatic authorization or retry mechanism.

- **ALNR over HTTP:** `rpc-dispatch-alnr-http` handles unary ABV1 bodies with `application/x-alien-rpc`; the app mounts the POST route.
- **JSON over HTTP:** `rpc-dispatch-json-http` checks `application/json` and dispatches a unary payload. The app supplies the JSON handler.
- **JSON-RPC 2.0:** `rpc-dispatch-jsonrpc` processes a single request with an ID and validates the JSON result.
- **gRPC:** `rpc-dispatch-grpc-frame` converts a unary, uncompressed gRPC message frame to a handler call. Mounting a gRPC service and defining its Protobuf messages are separate steps.
- **GraphQL:** `rpc-dispatch-graphql-guarded` parses and validates a document and checks depth and complexity before invoking your resolver.
- **OpenAPI 3.1:** `openapi-render-service` emits JSON from service metadata. It does not derive complete request/response schemas from arbitrary Alien types.

The [shared Web status table](../lib/web/types.aln) uses gRPC-compatible `RpcCode` numbers `0..16` plus AlienWeb's `17` (`SCHEMA_MISMATCH`). The ALNR transport checks the service fingerprint.

For HTTP, send the hash as **decimal text** in `x-alien-schema-hash`; a missing or mismatched value returns HTTP `412` with `x-alien-rpc-status: 17`.

The registry currently fingerprints the package, service and registered method IDs, names and kinds, not the ABV1 field layouts. Version the service or change its registered identity when making incompatible payload changes. Do not use the hash as a security credential.

For a native raw TCP server/client and a local schema-mismatch check, run the [ACR integration suite](../tests/web/acr_web_test.aln):

```bash
./build/alien --acr --strict-types --lib-dir lib --file tests/web/acr_web_test.aln --run main
# ALL ACR WEB INTEGRATION & SECURITY TESTS PASSED!
# 42
```

## Browser RPC with `wasm32-web`

Compile the [i61 Wasm codec](../lib/web/wasm_rpc.aln) and the [local math server](../tests/web/wasm_rpc_srv.aln). Use `--out-obj` for Wasm; the current codec uses untyped FFI buffer parameters, so leave off `--strict-types` **for the Wasm build only**.

```bash
./build/alien --target wasm32-web --lib-dir lib --file lib/web/wasm_rpc.aln --out-obj client.wasm
./build/alien --acr --strict-types --lib-dir lib --file tests/web/wasm_rpc_srv.aln --out-elf rpc-demo
./rpc-demo
# READY <port> <schema_hash>
```

Set `PORT` and `SCHEMA_HASH` from that line. With Node.js and `fetch` available, run this round trip from a second terminal:

```bash
node tests/web/wasm_rpc_e2e.mjs client.wasm "http://127.0.0.1:$PORT" "$SCHEMA_HASH"
```

In a browser, serve the `.wasm` and [`wasm_bridge.mjs`](../lib/web/wasm_bridge.mjs) as assets. Import `createAlienRpcWasmClient` from the bridge, pass it the Wasm bytes, and call `callHttpUnaryI61` with the endpoint URL, a BigInt, the schema hash as a string, and an optional timeout in milliseconds.

Use same-origin hosting where possible; otherwise you must provide CORS for the custom request header. This particular bridge is an i61 unary client, not a generator for arbitrary schemas or a WebSocket client.

A signed 61-bit value is in `[-2^60, 2^60 - 1]`. Use `BigInt` for exact inputs outside JS's safe integer range; the bridge returns decoded decimal **text**, not a JS number. Bound the input further when the method does arithmetic that could overflow, as the triple demo does in its test inputs.

The bridge uses `AbortController` to bound fetch and body reads, caps response bytes while reading the stream at 1 MiB, and permits up to 16 calls in flight per client. The test checks concurrent unary calls, missing/mismatched schema hashes and rejection of an out-of-range BigInt.

The client object returned by `createAlienRpcWasmClient` exposes `encodeI61`, `encodeI61Into`, `decodeI61Text`, `callHttpUnaryI61`, `createHttpKeepAlivePool` and `close`.

For Node.js load generators and server-side callers, `createHttpKeepAlivePool(url, schemaHash, poolSize, timeoutMs)` opens up to 16 persistent `http:` HTTP/1.1 sockets (via `node:net`, so not in a browser) with prebuilt request headers and returns `{ callSlot(slotIdx, value), close() }`.

Each slot carries one call at a time under the same timeout, size cap and i61 checks; the W7 benchmark uses it for the Wasm arm.

## WebSocket, SSE and Dev Hosting

### RFC 6455 WebSocket codec

[`web.ws`](../lib/web/ws.aln) is a pure codec with no effect tags; the socket loop belongs to your actor. It includes RFC 3174 SHA-1 and Base64 (`ws-sha1`, `ws-base64`, `ws-base64-decode`) for `ws-accept-key`.

- **Upgrade:** `ws-upgrade-validate` checks a `WebReq` against a mandatory, fail-closed Origin allowlist and returns the accept key or a `WebErr`. Serialize the answer with `ws-upgrade-response-bytes` (canonical `101 Switching Protocols`) or `ws-upgrade-error-response-bytes`.
- **Frames:** `ws-encode-frame` writes unmasked server frames with 7-, 16- and 64-bit lengths (control payloads capped at 125 bytes); `ws-encode-masked-frame` writes client frames.
  - `ws-decode-frame` takes a buffer, a require-mask flag and a size cap and returns `WsFrame`, `WsNeedMore` or `WsErr`; `ws-encode-close-payload` builds Close bodies.
- **Messages:** thread a `WsFragment` from `ws-fragment-new` through `ws-fragment-step` (or use `ws-decode-message-frame`) to enforce continuation order and a message size cap; control frames may interleave.

The module imports the ACR WebSocket wire helpers, so compile programs that use it without `--caps none`.

### Server-Sent Events

[`web.sse`](../lib/web/sse.aln) is pure and builds under `--caps none`. `sse-event-bytes` splits multi-line data into `data:` lines and rejects CR, LF or NUL in the event and ID fields (`sse-field-safe-p`).

`sse-comment-bytes` and `sse-retry-bytes` frame heartbeats and reconnection hints, each returning a `Result`. `sse-resp-headers` and `sse-resp-head-bytes` provide the hardened stream headers. Save as `sse.aln`:

```lisp
(import result :as res)
(import web.sse :as sse)

;; Frame one multi-line SSE event and show that a CR/LF in the event name is refused.
(def main () -> (list str)
  (list (match (sse/sse-event-bytes "tick" "line 1\nline 2" "7") ((res/Ok s) s) ((res/Err e) e))
        (match (sse/sse-event-bytes "bad\nname" "x" "") ((res/Ok s) s) ((res/Err e) (cat "rejected: " e)))))
```

```bash
./build/alien --strict-types --caps none --lib-dir lib --file sse.aln --run main
# ("event: tick\nid: 7\ndata: line 1\ndata: line 2\n\n" "rejected: sse: event must be UTF-8 without CR, LF or NUL")
```

### Wasm dev host

[`web.dev_host`](../lib/web/dev_host.aln) is a development server for Alien-UI, AlienPic and SPA work:

- **Setup & ports:** build a `DevHostCfg` from `dev-host-default-cfg`, register in-memory assets with `dev-host-add-asset` (a startup `VerifiedAsset` manifest, MIME types from `dev-mime-for-path`), and start it with `dev-host-ws-start` on port `0` or a fixed port.
  - Pass `0` or a positive port: like the other ACR listeners, a negative port binds all interfaces.
- **HTTP & headers:** serves `GET` and `HEAD` with ETag and `304`, rejects non-loopback `Host` headers (`dev-host-valid-host-p`), and optionally adds `wasm-unsafe-eval` to CSP and COOP/COEP headers.
- **Reload & SSE:** accepts RFC 6455 reload clients on `/__alien_dev/ws` from a loopback Origin allowlist.
  - Push reloads with `dev-reload-notify` on the `dev-host-ws-hub` PID, stream events to a TCP client with `dev-host-send-sse`, and stop with `dev-host-ws-stop`. The [WS and dev-host suite](../tests/web/ws_devhost_test.aln) runs these paths over live sockets.

### Hot-reload server (`alien-dev-v1`)

[`web.dev_reload`](../lib/web/dev_reload.aln) is a dev-only WebSocket server that pushes AMBC bytecode revisions to Alien-UI clients:

- `dev-reload-start` (revision 0) or `dev-reload-start-with` (initial revision and bytecode) binds **127.0.0.1 only** and refuses negative ports.
- Host and Origin must match the bound port, and the client must negotiate `Sec-WebSocket-Protocol: alien-dev-v1` on `/__alien_dev/ws` (`DEV-RELOAD-SUBPROTO`, `DEV-RELOAD-WS-PATH`).
- A new client subscribes and receives the current snapshot atomically. `dev-reload-publish` broadcasts a binary `[rev:u32 LE][ambc]` frame with a monotonic revision; `dev-reload-publish-error` broadcasts a JSON compile error under a new revision. Both return the new revision and the number of clients notified.
- At most 8 clients (`DEV-RELOAD-MAX-CLIENTS`); a client that sends more than 1,024 bytes in total (`DEV-RELOAD-MAX-RX-BYTES`) is closed with code 1009.
- `dev-reload-stop` closes the listener, sends Close 1000 to every client, and waits for the hub to exit.

The [dev-reload suite](../tests/web/slice_w_dev_reload_test.aln) covers the handshake rules, payload codec, revision ordering and clean shutdown.

## Reactive Live Views and Commit-Atomic CDC

Use [`web.live`](../lib/web/live.aln) to validate events and serialize revisioned DOM patches. Keep state transitions pure. Save this as `patch.aln` to emit one text patch for an element with ID `u-count`:

```lisp
(import result :as res)
(import web.live :as live)

;; Encode the change from revision 0 to revision 1.
(def main () -> str
  (match (live/live-patch-encode-json
           (live/make-livepatch 0 1 (list (live/PatchSetText "u-count" "Count: 1"))))
    ((res/Ok json) json)
    ((res/Err e) (error e))))
```

```bash
./build/alien --strict-types --caps none --lib-dir lib --file patch.aln --run main
```

The encoding has an expected revision (`exp`), a new revision (`rev`), and an `ops` array. On a mismatch, reload or resync from a full render instead of applying a patch to the wrong state. Replacement HTML is rendered from `HtmlNode`; don't treat arbitrary JSON received over a socket as a trusted patch.

The supplied browser bootstrap expects a reserved `aw-live-root` element, which ordinary `h-el` ID attributes cannot produce because the renderer prefixes them with `u-`. To use it as written, provide that root in a trusted application shell; otherwise supply an applier that targets your own rendered root.

Mounting an authenticated live endpoint is also application work, not an implicit server route; use the `web.ws` or `web.sse` codecs above for the transport.

[`web.live_acr`](../lib/web/live_acr.aln) supplies two supervised-workflow building blocks, both exercised by the ACR suite above:

1. **Admission:**
   - After authentication and an origin check, mint a short-lived, audience-bound `AttachGrant` and send it as attach data, not in the URL.
   - `LiveAdmissionController` consumes the grant and reserves a bounded `SlotLease` in one actor turn. Bind the lease to the live worker so a monitored exit frees the slot; release it explicitly if startup fails.
2. **Change data capture (CDC):**
   - Publish each committed transaction as a single `DbCommitBatch` with shard, transaction ID, predecessor and all rows; the broker sends whole batches under subscriber credit.
   - A skipped predecessor, exhausted credit or a newer authoritative shard watermark can produce a sticky `CdcGap`. Feed watermarks via `cdc-watermark-sweep` to catch a dropped final commit.
   - Subscribe before reading a resync snapshot, discard already covered commits, and don't acknowledge resync until the snapshot reaches the newest advertised target without moving backwards. Restore credits after processing; if a subscriber's mailbox cannot receive a delivery, it may be dropped and must subscribe and resync again.

`CdcBroker` scaling and shard eviction:

- **Single broker (`cdc-broker-start`):** holds at most 1,024 subscribers in a dense slot table, so one commit fans out in O(N) without per-subscriber map copies.
- **Sharded broker (`CdcShardedBroker`):** for more subscribers, either start one broker per 1,024 (as the W5 benchmark does; faster on W5) or use `cdc-broker-start-sharded` to spawn 1 to 64 relay brokers.
  - `cdc-sharded-subscribe`, `cdc-sharded-ack-credits` and `cdc-sharded-ack-resync` route by subscriber ID; `cdc-sharded-publish-commit`, `cdc-sharded-watermark-sweep` and `cdc-sharded-stop` go to every shard, preserving exact `CdcBroker` ordering, credit and gap invariants. Measure both layouts on your workload.
- **Shard eviction (8,191-shard cap):** a broker keeps delivery state for at most 8,191 shards in its table; past that it evicts the oldest shard and saves each subscriber's state (last delivered transaction and any pending gap) in a per-subscriber sparse side table until the shard returns.
  - Eviction never changes what a subscriber is sent, a stale resync acknowledgement for an evicted shard is still answered with the newer gap target, and a subscriber's exit costs time in proportion to its own saved state.

## In-Process Data and MVCC Leases

[`web.data`](../lib/web/data.aln) provides a `LeaseAuthority` actor, an in-memory `MvccStore`, and a replicated MVCC **`DataPool`** (`data-pool-start`, `data-pool-pk-scan-chunks`, `data-pool-preload-fk-chunks`, `data-pool-pk-scan-with-fk-chunks`, `data-pool-get-row`, `data-pool-insert-auto`, `data-pool-put-row`, `data-pool-stop`). `DataPool` pairs one serialized MVCC Writer actor (FIFO group commit, lossless bulk monotonic `db-txn-stage-unindexed-auto-puts` resolving the schema's declared `i64` PK slot, adaptive write-burst `behind-mask` with confirmed-invalidation retries, and an O(1) double-buffered delta log that rotates when the next commit would exceed `8,192` commits or `16,384` ops in the current half (retaining up to `16,384` commits / `32,768` ops across both halves), proactively pushing rotated `PRDeltaRange` batches to recently active behind Readers and falling back to full snapshot only when a Reader falls outside the retained window or fails delta replay) with `W` delta-replicated Reader actors carrying exact-`tx-id` `ReadCache`s, packing-time shared chunk/byte budgets (`<= 16,384` chunks / `<= 64 MiB` across all streams of a call), and receiver-driven `PRStreamAck` backpressure streaming of whole-row / whole-group [`db.rowpack`](../lib/db/rowpack.aln) chunks (`<= 3,840 B` whenever individual rows/groups fit, staying inside ACR's 4 KiB pooled message nodes and avoiding steady-state `mmap`/`munmap` churn). Pair `DataPool` with `db.rowpack/defrowpack` for compile-time single-pass typed decoding and non-throwing budget-checked streaming public-field JSON via `json/strbuf-push-json-field-*` (always call the generated `validate-<Name>-schema` against your `TableSchema` at startup so column-0 PK alignment, column order, and visibility cannot drift).

Cross-actor messages may still copy values. The module does not automatically connect to [AlienDB](../lib/db/) shards, enforce application row policies, or ship a durable write adapter.

For fenced reads, authorize the principal first, acquire a `DbReadCap` for the chosen snapshot with `lease-acquire`, and check `lease-check-read` at the data boundary. The lease owner registers helper actors with `lease-add-reader` before they read; each helper calls `lease-done-reader` when finished.

Release the lease at the end of the request, not when a keep-alive connection closes. Revocation denies new reads; the authority keeps the pin until registered readers have finished or been fenced.

Your adapter must tie real storage reclamation to that pin lifecycle. The [ACR test](../tests/web/acr_web_test.aln) demonstrates a live helper holding a pin across owner release and TTL fencing freeing it.

A long-lived owner, such as an actor that owns a database root, can avoid a round trip per read with the lease fast paths:

- **`lease-renew`:** extend the TTL of an active, unrevoked lease without dropping the MVCC pin or re-monitoring readers. One round trip.
- **`lease-advance`:** move the pinned `snap-tx` forward (never backward) and refresh the TTL in one round trip.
- **`lease-advance-async`:** fire-and-forget watermark advance that returns the updated `DbReadCap` at once. The older snapshot stays pinned until the authority processes the message in mailbox order; calls from non-owners are ignored.
- **`lease-refresh`:** owner fence refresh in one authority turn and one round trip: advance the lease in place, or replace a revoked, expired or helper-pinned lease with a fresh one after dropping the owner from its readers.
  - An error leaves the old cap untouched, including a request the authority reaches after the caller stopped waiting.
- **`lease-cap-valid-local-p`:** zero-hop local check: true when the snapshot is at or after the cap's `snap-tx` and `now-ms + margin-ms` is within the deadline.

`lease-cap-valid-local-p` is sound **only** inside the monitored lease owner's own actor loop, with a fresh monotonic `now-ms` sample and a nonnegative margin; anywhere else, call `lease-check-read`.

The [W6 benchmark](../bench/web/bench_w6_db.aln) shows the full pattern (local check per read, `lease-refresh` near the deadline, `lease-advance-async` every 64 commits), and the [lease fast-path suite](../tests/web/data_perf_test.aln) checks the safety invariants.

Save as `snapshot.aln` to see an in-process read at a previous commit. This example needs no actor lease because the store is local and immutable. Compile with `--acr` because the module also imports the actor and lease machinery.

```lisp
(import web.data :as data)

;; Read the same key at two committed versions without encoding either value.
(def main () -> (list (? str))
  (let* ((first (data/mvcc-put (data/mvcc-new) "theme" "light"))
         (latest (data/mvcc-put (cdr first) "theme" "dark")))
    (list (data/mvcc-get-at (cdr latest) "theme" (car first))
          (data/mvcc-get-at (cdr latest) "theme" (car latest)))))
```

```bash
./build/alien --acr --strict-types --lib-dir lib --file snapshot.aln --run main
# ("light" "dark")
```

## Compression, Bounded Caching & GCRA Rate Limiting

Three strictly opt-in production batteries provide compression, bounded caching, and GCRA rate limiting (see [the production batteries design](ALIEN-WEB-WAVE7-DESIGN.md)):

- **BREACH-safe compression & conditional HTTP (`web.http_cond`, `web.compress_core`, `web.conditional`, `web.compress`, `web.compress_static`, `web.compress_req`):**
  - Shared RFC 9110 `Accept-Encoding` negotiation, canonical `Vary` merging, strict entity-tag parsing (`if-list-parse`), and `cond-eval` / `cond-write-plan`.
  - Dynamic response compression (`mw-compress`) runs only on audited routes (`CompressPublic` or `CompressExplicitOptInNoSecrets`) above a non-overridable BREACH floor (refusing auth/cookie/secret headers, `no-transform`, and the seven wire CSRF markers). Never stack `mw-compress` with `mw-conditional` or `mw-gzip`.
  - Bounded request decoding (`mw-decompress-req` / `req-decode-body`) caps compressed bytes, decoded bytes, expansion ratio, empty dynamic blocks, and single-member/single-frame structure.
- **Bounded S3-FIFO/TTL cache & HTTP response caching (`web.cache_core`, `web.cache_http`, `web.cache`):**
  - Fixed-K two-actor slot-gate shell (`cache-start`, `cache-get!`, `cache-put!`, `cache-del!`, `cache-purge!`, `cache-stop`) with zero per-call actor spawns or monitors, dual-half slot liveness probes on bind and recycle, hard shard mailbox bounds (`K + persist-window + 64`), and fail-closed `/proc/self/environ` limit checks.
  - `web.cache_http` provides validated `Cache-Control` construction (`cache-control-build`), `response-cache-validate` (`max-value-bytes`, per-principal `authz` + `realm`, explicit `HEAD` overlap), length-framed HTTP keys, binary `AWC1` envelopes, and zero-`!dyn` middleware macros (`mw-response-cache`, `cache-with-response-cache`).
  - `CacheShared` refuses credentials, TLS peer certificates, `Set-Cookie`, secret markers, CSP nonces, `private`, `no-store`, `no-cache`, `max-age=0`, and pre-encoded responses; `CachePerPrincipal` runs `authz` before lookup and never persists entries; `HEAD` hits a `GET` entry only when `head-equivalent-to-get = t` and never populates the cache.
  - Durable persistence (`mvc.cache_repo`) reclaims expired rows on disk during warm-start (in bounded solo batches while streaming 3-row pages directly into shards); for long-running persistent caches, operators should use `cache-purge!` and bounded key spaces (for example avoiding unbounded raw query strings on shared persistent routes).
- **Exact-integer GCRA rate limiting (`web.ratelimit_core`, `web.ratelimit`):**
  - Per-policy isolated tables with idle-only eviction, keyed overflow buckets, HMAC-SHA256 56-bit sharding, and a single joint stage plan (`rl-stages-plan`) enforcing disjoint network and principal policies.
  - Default middleware order (outermost first): `mw-security-headers -> [mw-ratelimit-network] -> mw-jwt-auth -> mw-ratelimit-principal -> mw-decompress-req -> mw-compress -> mw-response-cache -> handler`.

## Transport Conformance: HEAD Framing, Byte Ranges & 103 Early Hints

- **RFC 9110 8.6 `HEAD` framing (`RespHeadLen`):**
  - `(wt/RespHeadLen n)` is a bodyless `HEAD` reply: `n >= 0` sends `Content-Length: n` (the length the matching `GET` carries) and zero body bytes, and a negative `n` omits `Content-Length`.
  - The H1 server (`web-serialize-h1-response`, `web-serialize-h1-parts`, the keep-alive writer), H2 over TLS (`content-length` in the final `HEADERS` with `END_STREAM`, no `DATA`) and H3 (`h3-finalize-resp-for`) all honor it.
  - It is valid only for `HEAD`: a handler that returns it for any other method gets a fail-closed `500`.
  - `wt/resp-head-body` maps a `GET` body to its `HEAD` form: exact byte counts for bytes and HTML, `-1` (omitted length) for a deferred table page.
- **Shared byte ranges (`web.http_cond`):**
  - `range-field`, `range-spec-parse`, `range-resolve`, `range-select`, `if-range-permits-p` and the `Content-Range` helpers implement single byte ranges (`bytes=S-E`, `S-`, `-N`), the one-field-line rule and strong-ETag `If-Range` once; `content-range-parse` and `content-range-unsatisfied-parse` match the range unit case-insensitively.
  - `static-parse-byte-range` and MVC blob storage both use them, so a static asset and a stored blob give the same `206`, `416` or `200` answer for the same fields.
- **RFC 8297 `103 Early Hints`:**
  - Validate `Link` values with `wt/early-hints-validate` (CR, LF, NUL, other controls, a trailing space, empty values, more than 16 hints or a hint over 2,048 bytes fail closed, so H2 never drops a validated hint), then attach them with `wt/resp-with-early-hints`.
  - HTTP/1.1 (plain and TLS) writes `HTTP/1.1 103 Early Hints` with one `link` line per hint immediately before the final response on the same keep-alive connection; H2 sends an interim `HEADERS` frame (`:status 103`, joined `link`, no `END_STREAM`) before the final `HEADERS` and `DATA`.
  - Hints are never sent to HTTP/1.0 clients or before a `304`, `4xx` or `5xx`; H3 and the legacy MVC H1 listener drop them (the unified MVC path serves through `web.server` and `web.tls_split`, so it sends them). Responses without hints take the unchanged hot path; `web-serialize-h1-early-hints` returns the H1 block for custom transports.

```lisp
(import result :as res)
(import web.types :as wt)
(import web.server :as srv)
(def main () -> i64 !io
  (match (wt/early-hints-validate (list "</app.css>; rel=preload; as=style"))
    ((res/Ok hs)
     (let ((r (wt/resp-with-early-hints (wt/resp-text 200 "ok") hs))
           (h (wt/make-webresp 200 nil nil (wt/RespHeadLen 1234) nil)))
       (print (srv/web-serialize-h1-early-hints r))
       (match (srv/web-serialize-h1-response h t nil) ((res/Ok w) (print w)) ((res/Err e) (print e)))
       0))
    ((res/Err e) (print e) 1)))
```

## Full-Stack Demo

[`examples/web/alienweb_fullstack.aln`](../examples/web/alienweb_fullstack.aln) serves a whole app from one native binary: SSR with `SafeHtml` and `SafeHtmlBuilder` over MVCC state, a JSON REST API at `/api/items`, `ALNR` v1 binary RPC at `/rpc`, an RFC 6455 WebSocket at `/ws`, and live SSE at `/events`.

It also serves a `StaticBundle` hosting `/app.js`, `/wasm_bridge.mjs` and `/wasm_rpc.wasm` under the Profile A Wasm CSP. Its `--self-test` mode probes every route live and exits nonzero on failure:

```bash
./build/alien --acr --strict-types -O2 --lib-dir lib --file examples/web/alienweb_fullstack.aln --out-elf fullstack
./fullstack --self-test
# [PASS] alienweb_fullstack self-test passed
./build/alien --target wasm32-web --lib-dir lib --file lib/web/wasm_rpc.aln --out-obj wasm_rpc.wasm
./fullstack --serve --port 0 --wasm-path wasm_rpc.wasm --bridge-path lib/web/wasm_bridge.mjs
```

[`tests/web/browser_e2e_test.mjs`](../tests/web/browser_e2e_test.mjs) drives the same binary end to end:

- **Default Node.js 24 mode (native `fetch`, `WebSocket` and `WebAssembly`):** compiles the server and `wasm32-web` client, then checks SSR escaping, the CSP, `StaticBundle` ETag/`304` and Wasm serving.
  - Also checks 105 live Wasm `ALNR` calls (61-bit BigInt boundaries and fail-closed `412`/`415`/`400` errors), WebSocket and SSE fan-out with Origin gating, and clean `SIGTERM` shutdown.
- **Headless Chromium mode (`--chromium` or `ALIEN_E2E_CHROMIUM=1`):** drives headless Chromium through Playwright and requires zero CSP or console errors; missing Playwright or Chromium is reported as `[SKIP]`.

```bash
node tests/web/browser_e2e_test.mjs
node tests/web/browser_e2e_test.mjs --chromium
```

## Formal Verification

The [AlienWeb Lean 4 file](../bench/verify/web/AlienWebSafety.lean) proves **153 public theorems across 13 models** with Lean core only (no Mathlib, 0 `sorry`, 0 custom axioms; 153 `#print axioms` reports):

1. **`HtmlEscapeSafety` (10 theorems):** HTML text and JSON-script escaping, URL scheme allowlist, `u-` ID prefixing.
2. **`AlpnTlsSafety` (7 theorems):** Unique monotonic TLS write sequence, FIFO KeyUpdate, close-once supervision.
3. **`AlnrStreamSafety` (7 theorems):** Odd monotonic stream IDs, stream phase machine, `GOAWAY` freeze, credit bounds.
4. **`WebSessionProto` (3 theorems):** Session protocol duality for unary, server-stream and live-view sessions.
5. **`LiveCdcFreshness` (5 theorems):** Monotonic CDC watermarks, watermark sweep and resync convergence.
6. **`ReaderFenceLease` (5 theorems):** A pin is released only after revocation and with zero active readers.
7. **`Http1FramingSafety` (17 theorems):** HTTP/1.1 request framing as in `server.aln` (CL/TE classification, strict decimal lengths, smuggling rejections, `411` for chunked without length) and path canonicalization as in `router.aln`.
8. **`SafeHtmlStreamingSoundness` (13 theorems):** The streaming `!strbuf` escapers and URL gate in `html.aln` emit no raw specials and match `HtmlEscapeSafety` byte for byte.
9. **`WsRfc6455FramingSafety` (20 theorems):** Canonical 7/16/64-bit payload lengths, header acceptance as in `ws.aln` (RSV, reserved opcodes, control frames, masking), fragmentation, close codes, XOR mask involution, fail-closed Origin gate.
10. **`StaticBundleCspSafety` (12 theorems):** `static_bundle.aln` path safety and exact-key lookup (no traversal or decoding), `nosniff` on every branch, `no-cache` service-worker files, Profile A CSP script sources, distinct raw and compressed ETags.
11. **`DevReloadProtocolSafety` (12 theorems):** `dev_reload.aln` loopback Host/Origin allowlists, `alien-dev-v1` negotiation, monotonic revisions, atomic subscribe plus snapshot, client and inbound byte caps, Close 1000 shutdown.
12. **`ByteRangeAndRateLimitSafety` (10 theorems):** RFC 9110 single byte-range bounds (`0 <= start <= end < total`, no partial response for an empty body) and token-bucket capacity, capped refill, exact deduction and positive `retry_after` on deny.
13. **`JwtAuthAndMultipartSafety` (32 theorems):**
    - HS256 JWT acceptance (pinned `alg`, 32-byte secret floor, trusted clock, `exp`/`nbf`, MAC non-forgery), PKCE, and constant-time equality.
    - Fail-closed multipart framing and caps, filename sanitizer, non-colliding per-encoding ETags, `q=0` exclusion, traceparent version gating, and 61-bit fixnum-safe rate limiter.

Security and RFC-conformance invariants hardened across core modules:

- **`otel.aln`:** overflow-series cardinality bound, histogram saturation, traceparent versions `01` to `fe` and `tracestate` validation.
- **`auth.aln`:** 61-bit fixnum saturation in the rate limiter and a strict constant-time form-token compare.
- **`upload.aln`:** part-header control bytes, `..` across stripped bytes and RFC 2046 transport padding.
- **`static_bundle.aln`:** `q=0.` and malformed-weight exclusion and quote-aware `If-None-Match`.
- **`ws.aln`:** UTF-8-safe clamping of close reasons in control payloads.
- **`h3_server.aln` & acceptors:** Host and `Content-Length` framing consistency; all four TCP acceptors also drain correctly when an at-cap connection goes down.

They are hand-written models, not a proof of every line of the native server or of an application's policies. The Alien tests exercise the implementation separately.

With Lean 4 installed and `alien-run` on `PATH`, run the narrow proof gate from the repository root:

```bash
PATH="$PWD/build:$PATH" ./bench/verify/run_verify.aln --verify-acr-file bench/verify/web/AlienWebSafety.lean
```

The gate checks the file, runs Lean with warnings treated as errors, and audits axiom reports. A missing Lean binary is not a pass.

Additional Lean 4 proof suites across `bench/verify/web/` bring the total to **925 public / 1,167 total** theorems (`0 sorry`):

- **Production-battery models ([`AlienWebWave6Safety.lean`](../bench/verify/web/AlienWebWave6Safety.lean), `make verify-wave6`):** **194** public theorems covering SSRF classification, webhook dual-key replay, telemetry cardinality, mail header CRLF safety, upload key containment, drain termination, and unified nonce allocation ([design](ALIEN-WEB-WAVE6-DESIGN.md)).
- **Compression, cache & rate-limit models ([`AlienWebWave7Safety.lean`](../bench/verify/web/AlienWebWave7Safety.lean), `make verify-wave7`):** **235** public (**381** total) theorems covering BREACH-safe compression and conditional responses, GCRA rate limiting, bounded S3-FIFO/TTL cache eviction, and OpenAPI secret exclusion ([design](ALIEN-WEB-WAVE7-DESIGN.md)).
- **Transport & range conformance models ([`AlienWebWave75Safety.lean`](../bench/verify/web/AlienWebWave75Safety.lean), `make verify-wave75`):** **49** public (**50** total) theorems covering RFC 9110 §8.6 `HEAD` framing across H1/H2/H3, RFC 9110 §14 byte ranges / `If-Range` / bounded pread slicing across LocalFs/Memory/S3, and RFC 8297 `103 Early Hints`.
- **Live, auth, admin, client & Brotli models ([`AlienWebWave8Safety.lean`](../bench/verify/web/AlienWebWave8Safety.lean), `make verify-wave8`):**
  - **294** public (**379** total) theorems across `LivePatchSafety`, `AuthReplaySafety`, `AdminDisclosureSafety`, `ClientRedirectSafety`, and `BrotliStreamSafety` ([design](ALIEN-WEB-WAVE8-DESIGN.md)).
  - Includes 44 kernel-checked vectors from [`tests/web/w8_vectors.sexp`](../tests/web/w8_vectors.sexp) and whole-prefix SHA-256 pinning in [`AlienWebWave8Safety.pins`](../bench/verify/web/AlienWebWave8Safety.pins).

## Test Suites

Run the consolidated AlienWeb suite via `make test-web` or `build/alien-runner web` (backed by [`tests/web/run_web_tests.aln`](../tests/web/run_web_tests.aln): **49** suites by default / `--fast`, **52** suites with `--full` adding the long fuzz and 20-seed DST stress suites, and `-j N` for parallel pure suites):

```bash
make test-web                                            # 49 default suites
make test-web WEB_TEST_ARGS="--full -j 4"                # 52 full suites
build/alien-runner web                                   # standalone no-make runner (49 default)
build/alien-runner web --full -j 4                       # standalone no-make runner (52 full)
```

Or run individual suites from the repository root. Pure suites build under `--caps none`; the others need `--acr`. Most headers also list `-O1`, `-O2` and `ALIEN_ACR_SIM_SEED` variants; keep `-O1` and `-O2` results identical.

- **[`pure_web_test`](../tests/web/pure_web_test.aln)**
  - **Covers:** Routing, HTML, middleware (JWT, cookies, CSRF, gzip), RPC projections
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/pure_web_test.aln --run main`
- **[`html_perf_test`](../tests/web/html_perf_test.aln)**
  - **Covers:** Fast escapers, URL gate, `SafeHtmlBuilder` and table renderer match the tree renderer bit for bit
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/html_perf_test.aln --run main`
- **[`auth_test`](../tests/web/auth_test.aln)**
  - **Covers:** HS256 JWT, CSRF tokens and middleware, PKCE, rate limiter
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/auth_test.aln --run main`
- **[`upload_test`](../tests/web/upload_test.aln)**
  - **Covers:** Boundary grammar, limits, content-type allowlist, filename sanitization, 1-byte chunk splits, quoted `;` in parameter values, malformed-parameter smuggling
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/upload_test.aln --run main`
- **[`upload_mem_test`](../tests/web/upload_mem_test.aln)**
  - **Covers:** Peak RSS of a 4 MiB part streamed in 1-byte feeds (under 96 MiB growth)
  - **Command:** `./build/alien --strict-types --caps fs-ro --lib-dir lib --file tests/web/upload_mem_test.aln --run main`
- **[`otel_test`](../tests/web/otel_test.aln)**
  - **Covers:** Trace Context parsing and propagation, histogram, Prometheus text, probes
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/otel_test.aln --run main`
- **[`w75_transport_rfc_test`](../tests/web/w75_transport_rfc_test.aln)**
  - **Covers:** Live H1/H2/H3 RFC 9110 8.6 `HEAD` framing (`RespHeadLen` exact length and omitted `Content-Length`), RFC 8297 `103 Early Hints` (HTTP/1.1 keep-alive, HTTP/1.0 suppression, H2 interim `HEADERS`, CR/LF and trailing-space rejection), static-bundle `Range`/`If-Range`/`416` parity and repeated `Range` lines
  - **Command:** `./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/w75_transport_rfc_test.aln --run main`
- **[`static_bundle_range_test`](../tests/web/static_bundle_range_test.aln)**
  - **Covers:** `206`/`416` ranges, empty-asset suffix ranges, `If-Range`, br/gzip negotiation, per-encoding ETags
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/static_bundle_range_test.aln --run main`
- **[`fuzz_proto_huff_test`](../tests/web/fuzz_proto_huff_test.aln)**
  - **Covers:** Deterministic property and mutation fuzzing of Huffman, middleware, RPC, header and patch codecs
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/fuzz_proto_huff_test.aln --run main`
- **[`fuzz_ws_autobahn_test`](../tests/web/fuzz_ws_autobahn_test.aln)**
  - **Covers:** 184 Autobahn-style RFC 6455 cases (sections 1 to 7 and 9 plus upgrade handshakes), each multi-frame case run frame by frame and as one stream
  - **Command:** `./build/alien --strict-types --caps none -O2 --lib-dir lib --file tests/web/fuzz_ws_autobahn_test.aln --run main`
- **[`acr_web_test`](../tests/web/acr_web_test.aln)**
  - **Covers:** Live server, smuggling, TLS 1.3 ALPN, ALNR, CDC, leases
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/acr_web_test.aln --run main`
- **[`h3_server_test`](../tests/web/h3_server_test.aln)**
  - **Covers:** HTTP/3 admission and finalization units, live QUIC loopback, 24 multiplexed streams, `503` bound, clean stop
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/h3_server_test.aln --run xa-cli-main`
- **[`perf_http_alnr_test`](../tests/web/perf_http_alnr_test.aln)**
  - **Covers:** Buffered HTTP/1.1 and ALNR v1 response ordering over loopback
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/perf_http_alnr_test.aln --run main`
- **[`tls_perf_test`](../tests/web/tls_perf_test.aln)**
  - **Covers:** TLS request dispatch and single-owner shutdown
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/tls_perf_test.aln --out-elf tls-perf && ./tls-perf`
- **[`data_perf_test`](../tests/web/data_perf_test.aln)**
  - **Covers:** `LeaseAuthority` fast paths and fencing invariants
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/data_perf_test.aln --run main`
- **[`cdc_perf_test`](../tests/web/cdc_perf_test.aln)**
  - **Covers:** `CdcBroker` subscriber table churn, credit exhaustion, sticky gaps, resync acks, the 1,024 cap
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/cdc_perf_test.aln --run main`
- **[`r101_cdc_columns_regress_test`](../tests/web/r101_cdc_columns_regress_test.aln)**
  - **Covers:** `CdcBroker` shard columns: geometric growth, 8,194 shards with 1,024-slot capacity, eviction that keeps subscriber state
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/r101_cdc_columns_regress_test.aln --run main`
- **[`r101_web_typing_regress_test`](../tests/web/r101_web_typing_regress_test.aln)**
  - **Covers:** Deferred `SafeHtml` table pages over HTTP/1.1 and HTTP/3 in both typing modes, crash while rendering is a 500
  - **Command:** `./build/alien --acr --lib-dir lib --file tests/web/r101_web_typing_regress_test.aln --run xa-cli-main` (and again with `--strict-types`)
- **[`r101_h3_target_regress_test`](../tests/web/r101_h3_target_regress_test.aln)**
  - **Covers:** HTTP/1.1 and HTTP/3 give malformed request targets the same `400`; HTTP/3 refuses targets that are not origin-form or `OPTIONS *`, also on raw request streams with `:scheme` `ftp`
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/r101_h3_target_regress_test.aln --run xa-cli-main`
- **[`r103_cdc_evict_regress_test`](../tests/web/r103_cdc_evict_regress_test.aln)**
  - **Covers:** `CdcBroker` eviction keeps pending gaps (stale resync acks for an evicted shard are re-gapped), the same events with and without eviction over a scripted run, exit cost independent of other subscribers' saved state
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/r103_cdc_evict_regress_test.aln --run main`
- **[`ws_devhost_test`](../tests/web/ws_devhost_test.aln)**
  - **Covers:** RFC 6455 WebSocket, SSE and the Wasm dev host over live sockets
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/ws_devhost_test.aln --run main`
- **[`slice_w_dev_reload_test`](../tests/web/slice_w_dev_reload_test.aln)**
  - **Covers:** `alien-dev-v1` handshake rules, payload codec, revisions, shutdown
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/slice_w_dev_reload_test.aln --run main`
- **[`fuzz_smuggling_test`](../tests/web/fuzz_smuggling_test.aln)**
  - **Covers:** Hostile HTTP/1.1 wire bytes (CL/TE desync, obs-fold, limits) and ALNR frame fuzzing over real sockets
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/fuzz_smuggling_test.aln --run main`
- **[`dst_chaos_test`](../tests/web/dst_chaos_test.aln)**
  - **Covers:** Multi-seed chaos for TLS, admission, CDC and leases: no hangs, no FD leaks
  - **Command:** `for s in 1 42 1337 99999 314159; do ALIEN_ACR_SIM_SEED=$s ./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/dst_chaos_test.aln --run main; done`
- **[`dst_stress_20seed_test`](../tests/web/dst_stress_20seed_test.aln)**
  - **Covers:** 20 fault-injection workload seeds per scheduler seed (half-closed sockets, slowloris, cap bursts, abrupt disconnects, garbage frames) over ALNR, dev reload, dev host and SSE; 5 scheduler seeds give 100 rounds with zero panics, FD leaks or hangs
  - **Command:** `for s in 1 7 42 1337 99999; do ALIEN_ACR_SIM_SEED=$s ./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/dst_stress_20seed_test.aln --run main; done`
- **[`fuzz_ws_html_builder_test`](../tests/web/fuzz_ws_html_builder_test.aln)**
  - **Covers:** WebSocket, SSE, HTML builder and socket-lifecycle regressions
  - **Command:** `./build/alien --acr --strict-types --lib-dir lib --file tests/web/fuzz_ws_html_builder_test.aln --run main`
- **[`fuzz_wave5_adversarial_test`](../tests/web/fuzz_wave5_adversarial_test.aln)**
  - **Covers:** Adversarial fuzzing of proxy IP/CIDR/authority/Forwarded/hop-by-hop, H1 smuggling, Alt-Svc, OpenAPI explorer XSS, OIDC alg confusion and clock skew, multipart framing, `SafeHtml` URL/escape/16 MiB cap/fragments, and live ACR `DrainCoord`/`ProxyPool` leak reclamation
  - **Command:** `./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/fuzz_wave5_adversarial_test.aln --run main`
- **[`webhook_pure_test`](../tests/web/webhook_pure_test.aln)**
  - **Covers:** `X-Alien-Webhook-Id` + `X-Alien-Signature` HMAC dual-key rotation, replay window, eager `ct-eq`, 5-stage SSRF URL/IP classifier (mapped-IPv4, `extra-blocked-cidrs`, >16 DNS fail-closed), overflow-safe backoff
  - **Command:** `./build/alien --strict-types --caps none --lib-dir lib --file tests/web/webhook_pure_test.aln --run main`
- **[`webhook_acr_test`](../tests/web/webhook_acr_test.aln)**
  - **Covers:** Live IP-pinned TLS delivery, fail-closed `load-ca-or-system`, `307`/`308` redirect SSRF re-check, PID-monitored two-tier `WebhookBreakerPool` (64/tenant quota + cross-tenant idle eviction), `2xx` accepted-on-headers snippet rule, dedup cache
  - **Command:** `./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/webhook_acr_test.aln --run main`
- **[`w8_client_pure_test`](../tests/web/w8_client_pure_test.aln)**
  - **Covers:** Pure `web.client_core` config/request validation, duplicate case-folded header rejection, single cross-origin redirect invariant, sensitive-header override, and idempotent retry classifier (`-O2`, `-O1`, `--gc-size 65536`)
  - **Also checks:** Bounded 1,024-entry per-origin exact-integer breaker with eviction and probe release, IPv4-mapped IPv6 and `> 16` DNS SSRF validation, and pure gate reservation/tombstone/wedged-pinning accounting
  - **Command:** `./build/alien --strict-types --caps none -O2 --lib-dir lib --file tests/web/w8_client_pure_test.aln --run main`
- **[`w8_client_acr_test`](../tests/web/w8_client_acr_test.aln)**
  - **Covers:** Live loopback redirect chains, HTTPS-to-HTTP downgrade refusal, cross-origin stripping and sensitive override, literal/mapped/DNS SSRF on hops 1-2, post-redirect retry, distinct per-call `traceparent` spans, and per-hop breaker/probe recovery after worker crash
  - **Also checks:** Per-scope physical keys, TLS non-retry vs plaintext retry, backoff outside worker slots, retry-timer-full fallback, dead-caller reservation reap, fault-injected `CgReserved`/`CgAck`/`CgAckRetire` ring turnover, refused `CgCall` cancel handoff, slow-trickle deadlines, and idempotent `client-stop`
  - **Command:** `ALIEN_WEB_CLIENT_ALLOW_LOOPBACK_TEST=1 ./build/alien --acr --strict-types -O2 --lib-dir lib --file tests/web/w8_client_acr_test.aln --run main`
- **[`fuzz_w8_hostile_test`](../tests/web/fuzz_w8_hostile_test.aln)**
  - **Covers:** Seeded hostile inputs (5,000+ checks with reproducible seeds) across `mvc.auth_cbor` (with `lib/cbor` differential), Brotli/DEFLATE/`inflate_stream` bombs and chunk splits, AlienLive slot/event/replay/diff budgets, `web.client_core` SSRF/header/redirect checks, `mvc.admin_core` allowlists, and `AW8E`/OIDC framing
  - **Command:** `./build/alien --caps none --strict-types -O2 --lib-dir lib --file tests/web/fuzz_w8_hostile_test.aln --run main` (`--run report` prints per-family counts; also `-O1` and `--gc-size 65536`)
- **[`w8_static_gates_test`](../tests/web/w8_static_gates_test.aln)**
  - **Covers:** Source hygiene gates: `web.compress` never imports `brotli`, `zstd`, or `compress_req`; browser asset byte caps and forbidden sinks; every `lib/web` and `lib/mvc` file within 2,000 lines with no `static` forms or retired-directory imports; zero `monitor` calls in bounded client/live/auth/admin modules; zero `U+2014`
  - **Command:** `./build/alien --caps fs-ro --strict-types -O2 --lib-dir lib --file tests/web/w8_static_gates_test.aln --run main`

The HTTP/1.1 differential fuzzer [`fuzz_http_diff_test.mjs`](../tests/web/fuzz_http_diff_test.mjs) sends the same 551 adversarial wire requests to an AlienWeb echo server and a Go `net/http` echo server.

Those 551 inputs (151 structured and 400 seeded random) cover malformed request lines, obs-fold, bare LF, control bytes, conflicting `Content-Length` and `Transfer-Encoding`, pipelined smuggling, and bad percent-encoding.

It fails if AlienWeb ever accepts a request Go rejects, or if both accept a request but disagree on its method or body; AlienWeb being stricter is informational. Run it with `/usr/bin/node tests/web/fuzz_http_diff_test.mjs [--seed N] [--random N]`; it prints `[SKIP]` without `build/alien` or `/usr/bin/go`.

Other Node.js end-to-end checks (need `node`; report as skipped when missing):
- [`browser_e2e_test.mjs`](../tests/web/browser_e2e_test.mjs), [`wasm_rpc_e2e.mjs`](../tests/web/wasm_rpc_e2e.mjs), [`slice_w_wasm_test.mjs`](../tests/web/slice_w_wasm_test.mjs)
- [`slice_w_host_test.mjs`](../tests/web/slice_w_host_test.mjs), [`alienpic_e2e_test.mjs`](../tests/web/alienpic_e2e_test.mjs)

## Benchmarks and Tuning

The [published web benchmark snapshot](../bench/web/README.md) has the full rates, latency, memory, checksums and methodology. Every arm uses four workers on Linux x86-64 and every response checksum is verified on every run.

The core suite is the median of 5 runs; the 14-stack and extended suites are the median of 3. The C and Rust columns are minimal hand-written `epoll` baselines with hard-coded routes, not feature-complete stacks.

### Core suite (median of 5)

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-1-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-1-light.svg"><img src="assets/bench/web-1-light.svg" alt="AlienWeb W1: Dynamic JSON API (req/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-2-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-2-light.svg"><img src="assets/bench/web-2-light.svg" alt="AlienWeb W3: Typed Binary RPC (RPC/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-3-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-3-light.svg"><img src="assets/bench/web-3-light.svg" alt="AlienWeb W4: Escaped SSR HTML (pages/s)" width="390"></picture>
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench/web-4-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench/web-4-light.svg"><img src="assets/bench/web-4-light.svg" alt="AlienWeb W8a: HTTP + 10k KV (req/s)" width="390"></picture>
</p>

**Headline results (`RUNS=5` core sweep):**
- **W1 Dynamic JSON API:** **444,534 req/s** (**1.05x** C `-O3`, **2.65x** Go, **3.82x** Node; **486.0k** vs. C `455.2k` in sustained 320k interleaved A/B, **1.07x** C).
- **W3 Typed Binary RPC:** **454,885 RPC/s** (**1.03x** C `-O3`, **1.29x** Go, **1.78x** Node).
- **W4 Escaped SSR HTML:** **89,141 pages/s** default 16 KiB nursery (**1.25x** C `-O3`, **15.26x** Go) and **104,326 pages/s** at 64 KiB nursery (**1.47x** C `-O3`, **17.86x** Go, **7.27x** Node, lower `p99` than C).
- **W8a HTTP + 10k KV:** **457,208 req/s** (**1.01x** C `-O3`, **2.50x** Go, **3.70x** Node; **489,488** vs. C `455,590` in matched sustained 320k interleaved A/B, **1.07x** C).

<details>
<summary>Full core suite benchmark table (median of 5)</summary>

- **W1: Dynamic routed JSON API:**
  - **Unit:** req/s
  - **AlienWeb (`--acr -O2`):** **444,534**
  - **C `-O3`:** 423,450
  - **Go 1.27:** 167,883
  - **Node.js v24:** 116,397
  - **AlienWeb vs. C / Go / Node:** 1.05x / 2.65x / 3.82x
- **W3: ALNR v1 unary binary RPC:**
  - **Unit:** RPC/s
  - **AlienWeb (`--acr -O2`):** **454,885**
  - **C `-O3`:** 439,709
  - **Go 1.27:** 352,923
  - **Node.js v24:** 255,328
  - **AlienWeb vs. C / Go / Node:** 1.03x / 1.29x / 1.78x
- **W4: Escaped SSR, 100-row table (16 KiB nursery):**
  - **Unit:** pages/s
  - **AlienWeb (`--acr -O2`):** **89,141**
  - **C `-O3`:** 71,033
  - **Go 1.27:** 5,841
  - **Node.js v24:** 14,349
  - **AlienWeb vs. C / Go / Node:** 1.25x / 15.26x / 6.21x
- **W4: Escaped SSR, 100-row table (64 KiB nursery):**
  - **Unit:** pages/s
  - **AlienWeb (`--acr -O2`):** **104,326**
  - **C `-O3`:** 71,033
  - **Go 1.27:** 5,841
  - **Node.js v24:** 14,349
  - **AlienWeb vs. C / Go / Node:** 1.47x / 17.86x / 7.27x
- **W8a: HTTP plus 10k in-memory KV:**
  - **Unit:** req/s
  - **AlienWeb (`--acr -O2`):** **457,208**
  - **C `-O3`:** 454,685
  - **Go 1.27:** 183,075
  - **Node.js v24:** 123,735
  - **AlienWeb vs. C / Go / Node:** 1.01x / 2.50x / 3.70x

</details>

- **Memory footprint:** AlienWeb peaks at 7.35 to 13.84 MB per workload (vs. C `-O3` 2.53 to 2.75 MB, Go 12.03 to 21.59 MB, Node.js 352.35 to 400.11 MB; C keeps lowest RSS and lower `p50` on W1/W8a).
- **W3 latency & codec path:** W3 beats C by 3.5% (`454,885` vs. `439,709` RPC/s) using direct ACR TCP hooks, an inline word codec, an unpacked 1-entry unary method fast loop, and a 1 ms `ReqEnv` cache.
- **W4 SWAR escaper & N64:** default-nursery W4 beats C `-O3` by 25.5% (`89,141` vs. `71,033` pages/s, lower `p99`), and `N64` reaches **104,326 pages/s** (**1.47x** C `-O3`, lower `p50` and `p99` at `234.5` / `771.0 us` vs. C `266.3` / `795.6 us`) with clean-run text escaping and single-pass SWAR URL verification.

### Popular web frameworks (14 stacks, median of 3)

Same load generator, request budgets, and checksums for every stack (`./bench/web/run_stacks_bench.sh`). W3 is raw-TCP only and is reported in the core suite above; Ruby rows (`*`) come from a matched `W=4` run with Ruby gems installed.

**Headline results:**
- **W1 JSON API:** **571,058 req/s** (**1.01x** Rust `-O3` with `p99` 318.6 vs. 402.9 us; **1.79x** Bun, **2.71x** Go, **5.28x** Fastify, **6.94x** aiohttp, **46.9x** FastAPI, **262x** Django).
- **W4 Escaped SSR:** **79,994 pages/s** (**1.06x** C `-O3`, lower `p99` than both C and Rust; leads every managed runtime and framework).
- **W8a HTTP + 10k KV:** **455,294 req/s** (leads every managed runtime and framework; trails bare-metal C `-O3` and Rust `-O3` at 0.82x to 0.93x).

<details>
<summary>Full 14-stack web framework benchmark table (median of 3)</summary>

- **AlienWeb-O2:**
  - **W1 JSON (req/s):** **571,058**
  - **W4 SSR (pages/s):** **79,994**
  - **W8a HTTP + KV (req/s):** **455,294**
- **C `-O3` (GCC 11.5):**
  - **W1 JSON (req/s):** 615,541
  - **W4 SSR (pages/s):** 75,236
  - **W8a HTTP + KV (req/s):** 557,202
- **Rust `-O3` (rustc 1.99):**
  - **W1 JSON (req/s):** 563,998
  - **W4 SSR (pages/s):** 88,826
  - **W8a HTTP + KV (req/s):** 516,890
- **Bun 1.3.11:**
  - **W1 JSON (req/s):** 319,158
  - **W4 SSR (pages/s):** 22,725
  - **W8a HTTP + KV (req/s):** 257,832
- **Go 1.27 `net/http`:**
  - **W1 JSON (req/s):** 210,552
  - **W4 SSR (pages/s):** 5,914
  - **W8a HTTP + KV (req/s):** 211,010
- **Node.js v24 raw:**
  - **W1 JSON (req/s):** 93,492
  - **W4 SSR (pages/s):** 14,476
  - **W8a HTTP + KV (req/s):** 75,002
- **Node.js v24 + Fastify 5:**
  - **W1 JSON (req/s):** 108,061
  - **W4 SSR (pages/s):** 14,983
  - **W8a HTTP + KV (req/s):** 101,941
- **Node.js v24 + Express 5:**
  - **W1 JSON (req/s):** 69,927
  - **W4 SSR (pages/s):** 13,427
  - **W8a HTTP + KV (req/s):** 93,446
- **Python aiohttp:**
  - **W1 JSON (req/s):** 82,291
  - **W4 SSR (pages/s):** 4,755
  - **W8a HTTP + KV (req/s):** 77,806
- **Python FastAPI + Uvicorn:**
  - **W1 JSON (req/s):** 12,185
  - **W4 SSR (pages/s):** 2,344
  - **W8a HTTP + KV (req/s):** 15,554
- **Python Flask + Gunicorn:**
  - **W1 JSON (req/s):** 2,325
  - **W4 SSR (pages/s):** 1,071
  - **W8a HTTP + KV (req/s):** 3,541
- **Python Django + Gunicorn:**
  - **W1 JSON (req/s):** 2,179
  - **W4 SSR (pages/s):** 306
  - **W8a HTTP + KV (req/s):** 2,952
- **Ruby 3.4 + YJIT, Puma + Rack `*`:**
  - **W1 JSON (req/s):** 39,112
  - **W4 SSR (pages/s):** 10,251
  - **W8a HTTP + KV (req/s):** 41,963
- **Ruby 3.4 + YJIT, Puma + Sinatra `*`:**
  - **W1 JSON (req/s):** 15,876
  - **W4 SSR (pages/s):** 7,273
  - **W8a HTTP + KV (req/s):** 20,889

</details>

AlienWeb peaks at 3.69 to 6.30 MB across all three workloads. Python is CPython 3.9.25, so treat it as a lower bound for newer Python releases.

### Extended protocols & core sweep (`RUNS=5`)

<p align="center">
  <img src="assets/alienweb-protocols.svg" alt="AlienWeb Extended Protocol and Core HTTP/1.1 Benchmark Results (640px mobile-friendly)" width="640">
</p>

Matched `RUNS=5` alternating-order sweep (`W=4` workers) with exact per-round samples recorded in [`bench/web/results_protocols.json`](../bench/web/results_protocols.json) and rendered via [`bench/web/render_svg.aln`](../bench/web/render_svg.aln).

Response checksums are byte-identical across arms (except W4 Go, which emits equivalent HTML entities checked for determinism):

- **Extended protocol arms + pure-Alien HTTP/3 (leads every head-to-head arm):**
  - **W2 (TLS 1.3 + HTTP/2 JSON):** **38,511 req/s** (**1.50x** Go 1.27 median, **1.42x** less memory: `10.66` vs. `15.11 MB`, **2.12x** lower `p50`).
  - **W2b (HTTP/3 + QUIC JSON):** **29,207 req/s** (peak `31,089`, `550 us` `p50`, `13.59 MB` server RSS with pooled H3 workers).
  - **W5 (Live CDC fan-out, 1,000 subscribers):** **1,360,601 deliv/s** (**1.65x** Go median, **52.8%** lower `p99`).
  - **W5 (Live CDC fan-out, 5,000 subscribers):** **983,092 deliv/s** (**1.24x** Go median, **56.8%** lower `p99`; Go uses less RSS at 5k actors: `87.8` vs. `162.1 MB`).
  - **W6 (Web + DB MVCC, 10k rows):** **95,658 req/s** (**1.05x** Go median, lower `p99`: `917` vs. `976 us`).
  - **W7 (`wasm32-web` Browser RPC):** **49,736 req/s** (**2.64x** Node.js JSON median, **11.3x** less server memory: `7.30` vs. `82.59 MB`).
- **Core HTTP/1.1 & Binary RPC (same `RUNS=5` sweep):** leads every baseline across all four workloads, including minimal hand-written C `-O3` (**1.05x** W1, **1.04x** W3, **1.38x** default / **1.47x** N64 W4, **1.06x** W8a), Bun (**1.57x-4.04x**), Go (**1.20x-18.95x**), and Node.js (**1.77x-6.20x**).

<details>
<summary>Full extended &amp; core protocol breakdown (RUNS=5)</summary>

- **W2: TLS 1.3 + HTTP/2 JSON, 16 streams:**
  - **Unit:** req/s
  - **AlienWeb:** **38,511** (`10.66 MB`)
  - **Reference baseline:** Go 1.27: 25,601 (`15.11 MB`)
  - **AlienWeb vs. reference:** **1.50x** (1.42x less RSS)
- **W2b: HTTP/3 + QUIC JSON, 16 lanes (`h3_server`):**
  - **Unit:** req/s
  - **AlienWeb:** **29,207** (`13.59 MB`)
  - **Reference baseline:** pure-Alien client & server
  - **AlienWeb vs. reference:** pooled H3 workers
- **W5: Live CDC, 1,000 subscribers (1:1 actors):**
  - **Unit:** deliv/s
  - **AlienWeb:** **1,360,601** (`55.7 MB`)
  - **Reference baseline:** Go 1.27: 826,238 (`21.7 MB`)
  - **AlienWeb vs. reference:** **1.65x** (53% lower p99)
- **W5: Live CDC, 5,000 subscribers (1:1 actors):**
  - **Unit:** deliv/s
  - **AlienWeb:** **983,092** (`162.1 MB`)
  - **Reference baseline:** Go 1.27: 794,211 (`87.8 MB`)
  - **AlienWeb vs. reference:** **1.24x** (57% lower p99; Go lower RSS)
- **W6: AlienWeb + AlienDB MVCC (10k rows):**
  - **Unit:** req/s
  - **AlienWeb:** **95,658** (`14.0 MB`)
  - **Reference baseline:** Go 1.27: 90,823 (`13.8 MB`)
  - **AlienWeb vs. reference:** **1.05x** (lower p99)
- **W7: `wasm32-web` ALNR RPC vs. Node JSON:**
  - **Unit:** req/s
  - **AlienWeb:** **49,736** (`7.30 MB`)
  - **Reference baseline:** Node.js: 18,852 (`82.6 MB`)
  - **AlienWeb vs. reference:** **2.64x** (11.3x less server RSS)
- **W1: Dynamic JSON API (HTTP/1.1):**
  - **Unit:** req/s
  - **AlienWeb:** **446,813** (`12.81 MB`)
  - **Reference baseline:** C -O3: 426,455 / Bun: 214,105 / Go: 155,934
  - **AlienWeb vs. reference:** **1.05x** C / **2.09x** Bun / **2.87x** Go
- **W3: Typed Binary RPC (`ALNR` v1):**
  - **Unit:** RPC/s
  - **AlienWeb:** **424,172** (`7.34 MB`)
  - **Reference baseline:** C -O3: 408,012 / Go: 352,446 / Bun: 269,760
  - **AlienWeb vs. reference:** **1.04x** C / **1.20x** Go / **1.57x** Bun
- **W4: Escaped SSR HTML (100-Row Table):**
  - **Unit:** pages/s
  - **AlienWeb:** **77,308** (`9.60 MB`; `N64`: **82,319**)
  - **Reference baseline:** C -O3: 55,870 / Bun: 19,130 / Go: 4,080
  - **AlienWeb vs. reference:** **1.38x** C / **4.04x** Bun / **18.95x** Go
- **W8a: HTTP/1.1 + 10k In-Memory KV:**
  - **Unit:** req/s
  - **AlienWeb:** **421,915** (`13.87 MB`)
  - **Reference baseline:** C -O3: 396,985 / Bun: 250,393 / Go: 163,217
  - **AlienWeb vs. reference:** **1.06x** C / **1.69x** Bun / **2.58x** Go

</details>

Go emits different but equivalent HTML entities on W4 (as do Jinja2 and Ruby `CGI.escapeHTML`); each entity group is checked for run-to-run determinism. W8a exercises an in-memory KV lookup; W6 is the durable AlienDB plus lease-fence measurement.

W2 uses pooled H2 handler workers, response HPACK caching, and batched writer events; W2b shares the same pooled-worker design. W5 at 5,000 subscribers uses more memory than Go (`160.4` vs. `83.2 MB`). See the [remaining gaps](../bench/web/README.md#remaining-runtime-level-gaps).

### TechEmpower-Style 5-Endpoint HTTP + AlienDB Benchmark & Starter API

See the [TechEmpower-style benchmark](../bench/web/techempower/README.md) and the [AlienWeb benchmark overview chart](assets/alienweb-benchmarks.svg) for a 5-endpoint HTTP/1.1 + database suite (`/json`, `/db`, `/queries?queries=20`, `/fortunes`, `/updates?queries=20`).

It compares AlienWeb + AlienDB against Go, Bun, Node.js, and Python + SQLite on matched `W=4` workers.

For a standalone strict-typed AlienWeb + AlienDB starter service with a built-in `--self-test`, see [`examples/web/starter_api.aln`](../examples/web/starter_api.aln).

```bash
./bench/web/run_web_bench.sh              # W1, W3, W4 (default and 64 KiB nursery), W8a
./bench/web/run_stacks_bench.sh           # 14 stacks: W1, W3, W4, W8a
RUNS=3 ./bench/web/run_extended_bench.sh  # W2, W5, W6, W7
./build/alien --acr --strict-types -O2 --lib-dir lib --file bench/web/bench_w2b_h3.aln --out-elf /tmp/w2b && /tmp/w2b  # W2b
./bench/web/profile_web.aln w1 w3 w4 w8a  # perf/strace profile of AlienWeb vs. C -O3
./bench/web/techempower/run_te_bench.aln -- /tmp/te-results.json  # 5-endpoint TechEmpower-style HTTP+DB suite
```

Benchmark prerequisites and runtime tuning:

- **Tools & methodology:** you need Go for the shared load generator and the W2, W5 and W6 baselines; every other stack is optional and a missing tool prints `[SKIP] <stack>: <tool> not found`. Compare throughput together with p50/p99 latency and peak memory, using the same worker and request budgets.
- **Worker & nursery tuning:** tune `ALIEN_ACR_WORKERS` for the standalone binary and measure `ALIEN_ACR_NURSERY_KB` on allocation-heavy pages rather than assuming a bigger nursery always wins (W4 gains 28% from 64 KiB; other workloads may not). See [ACR runtime tuning](ACR.md) for the worker and nursery controls.
- **Resource budgets:** for plain HTTP, set body, socket and timeout budgets through `WebServerOpts`; do not increase them solely to meet a throughput target. The TLS entry point does not expose those options.

---

## Building Full-Stack Web Apps with AlienMVC (`mvc`)

`web` gives you direct control over HTTP/1.1, TLS 1.3 + HTTP/2, `SafeHtml`, `ALNR` RPC, and live streams.

When you are building a full-stack web application (models, forms, sessions, CSRF, migrations, background jobs, and real-time updates) or sharing domain schemas and live sync across Web, AlienTouch, Native Desktop, and AlienOS, use **[AlienMVC (`mvc`)](ALIEN-MVC-GUIDE.md)** on top of `web`:

- **Compile-time MVC macros**: `defschema`/`defmodel` (`db` MVCC + delta-replicated `MvcRepo`), `defview`/`deflayout` (single-pass `SafeHtmlBuilder` with zero raw-HTML escape hatch), `defroutes` (path-first `BearerScopeTable`), `defcontroller` (inlined `before-action` chains), `defjob`, and `defapp`.
- **Multi-platform live sync**: pair `mvc.stream` (HTML DOM patches for browsers) with `mvc.sync_broker` (`mvc-delta-v1` SSE with session `sid` or Bearer `"jwt:" + jti` grants) so one AlienWeb server synchronizes AlienTouch, Native Desktop, and AlienOS clients from the same AlienDB store.
- **Kernel `WebReq.peer-addr` & production wiring**: [`web.server`](../lib/web/server.aln) (H1) and [`web.tls_split`](../lib/web/tls_split.aln) (TLS 1.3 H1 and H2) populate `WebReq.peer-addr` once per accepted TCP socket via `acr_net/acr-tcp-peer-addr` with zero per-request syscall overhead (`web.h3_server` keeps `""` fail-closed until `acr_h3` exposes QUIC peer addresses).
  - Unlocks live `web.proxy/proxy-extract-client` trusted CIDR attribution, loopback `/metrics` authentication in [`mvc.prod`](../lib/mvc/prod.aln), and cooperative `SIGTERM`/`SIGINT` graceful drain (`acr-signal-wait`).
- **Next steps**: see the **[AlienMVC User Guide](ALIEN-MVC-GUIDE.md)**, the **[Alien App Builder Guide](ALIEN-APP-BUILDER-GUIDE.md)**, the **[Flagship Multi-Tenant SaaS Showcase](../examples/mvc/alienmvc_saas.aln)**, and the runnable **[Universal AlienPic Web Server](../examples/alienpic/mvc/web_app.aln)**.
