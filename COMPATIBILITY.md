# Yanagi — Hardware Compatibility Test Log

This document records functional tests of Yanagi on real hardware across different generations, architectures and Linux environments. The goal is to verify that the same C++ source can retrieve the information exposed by each system and gracefully handle unavailable measurements.

These are **compatibility and functionality tests, not performance benchmarks**. CPU utilisation and RAM values are system-wide snapshots, not measurements of Yanagi's own resource consumption. Network communication, long-term stability and polling overhead are outside the scope of these initial tests.

## Tested systems

| System | Hardware year | CPU | Target architecture | OS | Result | Test date |
| --- | --- | --- | --- | --- | --- | --- |
| Sekhmet | 2020 | Intel Core i5-10210U | x86-64 | Arch Linux | PASS (core retrieval) | 2026-12-24 |
| Milady Olivetti | 1994 | Intel 486 DX/2 | i486 | SHORK 486 Linux | PASS (core retrieval) | 2026-12-24 |

Both systems ran the same C++20 retriever source and one-shot test harness. Milady required a separate cross-compiled executable, but no source-level compatibility modifications.

The exact Git commit and executable hashes were not captured during these runs; record these for future tests where available.

## Test procedure

The temporary test harness calls:

- `retrieveCPUInfo()` — CPU identification, logical CPU enumeration, frequency and cache information from `/proc/cpuinfo`.
- `retrieveCPUUsage()` — overall and per-logical-CPU utilisation calculated from successive `/proc/stat` samples.
- `retrieveRAMInfo()` — RAM and swap information from `/proc/meminfo`.
- `retrieveGPUInfo()` — PCI display controller identification and available GPU telemetry through sysfs.

CPU utilisation requires two readings, taken with a deliberate one-second sleep between the initial reading and the subsequent retrieval sequence. The application prints a snapshot and exits.

Empty strings and unsupported GPU measurements are displayed as `N/A`. An empty GPU result is reported as `No PCI display controllers found.`

Run the harness and retain its output:

```bash
./bin/yanagi-server 2>&1 | tee yanagi-report.txt
```

For the standalone i486 build, substitute `./yanagi-486` for `./bin/yanagi-server`.

### Result definitions

- **PASS** — the tested retrieval functionality produced the expected data or an expected, graceful unavailable result.
- **N/A** — the field was unavailable or unimplemented in the tested version; this is not evidence that the measurement was verified.
- **NOT TESTED** — the functionality was outside the scope of the test.
- **FAIL** — an unexpected error, crash or incorrect result was observed.

## Retriever compatibility matrix

| Functionality | Sekhmet | Milady Olivetti |
| --- | --- | --- |
| CPU identification | PASS | PASS |
| Logical CPU enumeration | PASS (8) | PASS (1) |
| CPU frequency | PASS | N/A (not reported) |
| CPU cache information | PASS | N/A (not reported) |
| Overall CPU utilisation | PASS | PASS |
| Per-logical-CPU utilisation | PASS | PASS |
| RAM total and available | PASS | PASS |
| Swap total and free | PASS | PASS |
| GPU retriever execution | PASS | PASS |
| PCI GPU identification | PASS (Intel) | N/A (no PCI display controller found) |
| GPU driver identification | PASS (`i915`) | N/A |
| GPU model name | N/A (not implemented) | N/A |
| GPU clock frequency | N/A (not implemented) | N/A |
| GPU utilisation, VRAM, temperature, fan and power | N/A (not returned) | N/A |
| Network/server operation | NOT TESTED | NOT TESTED |
| Application resource overhead | NOT TESTED | NOT TESTED |

## Test 001 — Sekhmet

**Date:** 2026-12-24  
**Machine:** HP ProBook 450 G7 (2020-era)  
**CPU:** Intel Core i5-10210U (4 physical cores, 8 logical CPUs)  
**RAM:** 8 GB installed  
**GPU:** Intel integrated graphics  
**OS:** Arch Linux, Sway  
**Build:** Native x86-64 C++20 build using CMake

### CPU results

The CPU model was reported as `Intel(R) Core(TM) i5-10210U CPU @ 1.60GHz` for every logical CPU.

| Logical CPU | Reported frequency (MHz) | Reported cache (KB) | Utilisation (%) |
| ---: | ---: | ---: | ---: |
| 0 | 1468.433 | 6144 | 8.00 |
| 1 | 1720.457 | 6144 | 8.00 |
| 2 | 2501.698 | 6144 | 7.14 |
| 3 | 1736.493 | 6144 | 8.08 |
| 4 | 1813.765 | 6144 | 10.10 |
| 5 | 400.000 | 6144 | 8.91 |
| 6 | 928.967 | 6144 | 7.07 |
| 7 | 400.000 | 6144 | 6.12 |

**Total CPU utilisation:** 7.58%

The per-logical-CPU cache field is not additive; the reported 6144 KB refers to shared cache.

### RAM and swap

| Field | Raw value (KiB) |
| --- | ---: |
| RAM total | 7,965,984 |
| RAM available | 4,074,424 |
| Swap total | 3,982,844 |
| Swap free | 3,817,996 |

### GPU

| Field | Result |
| --- | --- |
| PCI address | `0000:00:02.0` |
| Vendor ID | `0x8086` |
| Device ID | `0x9b41` |
| Vendor | Intel |
| Driver | `i915` |
| Model | N/A |
| Utilisation | N/A |
| Clock | N/A |
| VRAM total | N/A |
| VRAM used | N/A |
| Temperature | N/A |
| Fan speed | N/A |
| Power | N/A |

### Outcome

**PASS — all four retrievers executed and returned the expected core information.**

CPU and RAM retrieval were successful. PCI GPU identification and driver detection succeeded; detailed GPU telemetry was unavailable in the current implementation. The test establishes a modern x86-64 reference.

## Test 002 — Milady Olivetti

**Date:** 2026-12-24  
**Machine:** Olivetti 486 (1994)  
**CPU:** Intel 486 DX/2, 66 MHz nominal, 1 logical CPU  
**RAM:** 32 MB installed  
**Graphics:** Motherboard EGA; ISA Trident VGA card  
**OS:** SHORK 486 Linux, kernel 7.3.10-shork  
**Build:** Cross-compiled on Sekhmet using i486-linux-musl G++ and C++20  
**Source changes required:** None

### Build and transfer

The test executable was built from the same source files using:

```bash
# Set CROSS to the full path prefix of an installed i486-linux-musl toolchain.
"${CROSS}g++" \
    -std=c++20 \
    -march=i486 \
    -mtune=i486 \
    -Os \
    -static \
    -s \
    -Iinclude \
    src/main.cpp \
    src/infoRetriever.cpp \
    src/helpers.cpp \
    -pthread \
    -o yanagi-486
```

Executable inspection on Sekhmet:

```text
yanagi-486: ELF 32-bit LSB pie executable, Intel i386, version 1 (SYSV), static-pie linked, stripped
```

The executable was approximately 1.3 MiB (as reported by `ls -lh`), compressed with gzip, and transferred to Milady using a 1.44 MB FAT12 diskette. It was extracted onto the HDD and executed on the physical 486. The report was returned to Sekhmet by diskette.

The generic ELF `Intel i386` identification describes the file architecture; the i486 instruction target is specified by the compiler flags and demonstrated here by successful operation on the actual machine.

### Raw test output

```text
=== CPU INFORMATION ===

CPU 0
Model: 486 DX/2
Frequency (MHz): N/A
Cache: N/A

=== CPU UTILISATION ===
Total CPU: 5.83%
CPU 0: 5.83%

=== RAM INFORMATION ===
RAM total: 28428 KiB
RAM available: 25956 KiB
Swap total: 32764 KiB
Swap free: 32764 KiB

=== GPU INFORMATION ===
No PCI display controllers found.
```

### Outcome

**PASS — all four retrievers executed on real i486 hardware without modification to the source.**

- CPU identification and both utilisation measurements worked.
- CPU frequency and cache were not reported by the retriever on this system.
- RAM and swap information were retrieved. Approximately 27.76 MiB of RAM was reported as usable by Linux, with 25.35 MiB available at the time of testing.
- No swap was in use during the snapshot.
- The GPU retriever returned an empty result without crashing. The current PCI-based detection does not identify Milady's ISA graphics hardware.
- Networking was not required for this local test and was not tested.

This establishes a functional reference on hardware from 1994, separated from the modern reference system by approximately 26 years of hardware development.

## Adding future tests

Append a numbered section for each additional machine or test run and update the summary table and compatibility matrix as appropriate. Retain historical results when the retriever implementation changes; record the version or commit so comparisons remain meaningful.

Suggested fields for each new entry:

```markdown
## Test NNN — Machine name

**Date:** YYYY-MM-DD
**Yanagi version / Git commit:**
**Hardware / CPU:**
**Architecture / compiler target:**
**RAM:**
**GPU / driver:**
**OS / kernel:**
**Compiler / build flags:**
**Executable size / hash (optional):**
**Source changes required:**

### Raw test output

[Paste report here.]

### Outcome

**PASS / FAIL**

Working fields:
Unavailable fields and known limitations:
Unexpected issues:
```

Potential future test coverage: legacy i686 systems, single-core systems, headless Linux installations, AMD and NVIDIA GPUs, and ARM hardware. Network operation and performance measurements should be documented separately once those tests are implemented.
