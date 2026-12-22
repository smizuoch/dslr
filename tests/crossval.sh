#!/bin/sh
# Estimates the real accuracy with 5-fold cross-validation: every student is
# predicted once, by a model that never saw them during training.
# usage: tests/crossval.sh dataset_train.csv [optimizer]
# The house must be the 2nd column.
set -eu
[ $# -eq 1 ] || [ $# -eq 2 ] ||
	{ echo "usage: $0 dataset_train.csv [optimizer]" >&2; exit 1; }
bin=${DSLR_BIN:-$(cd "$(dirname "$0")/.." && pwd)}
data=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cd "$tmp"
for k in 0 1 2 3 4; do
	awk -v k=$k 'NR == 1 || NR % 5 != k' "$data" > train.csv
	awk -F, -v OFS=, -v k=$k 'NR == 1 { print; next }
		NR % 5 == k { print $2 > "truth"; $2 = ""; print }' "$data" > valid.csv
	"$bin/logreg_train" train.csv "${2:-batch}" > /dev/null
	"$bin/logreg_predict" valid.csv weights.csv > /dev/null
	tail -n +2 houses.csv | cut -d, -f2 | paste -d, - truth > fold
	awk -F, -v k=$k '$1 == $2 { ok++ }
		END { printf "Fold %d: %.2f%% (%d/%d)\n", k + 1, 100 * ok / NR, ok, NR }' fold
	cat fold >> all
done
awk -F, '$1 == $2 { ok++ }
	END { printf "Total:  %.2f%% (%d/%d)\n", 100 * ok / NR, ok, NR }' all
