# PDF Writer & Reader Benchmark (`pdf`)

Compares pure-Alien PDF generation and parsing (`lib/pdf*.aln`) against Python `fpdf2` and `pypdf` on a 200-page document across 7 repetitions (`results.json`).

## Run

```sh
PATH="$PWD/build:$PATH" ./bench/pdf/run_pdf_bench.aln --out-json bench/pdf/results.json
```

## Verified Results (`results.json`, 200 Pages, 7 Reps)

- **Write 200-page PDF (`#1`):** Alien **`90.5 ms`** (`10.2 MiB` RSS) vs `fpdf2` `4,019.5 ms` (`58.9 MiB` RSS, **44.4x** faster and **5.8x** lower RSS).
- **Read Alien-generated PDF (`#1`):** Alien **`64.3 ms`** (`6.9 MiB` RSS) vs `pypdf` `1,228.5 ms` (`34.8 MiB` RSS, **19.1x** faster and **5.1x** lower RSS).
- **Read `fpdf2`-generated PDF (`#1`):** Alien **`71.4 ms`** (`6.8 MiB` RSS) vs `pypdf` `1,234.5 ms` (`34.8 MiB` RSS, **17.3x** faster and **5.1x** lower RSS).
