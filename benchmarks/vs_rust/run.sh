#!/usr/bin/env bash
# Expanded head-to-head benchmark suite vs Rust.
# Usage: benchmarks/vs_rust/run.sh [tauraroc] [label]
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
TC="${1:-$HERE/../../tauraroc}"; LABEL="${2:-tauraro}"
OUT="${OUT:-/tmp/vs_rust_$LABEL}"; mkdir -p "$OUT"
RUNS="${RUNS:-5}"
BENCHES="${BENCHES:-compute_nbody map_wordfreq parse_csv threads_chan mutex_counter}"
cat > "$OUT/wait4_rss.c" <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
int main(int argc, char **argv) {
    if (argc < 2) return 2;
    pid_t p = fork();
    if (p == 0) { execv(argv[1], argv + 1); _exit(127); }
    int st = 0; struct rusage ru;
    wait4(p, &st, 0, &ru);
    fprintf(stderr, "RSS_KB:%ld\n", ru.ru_maxrss);
    return WIFEXITED(st) ? WEXITSTATUS(st) : 1;
}
EOF
cc -O2 "$OUT/wait4_rss.c" -o "$OUT/wait4_rss" || exit 1
med() { sort -n | awk '{a[NR]=$1} END{print a[int((NR+1)/2)]}'; }
for b in $BENCHES; do
    "$TC" "$HERE/$b.tr" -o "$OUT/$b" >/dev/null 2>"$OUT/$b.err" || { echo "$LABEL $b BUILDFAIL"; head -n 5 "$OUT/$b.err"; continue; }
    ms_list=""; rss_list=""; chk=""
    for i in $(seq "$RUNS"); do
        out="$("$OUT/wait4_rss" "$OUT/$b" 2>"$OUT/$b.rss")"
        chk="$(printf '%s\n' "$out" | head -n 1)"
        t="$(printf '%s\n' "$out" | sed -n 's/TIME_MS://p')"
        r="$(sed -n 's/RSS_KB://p' "$OUT/$b.rss")"
        ms_list="$ms_list$t
"
        rss_list="$rss_list$r
"
    done
    ms="$(printf '%b' "$ms_list" | med)"
    rss="$(printf '%b' "$rss_list" | med)"
    printf '%-12s %-14s median_ms=%-6s rss_kb=%-8s checksum=%s\n' "$LABEL" "$b" "$ms" "$rss" "$chk"
done
