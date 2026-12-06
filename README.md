# Print Spool Budget

Estimate paper and tray refills before sending mixed print jobs. The offline CLI reads a small TSV manifest, not document contents. It accounts for per-copy blank sides and booklet padding, then carries unused tray sheets into the next job.

## Build and try

```sh
c++ -std=c++17 -O2 plan.cpp -o print-spool-budget
./print-spool-budget 100 examples/open-day.tsv
sh test.sh
```

The synthetic open-day run requires **169 sheets**, **one reload**, and leaves **31 sheets** in the final tray. It also reports 80 unused page positions across collated handouts and booklets.

## Input and assumptions

Use tab-separated columns `job`, `pages`, `copies`, `mode` in that order, with one nonempty job per line. Numeric inputs are positive whole numbers up to 1,000,000. The CLI plans jobs in file order with one initially full tray of uniform paper. On refill it restocks a completely empty tray, not a partially used one. It does not count a refill when the last sheet finishes a job; the next job's demand triggers that refill.

- `simplex`: one logical page per sheet.
- `duplex`: two logical pages per sheet, rounded up for each copy.
- `booklet`: four logical pages per folded sheet, rounded up for each separate copy. No imposition or printing is performed.

The blank column counts unused page positions, not extra physical sheets. No setup waste, covers, mixed media, or printer-specific restrictions are modeled. The report is TSV. Exit 0 means a plan was generated; exit 2 means invalid input or a read error (no partial report).
