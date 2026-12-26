#!/usr/bin/env bash
# Execute from anywhere with a native Blood 0.0.23 and Clang on Linux.
set -euo pipefail
cd "$(dirname "$0")/../.."
d="$PWD/experimental/blood"
out=$(mktemp -d)
trap 'rm -rf -- "$out"' EXIT
cc=${CC:-clang}
cxx=${CXX:-clang++}
blood version
"$cc" --version
uname -sm
"$d/build.sh" "$out/libnam.a"
include=(-I"$d" -I"$out" -Iengines/simd/a2lite -Iengines/simd/a2full -Inamb -Ireference)
objects=("$out/lite.o" "$out/full.o" "$out/namb.o" "$out/libnam.a" -lm -pthread -ldl)
"$cc" -O2 -c namb/namb_reader.c -o "$out/namb.o"
"$cc" -O2 -c reference/a2_reference.c -o "$out/ref.o"
"$cc" -O2 -Ireference -ffp-contract=off -c test/accuracy/a2_reference_f32.c -o "$out/ref32.o"
echo '#include "nam_a2_blood.h"' > "$out/engine.h"
for model in lite full; do
    "$cc" -O3 -DNDEBUG -c "engines/simd/a2$model/nam_a2$model.c" -o "$out/$model.o"
    for f in init load_weights prewarm prewarm_constant set_weights process reset; do
        echo "#define nam_a2${model}_$f blood_nam_a2${model}_$f" >> "$out/engine.h"
    done
done
# Only redirect the test's public entry points. Keep the upstream test,
# double reference and its separate, non-contracting float yardstick intact.
"$cc" -O2 "${include[@]}" -include "$out/engine.h" -c test/accuracy/accuracy.c -o "$out/check.o"
"$cc" "$out/check.o" "$out/ref.o" "$out/ref32.o" "${objects[@]}" -o "$out/check"
"$out/check" test/golden_input.raw test/captures/*.namb
for model in lite full; do
    flags=()
    if [[ $model == full ]]; then flags=(-DA2_FULL); fi
    "$cxx" -std=c++20 -O3 -DNDEBUG "${flags[@]}" "${include[@]}" "$d/bench.cpp" \
        "${objects[@]}" -o "$out/bench"
    "$out/bench" "test/captures/deluxe-a2$model.namb"
done
