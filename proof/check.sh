#!/bin/sh
# Build the whole development from scratch and print the axioms the main
# theorems depend on. Expects Lean 4.15.0 (`lean`, `lake`) on PATH, e.g.
#   export PATH=/opt/lean/lean-4.15.0-linux/bin:$PATH
set -e
cd "$(dirname "$0")"
lean --version
rm -rf .lake/build
lake build
lake env lean Audit.lean
if grep -rnE '\bsorry\b|\badmit\b|^axiom ' Tauraro Tauraro.lean; then
  echo "FOUND sorry/admit/axiom"; exit 1
else
  echo "OK: no sorry/admit/axiom in sources"
fi
