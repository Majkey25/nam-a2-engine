# Clang AVX2 paired comparison, 2026-12-22

These measurements compare `15b8f47` with `44d0b88` on a Ryzen 5 3600
under Windows 11, with AVX2 + FMA. Each cell is the median paired speedup
of A2-Lite over the baseline. Above 1 is faster. The headings give the
Clang version and optimization level: 18.1.8 with the MinGW target, 20.1.8
and 22.1.8 with the MSVC target. Plain `/O2` in clang-cl is LLVM's `-O3`.

| Frames | 18 `-O2` | 18 `-O3` | clang-cl 20 `/O2` | 20 `-O3` | 22 `-O2` | 22 `-O3` |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1.001 | 1.000 | 0.994 | 0.996 | 1.004 | 0.999 |
| 2 | 1.006 | 1.005 | 0.995 | 0.993 | 0.999 | 0.999 |
| 4 | 1.002 | 1.008 | 0.991 | 0.999 | 1.003 | 1.001 |
| 8 | 1.002 | 1.005 | 0.994 | 0.999 | 1.004 | 0.999 |
| 9 | 1.385 | 1.323 | 1.308 | 1.312 | 1.351 | 1.293 |
| 10 | 1.362 | 1.317 | 1.299 | 1.297 | 1.351 | 1.286 |
| 11 | 1.366 | 1.318 | 1.303 | 1.307 | 1.347 | 1.283 |
| 12 | 1.381 | 1.316 | 1.299 | 1.300 | 1.346 | 1.288 |
| 13 | 1.377 | 1.310 | 1.301 | 1.311 | 1.347 | 1.281 |
| 14 | 1.354 | 1.309 | 1.300 | 1.300 | 1.349 | 1.280 |
| 15 | 1.363 | 1.305 | 1.284 | 1.297 | 1.341 | 1.285 |
| 16 | 1.002 | 1.011 | 0.999 | 0.995 | 0.999 | 1.000 |
| 17 | 1.309 | 1.485 | 1.463 | 1.451 | 1.325 | 1.434 |
| 24 | 1.292 | 1.460 | 1.453 | 1.421 | 1.317 | 1.416 |
| 25 | 1.278 | 1.262 | 1.258 | 1.253 | 1.247 | 1.235 |
| 31 | 1.275 | 1.252 | 1.251 | 1.253 | 1.252 | 1.231 |
| 32 | 0.998 | 1.002 | 1.000 | 0.998 | 1.002 | 0.996 |
| 33 | 1.185 | 1.210 | 1.195 | 1.197 | 1.187 | 1.170 |
| 40 | 1.182 | 1.200 | 1.195 | 1.183 | 1.182 | 1.175 |
| 48 | 1.165 | 1.207 | 1.204 | 1.188 | 1.171 | 1.203 |
| 56 | 1.135 | 1.133 | 1.148 | 1.128 | 1.128 | 1.124 |
| 64 | 1.123 | 1.100 | 1.094 | 1.097 | 1.118 | 1.086 |
| varying | 1.229 | 1.245 | 1.237 | 1.226 | 1.221 | 1.218 |

Each process links two copies of the baseline, one as a control, and two of
the candidate. The table shows the first of those. All four run in random
order on the same state, 24,000 frames of guitar DI per pass and 11 rounds
per block size. A cell pools four process launches for each of the `deluxe`,
`5153` and `jc` captures. The "varying" row cycles through every size from 1
to 64. The control measured 0.987 to 1.008. This four-copy driver is not in
the repository, so the commands under [Reproduce](#reproduce) do not
regenerate this table.

Blocks of 1 to 8, 16 and 32 frames run the same machine code as before,
behind one size check. The first copy of the candidate measured 0.991 to
1.011 there and the second 0.990 to 1.016. The same code moves by a few
percent when the linker places it elsewhere. I checked this with the
clang-cl 20 build only: over 36 random layouts at 2, 8, 16 and 32 frames, the
old and new kernels averaged within 0.3% of each other, with a similar spread.

Three single launches of the unmodified [compare.c](../host/compare.md) on the
same PC measured 1.08 to 1.43 at the other sizes, and 0.985 to 1.010 at 8, 16
and 32 frames.

## With AVX2 enabled for the whole build

With `-mavx2 -mfma`, `-march=haswell` or `/arch:AVX2`, Clang inlined both
kernels of `44d0b88` into one function. `7de48fb` marks them `noinline`. The
existing kernel then compiles to the same instructions as in `15b8f47`, and
builds without those flags produce the same object as `44d0b88`. I checked
this with Clang 20.1.8 and 22.1.8, and `/arch:AVX2` with clang-cl 20.1.8.

These are mean speedups over the baseline across 24 random link layouts on
the Ryzen 5 3600, with the deluxe capture. The baseline against itself gave
0.996 to 1.002.

| Frames | Clang 22 `-O3 -mavx2 -mfma`, `44d0b88` | `7de48fb` | clang-cl 20 `/O2 /clang:-O2 /arch:AVX2`, `44d0b88` | `7de48fb` |
| ---: | ---: | ---: | ---: | ---: |
| 2 | 1.035 | 1.001 | 0.995 | 1.004 |
| 8 | 1.039 | 1.001 | 1.003 | 1.007 |
| 12 | 1.300 | 1.281 | 1.342 | 1.357 |
| 16 | 0.993 | 1.005 | 0.993 | 1.001 |
| 24 | 1.440 | 1.450 | 1.291 | 1.312 |
| 48 | 1.192 | 1.194 | 1.163 | 1.172 |
| 64 | 1.093 | 1.087 | 1.115 | 1.124 |

The single function was not slower overall. With Clang 22 it was 3 to 4%
faster at 2 and 8 frames. Separate functions keep those sizes on the code
they had before.

## What did not work

Adding the three-vector tiles to the existing kernel function made Clang's
code for the narrower tiles slower. With Clang 22 at `-O3` it measured 0.96 at
1 to 8 frames, 0.94 at 16 and 0.96 at 32. This is why they are a second kernel.

In an exploratory run with Clang 20, MSVC's pointer per tap and channel
measured 0.90 to 0.95 at 1 to 16 frames, and MSVC's grouping for A2-Full
measured 0.97 to 0.98 at 1, 4 and 24 frames. Clang builds use neither.

## Audio checks

All six builds matched the baseline bit for bit over random block sizes,
seven captures, noise, impulses, denormals, resets and capture switches.
`compare.c` found no difference at any block size from 1 to 64, or at build
limits of 9, 15, 16, 31 and 32. Four builds with AVX2 enabled throughout
matched in the same way at the default limit. For A2-Full, the old and new
sources compile to the same object. That is an identity check, not a timing
result.

## Reproduce

These commands check exact output over all 16 files, then time one launch on
one capture per model, with one copy of each build. Run them from the
repository root in a POSIX shell with Clang. Add `-mavx2 -mfma` to both
compiler lines for a build with AVX2 enabled throughout.

```sh
d=$(mktemp -d)
git archive 15b8f47 engines/simd | tar -x -C "$d"
for m in a2lite a2full; do
  old=; for f in init set_weights prewarm prewarm_constant reset load_weights process instruction_set; do
    old="$old -Dnam_${m}_$f=old_$f"
  done
  full=; if [ $m = a2full ]; then full=-DA2_FULL; fi
  clang -std=c11 -O3 $old -c "$d/engines/simd/$m/nam_$m.c" -o "$d/old.o"
  clang -std=c11 -O3 $full -Iengines/simd/$m -Inamb bench/host/compare.c \
    engines/simd/$m/nam_$m.c namb/namb_reader.c "$d/old.o" -o "$d/$m"
  "$d/$m" test/golden_input.raw weights/$m.namb test/captures/*-$m.namb
  "$d/$m" --time test/golden_input.raw test/captures/deluxe-$m.namb
done
```

## Other machines

These were measured separately and are not in the tables above, which come
from one Ryzen 5 3600. All of them ran the unmodified `compare.c` on the
deluxe capture, built from `059e6b6`.

- A Core i7-10610U with Clang 20.1.8 measured 1.115 to 1.319 at `-O2` and
  1.091 to 1.476 at `-O3` at the sizes that use the new kernel. At 8, 16 and 32
  frames it measured 0.991 to 1.007 and 0.989 to 1.003. These are medians of
  six launches per level.
- [Shared runners][first] with Clang 18.1.3 on Ubuntu (EPYC 9V45 and 9V74) and
  clang-cl 20.1.8 on Windows (EPYC 7763) measured 1.09 to 1.37 at the sizes
  that use the new kernel.

The two Ubuntu jobs in that first run are marked failed. A separate check of
the object files compared the wrong ones because their names collided. The
exact-output, accuracy and timing steps passed. The [corrected check][fixed]
passed, and so did the [final run][final] on `4b6da4a`.

## Limits

All timings use the default block limit of 64. They cover the engine only, not
a host or an audio driver. Apple's Clang keeps the previous kernel.

[first]: https://github.com/Majkey25/nam-a2-engine/actions/runs/51018249679
[fixed]: https://github.com/Majkey25/nam-a2-engine/actions/runs/51019055092
[final]: https://github.com/Majkey25/nam-a2-engine/actions/runs/51022482555
