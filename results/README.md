# Host accuracy check timings

[Raw measurement summary](accuracy.csv) · [Final Makefile](https://github.com/Majkey25/nam-a2-engine/tree/845ab812a03477a45c5c6b8387c246c47955576c/test/accuracy/Makefile) · [Linux ARM64 comparison](https://github.com/Majkey25/nam-a2-engine/actions/runs/52105494390/job/161116147465)

## Test sources

The table links to the source under test, the workflow that runs it and its logs. Each workflow commit is a child of the source commit. The first parent of the source is the control at `3f774b07bef20fdd96aa9b20f77849d231ce059b`. The benchmark files stay on the fork. The PR contains only the product or CI change and its own tests or documentation.

| Test | Source | Recipe | Logs |
|---|---|---|---|
| a2-report | [845ab81](https://github.com/Majkey25/nam-a2-engine/tree/845ab812a03477a45c5c6b8387c246c47955576c) | [21d0557](https://github.com/Majkey25/nam-a2-engine/blob/21d05571d7f87a565d349c034f25ab0b431d84c4/.github/workflows/a2-report-27b.yml) | [Run 52105494390](https://github.com/Majkey25/nam-a2-engine/actions/runs/52105494390) |
| a2-macos | [845ab81](https://github.com/Majkey25/nam-a2-engine/tree/845ab812a03477a45c5c6b8387c246c47955576c) | [4a52f64](https://github.com/Majkey25/nam-a2-engine/blob/4a52f64571943e1ea7bc0b1a604a85f00f93415c/.github/workflows/a2-macos-27b.yml) | [Run 52106135897](https://github.com/Majkey25/nam-a2-engine/actions/runs/52106135897) |
| a2-samehost | [33b7138](https://github.com/Majkey25/nam-a2-engine/tree/33b713878f56c885b5883f126378b22d5112e4e0) | [680098b](https://github.com/Majkey25/nam-a2-engine/blob/680098b5f7d909927f123b359ad25e417116ea30/.github/workflows/a2-samehost-27b.yml) | [Run 52104542818](https://github.com/Majkey25/nam-a2-engine/actions/runs/52104542818) |
| a2-parallel | [33b7138](https://github.com/Majkey25/nam-a2-engine/tree/33b713878f56c885b5883f126378b22d5112e4e0) | [b51090b](https://github.com/Majkey25/nam-a2-engine/blob/b51090bb39b0b35b4a7b5ece335d833a53336ef2/.github/workflows/a2-parallel-27b.yml) | [Run 52103795906](https://github.com/Majkey25/nam-a2-engine/actions/runs/52103795906) |

To repeat a test, fetch the fork branch `benchmarks/tuner-tools-27` with its history and check out the recipe commit by SHA. Follow its checkout and build steps on the indicated operating system. Some jobs check out the parent revision for the build. Only run the commands for the job of interest. The temporary trigger branches have been retired. Timing on shared machines varies.

## Scope

All durations are wall or CPU seconds for the Make command. The disk column is the size of the build directory in KiB from `du -sk`. Blank means unmeasured. These are individual runs. The tests use complete rebuilds and the accuracy program's original thresholds and inputs. These changes do not affect inference speed.

- **Final** uses revision `845ab81` and verbose output. The two Linux ARM64 rows belong to one job. Four workers run first and the original serial version follows after cleaning. The job compares all output bytes, without sorting. Linux x64 and macOS ARM64 each run the parallel version alone. Every host checks two references and 20 captures in each of eight configurations. It also checks the effect of a compile failure on the tuned small-block target and verifies cleanup.
- The [first macOS job](https://github.com/Majkey25/nam-a2-engine/actions/runs/52105494390/job/161116147867) passed the accuracy checks but failed a string comparison in the wrapper. BSD wc pads its count. The [replacement](https://github.com/Majkey25/nam-a2-engine/actions/runs/52106135897) uses a numeric comparison and checks the final report against the ordered per-configuration logs. The original matrix therefore has a red status. The replacement uses the same product code.
- **Subset** uses revision `33b7138` before the output changes. Each runner ran the original and the parallel version with six generated captures only, in that order. The sorted comparisons check the combined result set and cannot prove order or membership of individual configurations.
- **Initial** uses the earlier revision and separate parallel and serial jobs with default verbosity. The hosts can differ, especially on x64. These rows are context only. Avoid computing same-host speedups from these entries.
- A [discarded workflow](https://github.com/Majkey25/nam-a2-engine/actions/runs/52105245702) had invalid YAML. It ran no jobs and contributes no measurements.
