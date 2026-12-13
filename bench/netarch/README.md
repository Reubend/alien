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

Latest CPU-163 9-rep wall-time medians (`results.json`, GCC 15.2.1, Go 1.27.3, Node v24.19.0, Python 3.14.10; all arms `med/min <= 1.13`, **4/6 `#1`**):

- **`tar` (`#1` overall):** Alien **11.76 ms** (**1.70x** faster than C `19.95 ms`, **3.11x** faster than Go `36.53 ms`, **8.04x** faster than Python `94.60 ms`)
- **`zip-store` (`#1` overall):** Alien **12.61 ms** (**3.41x** faster than Go `42.94 ms`, **3.50x** faster than C `44.12 ms`, **6.81x** faster than Python `85.94 ms`)
- **`zip-deflate` (`#1` overall):** Alien **82.75 ms** (**2.88x** faster than Go `238.17 ms`, **3.36x** faster than C `278.01 ms`, **3.63x** faster than Python `300.76 ms`)
- **`asn1` (`#1` overall):** Alien **61.16 ms** (**1.19x** faster than C `73.01 ms`, **4.56x** faster than Go `278.77 ms`)
- **`dns` (Active WIP):** Alien **31.63 ms** (beats Go `45.77 ms` by **1.45x**; trails C `17.32 ms`)
- **`http1` (Active WIP):** Alien **19.46 ms** (beats Go `99.54 ms` by **5.11x**; trails C `11.48 ms`)

Open compiler optimization opportunities on trailing rows:

- **Zero-copy `str` slice views and `strbuf` capacity hoisting (`dns`, `http1`):** `dns/dec-rrs`, `dns/dec-name-oneptr`, `http1/parse-headers-loop`, and `http1/fmt-headers-loop` allocate per-token substrings and repeatedly call `rt_fbip_strbuf_push_str`. Borrowed input slices and compile-time `strbuf` reservation hoisting remain Active WIP to close `dns` (`< 16.8 ms`) and `http1` (`< 11.1 ms`) vs C.
