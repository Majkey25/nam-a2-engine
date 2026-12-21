# MSVC AVX2 paired comparison, 2026-12-21

These measurements compare `69e58b7` with `4d26bd9`. The [paired driver](../host/compare.md)
times 24,000 frames of guitar DI through the deluxe captures in one
process, alternating which build runs first. Both use AVX2 + FMA and
`/O2 /fp:precise`. Initialization and prewarm are outside the timer.

Each cell shows **Lite / Full**. Values are median paired speedups over
31 pairs after two warmup pairs. Above 1 is faster. The headings give the
CPU and MSVC version. The Ryzen ran on logical processor 4. Each linked
runner log includes the individual median times and the 20th and 80th
percentiles of the ratios.

| Frames | Ryzen 5 3600, 19.51 | [Xeon 8573C, 19.44][intel] | [EPYC 7763, 19.44][old] | [EPYC 9V45, 19.52][zen] | [EPYC 7763, 19.52][new] |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 8 | 1.134 / 1.010 | 1.010 / 1.013 | 1.020 / 0.997 | 1.175 / 1.002 | 1.358 / 1.001 |
| 9 | 1.149 / 1.062 | 1.248 / 1.038 | 1.456 / 1.124 | 1.179 / 1.221 | 1.335 / 1.276 |
| 10 | 1.163 / 1.062 | 1.274 / 1.030 | 1.447 / 1.123 | 1.175 / 1.218 | 1.336 / 1.276 |
| 11 | 1.148 / 1.064 | 1.262 / 1.041 | 1.451 / 1.123 | 1.177 / 1.215 | 1.334 / 1.274 |
| 12 | 1.162 / 1.071 | 1.264 / 1.030 | 1.450 / 1.130 | 1.178 / 1.223 | 1.335 / 1.276 |
| 13 | 1.144 / 1.077 | 1.268 / 1.041 | 1.441 / 1.122 | 1.172 / 1.216 | 1.332 / 1.271 |
| 14 | 1.155 / 1.072 | 1.264 / 1.033 | 1.436 / 1.121 | 1.173 / 1.211 | 1.324 / 1.270 |
| 15 | 1.156 / 1.061 | 1.245 / 1.039 | 1.441 / 1.122 | 1.174 / 1.210 | 1.332 / 1.278 |
| 16 | 1.291 / 1.063 | 1.027 / 1.044 | 1.028 / 1.112 | 1.153 / 1.220 | 1.153 / 1.272 |
| 24 | 1.668 / 1.024 | 1.179 / 1.034 | 1.296 / 1.076 | 1.188 / 1.124 | 1.167 / 1.158 |
| 31 | 1.638 / 1.083 | 1.191 / 1.069 | 1.281 / 1.149 | 1.098 / 1.214 | 1.177 / 1.284 |
| 32 | 1.345 / 1.047 | 1.014 / 1.042 | 0.989 / 1.122 | 1.163 / 1.208 | 1.211 / 1.278 |
| 48 | 1.646 / 1.052 | 1.099 / 1.040 | 1.122 / 1.112 | 1.225 / 1.203 | 1.207 / 1.279 |
| 64 | 1.556 / 1.049 | 1.104 / 1.027 | 1.097 / 1.118 | 1.209 / 1.202 | 1.212 / 1.280 |

## What changed on MSVC 19.44

[Desktop testing][coffee] found a slowdown on the i5-8500T at 8 to 16
and 32 frames. The same issue reproduced on AMD. A control comparing the
baseline to itself also showed a bias with [separate history buffers][before].
The driver now resets and prewarms the same storage for each pass and
compares separate outputs. At 32 frames the control measured 1.001 in
both 9V45 runs ([first][a], [second][b]) with the revised driver. Lite
at `4837753` measured 0.965 and 0.966. Using one offset per tap and
pairing 9 to 15 frames measured 1.002 and 1.007 at 32 frames. The small differences around 1 at
32 frames are best read as near parity.

On the final build, Lite at 32 frames was close to even on the Xeon
(1.014, p20 to p80 of 0.983 to 1.032). It still lost about 1% on the
7763 with 19.44 (0.989, 0.986 to 0.993). At 9 to 15 frames it measured
1.245 to 1.274 on the Xeon and 1.436 to 1.456 on the 7763. The 19.52
build keeps the flattened address table and uses two single vectors
for 9 to 15 frames.

I also [compared two ways to cover 32 frames][split] on a second EPYC
7763 with 19.44. The two-pair layout measured 0.998 versus 0.962 for
three vectors followed by one. Both ratios use the original engine as
the baseline. This is why the kernel keeps the two pairs.

The final revision still needs a Coffee Lake retest. Full's compiled
code matches `4837753` in all five Windows builds. The [earlier Xeon
8370C slowdown][ice] remains a caveat even though the 8573C was faster.
These numbers measure the kernels only. They do not measure host callback
latency or switching time on a pedal.

## Audio checks

Each Windows build matched the baseline bit for bit across 16 files at
block sizes 1 through 64 and with varying in-place blocks. The two
deluxe captures also matched locally at block limits 9, 15 and 16 and
with AVX, SSE2 and scalar builds at 64. On [MSVC 19.44][split] all
eight Lite files matched at build limits 9, 15, 16, 31, 32 and 64.

[intel]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50867687009/job/157005992931
[old]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50867687009/job/157005992971
[zen]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50867687009/job/157005993241
[new]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50867687009/job/157005993214
[split]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50868415335/job/157008573435
[before]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50866058142/job/157000304157
[a]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50866702003/job/157002576980
[b]: https://github.com/Majkey25/nam-a2-engine/actions/runs/50866702003/job/157002576029
[coffee]: https://github.com/tone-3000/nam-a2-engine/pull/10#issuecomment-7921362734
[ice]: https://github.com/tone-3000/nam-a2-engine/pull/10#issuecomment-7920782131
