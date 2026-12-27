# Performance experiments, 27 December 2026

This branch preserves the harnesses and numerical results for review. The first parent is the upstream base and the other parents are test commits. The source under test is the parent of each test commit. Check out the test commit to inspect its fixtures and use the commands in the linked workflow. Run the tests on the listed source revision. The branch filters only applied to the original jobs.

These measurements cover `namb_verify_crc` at model load. They do not measure inference. The [numerical results](crc.txt) use ns per check on the Linux runners. P95 is the percentile of batch averages. The paired speedup is the median ratio across 81 alternating pairs, after four warm-ups. Each compiler ran the test in three processes. Compare the original with the candidate within each process.

The M7 job with 16 repository files checks the stored CRC against zlib and reports QEMU instruction estimates. The scale is about 40 instructions per tick. No hardware cycles or cold flash reads were measured. The first x64 run finished timing and four accuracy cases before the 18-minute timeout. The remaining cases ran separately on the same source revision. The second x64 timing used another CPU.

| Comparison | Source | Test commit | Commands | Job logs |
|---|---|---|---|---|
| crc-fixtures | [48d9edf9](https://github.com/Majkey25/nam-a2-engine/tree/48d9edf933378b563afab03e1e9dac843382b462) | [89f58c82](https://github.com/Majkey25/nam-a2-engine/tree/89f58c82ad50c324a421237a941770165b18bf9c) | [Workflow](https://github.com/Majkey25/nam-a2-engine/blob/89f58c82ad50c324a421237a941770165b18bf9c/.github/workflows/crc-fixtures-dec27.yml) | [Run](https://github.com/Majkey25/nam-a2-engine/actions/runs/52096453892) |
| crc-final | [48d9edf9](https://github.com/Majkey25/nam-a2-engine/tree/48d9edf933378b563afab03e1e9dac843382b462) | [59e19cd6](https://github.com/Majkey25/nam-a2-engine/tree/59e19cd67d014c0d398a78c765691fcc28a2750c) | [Workflow](https://github.com/Majkey25/nam-a2-engine/blob/59e19cd67d014c0d398a78c765691fcc28a2750c/.github/workflows/crc-final-dec27.yml) | [Run](https://github.com/Majkey25/nam-a2-engine/actions/runs/52095218960) |
| crc-remainder | [48d9edf9](https://github.com/Majkey25/nam-a2-engine/tree/48d9edf933378b563afab03e1e9dac843382b462) | [c1651f25](https://github.com/Majkey25/nam-a2-engine/tree/c1651f25421fd999b9efd2d40867d637eca08dc1) | [Workflow](https://github.com/Majkey25/nam-a2-engine/blob/c1651f25421fd999b9efd2d40867d637eca08dc1/.github/workflows/crc-remainder-dec27.yml) | [Run](https://github.com/Majkey25/nam-a2-engine/actions/runs/52097318294) |

## Reproduce the local Windows tests

In a disposable copy of the `crc-final` test commit, place [the timing script](windows-msvc.ps1) and [the zlib comparison](crc-msvc.py) at the repository root. Start a 64-bit Visual Studio developer shell with PowerShell 7.4 or newer and Python 3.9 or newer. Use the same non-debug compiler settings for both readers.

```powershell
git show '3f774b07bef20fdd96aa9b20f77849d231ce059b:namb/namb_reader.c' > base.c
./windows-msvc.ps1
cl /std:c11 /O2 /utf-8 /LD /Z7 /Y- /MP1 /Feverify.dll namb/namb_reader.c /link /EXPORT:namb_verify_crc /INCREMENTAL:NO
python crc-msvc.py
```

[Local timing data](windows-msvc.txt) include the noisy third process. The zlib test checked 998 lengths, 5,988 data changes and 32 short lengths. Use a fresh directory to keep the generated files separate from the project.
