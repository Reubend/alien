# Network and archive round-trip benchmarks

Run on Linux after `make -j6 compiler tools`. Select an idle CPU in the process affinity mask and an existing private scratch directory. The runner resets common profiling environment variables, uses the real system interpreters, pins each child, and rotates the order of arms in every timing round. It runs every eligible arm through a full SHA-256 check before recording timings for a workload.

```sh
export PATH="$PWD/build:$PATH"
# Optional: build a reference from any compatible revision, using the same compiler.
mkdir -p "$scratch/before"
git archive "$before_revision" lib | tar -x -C "$scratch/before"
build/alien -O2 --strict-types --caps io,fs --lib-dir "$scratch/before/lib" \
  --file bench/netarch/driver.aln --bin "$scratch/alien-before"
./bench/netarch/run.aln "$cpu" "$scratch" "$scratch/alien-before" 9
```

Pass `-` instead of the reference ELF to omit that arm. The runner writes `results.json` into a fresh `netarch.*` directory under scratch. Timings include process startup, one buffered file read, both codec directions, and materializing canonical output. A timed sample checks output length and a sampled byte; full SHA-256 and output-file writes are untimed. Wall and CPU times use Linux `wait4`. Peak RSS is whole-process KiB; `ALLOC_BYTES` is total allocation from a separate Alien GC-stat run, not a comparable metric for other runtimes. Results retain per-round wall samples and start/end uptime. A loaded run is diagnostic, not an architectural ceiling.

- **`dns`:**
  - **Operation:** Decode 20,000 compressed responses with A, AAAA, CNAME, MX, TXT, SRV, SOA and EDNS0, then serialize without compression
  - **Verification bytes:** Independently generated uncompressed wire responses
- **`asn1`:**
  - **Operation:** Decode 6,000 PEM bundles of two synthetic Ed25519 X.509 certificates, parse and re-emit each DER tree, and wrap it as PEM
  - **Verification bytes:** Original canonical PEM, including both validity time forms; no signature validation is timed
- **`http1`:**
  - **Operation:** Parse and serialize 20,000 alternating keep-alive requests and two-chunk responses
  - **Verification bytes:** Canonical header bytes and one-chunk response bodies
- **`zip-store`, `zip-deflate`, `tar`:**
  - **Operation:** Pack and extract 500 files with about 12 MiB of mixed-entropy payloads. TAR exercises USTAR and long-path PAX; ZIP DEFLATE uses nominal level 6
  - **Verification bytes:** Ordered length-prefixed paths and complete member data, not necessarily identical packed containers

The [C comparator](baseline.c) uses libresolv, OpenSSL ASN.1/PEM and libarchive, plus a bounded HTTP scanner. The [Go comparator](baseline.go) uses `encoding/asn1`, `encoding/pem`, `net/http`, `archive/tar` and `archive/zip`. Python uses `http.client`, `http.server`, `tarfile`, `zipfile` and `base64`. Node uses `Buffer` and hand-written framing, with no archive arm. Other DNS and DER comparators materialize the fixture-profile fields and reserialize them, but do not reproduce every Alien validation rule. The C HTTP arm likewise does not implement the full HTTP state machine. Equal verification hashes establish the same output for these inputs, not identical validation or compression effort. Only synthetic local inputs are used; no live DNS/HTTP I/O or filesystem archive extraction is involved.

## Differential and exact-size checks

Run the same [differential driver](diff.aln) against the before and after `--lib-dir` trees. Compile at `-O1`, `-O2` and `--target aarch64-linux -O2`, always with `--caps none --strict-types`. Run each ELF with `--call main`; repeat the native tiers with `--gc-size 65536`, and run the AArch64 ELF under `qemu-aarch64`. The four returned SHA-256 values cover 2,048 fixed-order cases each, hashing framed successful values, formats, and errors. [The exact-limit driver](bounds.aln) has `tar-bounds`, `zip-bounds`, `http-bounds`, and `der-bounds` entries, each returning `t` on success. Run those entries in separate processes.

To sanitize the C baseline, build with `-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer` in place of `-O2`, using the same `-lresolv -lcrypto -larchive` link flags (or `-l:libarchive.so.13` when only the Linux runtime is installed). Run it on the six emitted inputs, passing `archive.bin` for both ZIP modes and TAR.

## Current Results and Open Compiler Optimization Opportunities

Latest CPU-131 GCC 15.2.1 wall-time medians ([`results.json`](results.json), 7 rounds, Python 3.14.10, `clang 21.1.0` C ASan+UBSan clean):

- **`zip-deflate` (`#1` overall):** Alien **96.92 ms** (`96.12 ms` CPU; **2.84x** faster than C `275.58 ms` libarchive/zlib, **2.40x** faster than Go `232.55 ms`, **3.09x** faster than Python `299.89 ms`).
- **`zip-store` (`#1` overall):** Alien **25.69 ms** (`25.34 ms` CPU; **1.70x** faster than C `43.56 ms`, **1.64x** faster than Go `42.08 ms`, **3.40x** faster than Python `87.29 ms`).
- **`asn1` (`#1` overall):** Alien **64.37 ms** (`63.81 ms` CPU; **1.13x** faster than C OpenSSL `72.47 ms`, **4.34x** faster than Go `279.47 ms`, **6.69x** faster than Node `430.88 ms`, **7.10x** faster than Python `456.96 ms`).
- **`tar` (Active WIP vs C):** Alien **25.23 ms** (beats Go `36.53 ms` by `1.45x` and Python `97.90 ms`; vs C libarchive `21.03 ms`).
- **`http1` (Active WIP vs C):** Alien **20.64 ms** (beats Go `99.64 ms` by `4.83x`, Node `190.82 ms`, Python `568.73 ms`; vs C scanner `11.73 ms`).
- **`dns` (Active WIP vs C):** Alien **34.84 ms** (beats Go `44.67 ms` by `1.28x`, Node `291.49 ms`, Python `490.72 ms`; vs C libresolv `17.40 ms`).

Open compiler optimization opportunities on trailing rows:

- **Zero-copy `str` slice views and `strbuf` capacity hoisting (`dns`, `http1`, `tar`):** `dns/dec-rrs`, `dns/dec-name-oneptr`, `http1/parse-headers-loop`, and `http1/fmt-headers-loop` allocate per-token substrings and repeatedly call `rt_fbip_strbuf_push_str`. Borrowed input slices and compile-time `strbuf` reservation hoisting would remove most per-record allocations (`Active WIP`).
