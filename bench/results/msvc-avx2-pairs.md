# MSVC AVX2 paired comparison, 2026-12-21

These measurements compare the SIMD engines at `69e58b7` and `35210ff`
in one process. The [paired driver](../host/compare.md) alternates which
build goes first. It times 24,000 frames of guitar DI through the deluxe
capture with `/O2 /fp:precise` and AVX2 + FMA. It excludes prewarm.

The table shows the median of 31 paired speedups after two warmup pairs.
A value above 1 means the new kernel was faster. Each cell gives **Lite /
Full**. The Ryzen 5 3600 ran Windows 11 Pro and MSVC 19.51.36260 on logical
processor 4. The three GitHub Actions runners used Windows build 26100 and
MSVC 19.52.37032. The two 7763 columns are separate runs.

| Frames | Ryzen 5 3600 | [EPYC 9V74][zen] | [EPYC 7763][first] | [EPYC 7763][second] |
| ---: | ---: | ---: | ---: | ---: |
| 8 | 1.123 / 1.008 | 1.269 / 1.008 | 1.334 / 0.993 | 1.340 / 1.001 |
| 9 | 1.136 / 1.049 | 1.198 / 1.342 | 1.298 / 1.264 | 1.297 / 1.277 |
| 10 | 1.139 / 1.054 | 1.218 / 1.344 | 1.324 / 1.266 | 1.321 / 1.281 |
| 11 | 1.143 / 1.055 | 1.205 / 1.340 | 1.303 / 1.261 | 1.295 / 1.278 |
| 12 | 1.134 / 1.056 | 1.194 / 1.346 | 1.289 / 1.266 | 1.279 / 1.281 |
| 13 | 1.136 / 1.060 | 1.223 / 1.343 | 1.316 / 1.263 | 1.322 / 1.276 |
| 14 | 1.140 / 1.061 | 1.214 / 1.341 | 1.315 / 1.256 | 1.311 / 1.277 |
| 15 | 1.134 / 1.061 | 1.208 / 1.344 | 1.309 / 1.260 | 1.310 / 1.276 |
| 16 | 1.270 / 1.061 | 1.216 / 1.342 | 1.132 / 1.253 | 1.142 / 1.274 |
| 24 | 1.679 / 1.002 | 1.190 / 1.201 | 1.164 / 1.150 | 1.169 / 1.159 |
| 31 | 1.603 / 1.077 | 1.220 / 1.359 | 1.188 / 1.270 | 1.196 / 1.292 |
| 32 | 1.335 / 1.035 | 1.229 / 1.349 | 1.187 / 1.257 | 1.197 / 1.278 |
| 48 | 1.592 / 1.037 | 1.184 / 1.351 | 1.182 / 1.252 | 1.190 / 1.278 |
| 64 | 1.528 / 1.043 | 1.208 / 1.358 | 1.210 / 1.263 | 1.214 / 1.283 |

At 9 and 15 frames the 9V74 took 158.41 and 95.95 ns/sample for Lite,
down from 190.20 and 116.21. Full at eight frames was close to even,
including a 0.993 ratio on one 7763. The runner logs give the median
times and the 20th and 80th percentiles of the ratios. These are kernel
measurements. They cannot predict scheduling delays in an audio host.

On all four systems the 16 files matched bit for bit at block sizes
1 through 64 and with varying in-place blocks. The two deluxe captures
also matched locally at block limits 9, 15 and 16 and with AVX, SSE2 and
scalar builds at 64.

[zen]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50856488996/job/156966701659
[first]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50856488996/job/156966700926
[second]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50856488996/job/156966701570
