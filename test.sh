#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
${CXX:-c++} -std=c++17 -O2 -Wall -Wextra -Werror -pedantic plan.cpp -o "$tmp/print"
printf 'job\tsheets_per_copy\tsheets\tblanks\treloads\ttray_left\nHandout\t3\t90\t30\t0\t10\nProgram\t3\t75\t50\t1\t35\nSign\t1\t4\t0\t0\t31\nTOTAL\t-\t169\t80\t1\t31\n' > "$tmp/expected"
"$tmp/print" 100 examples/open-day.tsv > "$tmp/actual"
diff -u "$tmp/expected" "$tmp/actual"
printf 'job\tpages\tcopies\tmode\nA\t2\t1\tsimplex\nB\t2\t3\tduplex\nC\t1\t1\tbooklet\n' > "$tmp/jobs"
"$tmp/print" 2 "$tmp/jobs" > "$tmp/actual"
printf 'job\tsheets_per_copy\tsheets\tblanks\treloads\ttray_left\nA\t2\t2\t0\t0\t0\nB\t1\t3\t0\t2\t1\nC\t1\t1\t3\t0\t0\nTOTAL\t-\t6\t3\t2\t0\n' > "$tmp/expected"
diff -u "$tmp/expected" "$tmp/actual"
for bad in 0 -3 1000001 nope; do
 status=0; "$tmp/print" "$bad" "$tmp/jobs" > "$tmp/actual" 2>/dev/null || status=$?
 [ "$status" -eq 2 ] && [ ! -s "$tmp/actual" ] || exit 1
done
printf 'job\tpages\tcopies\tmode\nA\t1\t1\tsimplex\nB\t1\t2\tnone\n' > "$tmp/jobs"
status=0; "$tmp/print" 5 "$tmp/jobs" > "$tmp/actual" 2>"$tmp/errors" || status=$?
[ "$status" -eq 2 ] && [ ! -s "$tmp/actual" ]
grep -q 'unknown print mode at row 3' "$tmp/errors"
echo '7 CLI scenarios passed.'
