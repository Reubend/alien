# FLAC Audio Codec Benchmark

Compares pure-Alien FLAC decode and encode (`lib/flac_dec.aln`, `lib/flac_enc.aln`) against `soundfile` (`libsndfile`/`libFLAC`) and the `flac` CLI on a 60-second stereo PCM stream with exact SHA-256 PCM parity (`b24551ddd4e84ff944f08de4893d60ba163925acab7b11f906c18a52d97266c5`).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/audio/run.aln --out-json bench/audio/results.json
```

## Verified Results & Active WIP (`results.json`, 3 Rounds)

- **1-core decode (`Active WIP` vs `libFLAC`):** Alien `115.76 ms` (MD5 verified) / `76.12 ms` (no MD5) vs `soundfile`/`libFLAC` `49.44 ms` and `flac` CLI `64.09 ms`.
- **1-core encode (`Active WIP` vs `libFLAC`):** Alien level 5 `301.69 ms` / level 8 `334.02 ms` vs `soundfile`/`libFLAC` `71.89 ms` / `191.82 ms` and `flac` CLI `74.06 ms` / `197.33 ms`.
- **16-core multicore throughput (Alien parallel `pmap-vec`; baselines are single-core):** Alien 16-core decode `69.80 ms` (MD5 verified) / `38.81 ms` (no MD5) and 16-core encode `48.49 ms` (level 5) / `48.56 ms` (level 8). Single-core Rice residual decoding and LPC autocorrelation auto-vectorization remain `Active WIP (optimization in progress)`.
