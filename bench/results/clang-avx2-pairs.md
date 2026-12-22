# Clang AVX2 paired comparison, 2026-12-22

These measurements compare `15b8f47` with `44d0b88` on a Ryzen 5 3600
under Windows 11, with AVX2 + FMA. Each cell is the median paired speedup
of A2-Lite over the baseline. Above 1 is faster. The headings give the
Clang version and optimization level.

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
the candidate. They run in random order on the same state, 24,000
frames of guitar DI per pass and 11 rounds per block size. A cell pools four
process launches for each of the `deluxe`, `5153` and `jc` captures. The
"varying" row cycles through every size from 1 to 64. The control measured
0.987 to 1.008.

Blocks of 1 to 8, 16 and 32 frames run the same machine code as before,
behind one size check. They measured 0.991 to 1.011. The same code moves by a
few percent when the linker places it elsewhere: over 36 random layouts at
2, 8, 16 and 32 frames, the old and new builds averaged within 0.3% of each
other, with a similar spread.

The unmodified [compare.c](../host/compare.md) gave the same picture: 1.08 to
1.43 at the other sizes, and 0.985 to 1.010 at 8, 16 and 32 frames.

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
limits of 9, 15, 16, 31 and 32. A2-Full compiles to the same object code.

## Limits

One processor was measured. Clang's Linux builds were compiled and compared
as machine code, not run. Apple's Clang keeps the previous kernel.
