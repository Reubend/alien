# Binary wire codec benchmark

Run from a Linux checkout with `build/alien` and `build/alien-run`. Choose one mostly idle logical CPU from `taskset -pc $$`, preferably with an idle SMT sibling. The runner pins every measured process to that CPU, rotates arm order every round, and does not overlap samples.

```sh
export PATH="$PWD/build:$PATH"
scratch=$(mktemp -d)
# Optional: use the same compiler for the before and after driver binaries.
mkdir "$scratch/reference"
git archive 27e0404e lib | tar -x -C "$scratch/reference"
build/alien --lib-dir "$scratch/reference/lib" --strict-types --caps io,fs -O2 \
  --file bench/wire/driver.aln --bin "$scratch/before"
./bench/wire/run.aln 0 "$scratch" "$scratch/before" 9
```

Replace `0` with the chosen CPU. Pass `-` instead of the reference executable to omit the before arm. Results go to a fresh `wire.*` subdirectory of `SCRATCH`. Run on an idle system for publication. The runner records the load average before and after sampling, all wall-time samples, and tool versions. No comparator imports anything beyond its language's standard library. Go module and toolchain downloads are disabled. Node and Python run via their direct binaries, not shell wrappers.

## Workloads

Each fixture describes 3,600 synthetic telemetry events with variable-length binary attachments and a mix of ASCII and multilingual route names. The fixture writer emits prescribed wire bytes without using the codecs under test.

- **`protobuf`:**
  - **Input bytes:** 2,944,595
  - **Operation:** Schema-guided decode and deterministic encode of a batch with nested messages, varints, signed zigzag, fixed32, fixed64, doubles and packed uint32 samples.
- **`msgpack`:**
  - **Input bytes:** 2,802,275
  - **Operation:** Decode and minimal re-encode an array of ordered RPC maps with nested arrays, integers, floats, booleans, nil, text and binary.
- **`cbor`:**
  - **Input bytes:** 2,822,831
  - **Operation:** Decode a tagged batch with indefinite arrays and maps, then emit Core Deterministic CBOR.
- **`cbor-det`:**
  - **Input bytes:** 2,815,632
  - **Operation:** Strict deterministic decode and re-encode of the canonical representation of that same batch.

Each arm materializes decoded scalars and container structure before emission. C, Rust and Go use compact preorder tapes, and Node and Python use trees. Blobs and UTF-8-validated text may borrow the input. The comparison codecs are intentionally **fixture-subset implementations**, not substitutes for full protocol libraries: for example, they require ordered, unique text keys, and the CBOR float subset is binary64 values that need all 64 bits. They do not implement all the compatibility and resource-limit checks performed by Alien's public codecs. The Proto arm is schema-guided for the declared benchmark fields; the reference arms do not parse or reflect on arbitrary `.proto` files.

MsgPack and CBOR emit outputs at or below 4 MiB directly into sized affine builders. Above that threshold they use borrowed fragments and one final concatenation: freezing a `strbuf` copies its storage, so a full-size builder would otherwise add a second payload-sized allocation near the 64 MiB cap.

Every arm must match the pinned full SHA-256 of the output before it is timed. The `cbor` input and output digests differ. The timed processes still materialize the entire output but check only a 64-byte sample, so neither full hashing nor writing multi-megabyte files dominates the timing. Reported wall, user+system CPU and peak RSS are process-level medians from the shared Linux `wait4` adapter. They include process startup, fixture read and any schema initialization. `ALLOC_BYTES` is an Alien GC counter collected in a separate invocation, not a comparable cross-runtime heap statistic. Missing allocation counters for other arms are intentional.

## Open Compiler Optimization Opportunities (Active WIP)

- **Protobuf, MsgPack, CBOR, and CBOR-det (Active WIP vs C, Rust, and Go):** Latest CPU-160 medians ([`results.json`](results.json), 7 rounds, GCC 15.2.1, Clang 21.1.0 C ASan+UBSan clean): `msgpack` **10.78 ms** (vs C 5.73 ms), `cbor-det` **12.75 ms** (down from 14.16 ms; vs Rust 5.30 ms), `cbor` **15.24 ms** (vs Rust 5.64 ms), `protobuf` **21.15 ms** (vs Rust 5.19 ms). Direct zero-`DWMsg` `dec-msg-loop` and zero-`EWFields` `em-fields` in `lib/protobuf.aln` cut ~7.5 MiB of intermediate trampoline allocations and ~3.7 ms on Protobuf, while lazy schema parsing in `bench/wire/driver.aln` removed Protobuf schema parsing from non-Protobuf runs. Closing the remaining gap requires compiler-level arena/scalar-replacement optimization over immutable decoded node trees (`PbMsg`, `MsgPackVal`, `CborVal`) and reducing process startup + whole-file I/O overhead on sub-15 ms CLI runs. Set `ALIEN_OUT_JSON=bench/wire/results.json` to regenerate [`results.json`](results.json) directly from `./bench/wire/run.aln`.

## Byte-for-byte regression

The [differential corpus](../../tests/wire_diff_test.aln) emits exact Result diagnostics, decoded values and re-encoded bytes. It exercises 5,200 distinct framed inputs and their unframed variants per format, plus BigInt constructor cases. It includes short and overlong varints, malformed group ends, incompatible packing, UTF-8 boundaries, reserved tags, non-preferred float widths, indefinite CBOR, duplicate keys, and nesting and size caps.

Build the corpus twice with the same compiler and compare stdout, once with `--lib-dir "$scratch/reference/lib"` and once with `--lib-dir lib`:

```sh
build/alien --lib-dir lib --strict-types --caps io -O2 \
  --file tests/wire_diff_test.aln --bin "$scratch/diff-current"
"$scratch/diff-current" > "$scratch/current.out"
```

Repeat for `-O1`, `-O2`, each with `--gc-size 65536`, and `--target aarch64-linux -O2` (run the latter with `qemu-aarch64`). The corpus wrapper needs only `io` to print results; the actual library modules compile with `--caps none --strict-types`.
