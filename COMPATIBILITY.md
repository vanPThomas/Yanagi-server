# Yanagi — Hardware Compatibility Test Log

This document records functional tests of Yanagi on real hardware across different generations, architectures and Linux environments. The goal is to verify that the same C++ source can retrieve the information exposed by each system and gracefully handle unavailable measurements.

These are **compatibility and functionality tests, not performance benchmarks**. CPU utilisation and RAM values are system-wide snapshots, not measurements of Yanagi's own resource consumption. Network communication, long-term stability and polling overhead are outside the scope of these initial tests.

## Tested systems

| System | Hardware year | CPU | Target architecture | OS | Result | Test date |
| --- | --- | --- | --- | --- | --- | --- |
| Sekhmet | 2020 | Intel Core i5-10210U | x86-64 | Arch Linux | PASS (core retrieval) | 2026-12-24 |
| Milady Olivetti | 1994 | Intel 486 DX/2 | i486 | SHORK 486 Linux | PASS (core retrieval) | 2026-12-24 |
| Nadja | Core 2 era (exact year not recorded) | Intel Core 2 Duo T5450 | x86-64 | Ubuntu Server (headless) | PASS (core retrieval) | 2026-12-28 |
| THE Pentium 75 | Mid-1990s (family PC acquired in 1998) | Intel Pentium-S 75 MHz | i586 hardware / i486 compiler target | SHORK 486 Linux | PASS (core retrieval) | 2026-12-29 |
| Celeron-chan | 2000 (purchased new) | Intel Pentium III (Coppermine), 650 MHz class | i686 hardware / native 32-bit build | Tiny Core Linux | PASS (core retrieval) | 2026-12-30 |
| Urumi | Haswell era (exact assembly year not recorded) | Intel Core i5-4440 | x86-64 | Manjaro Linux | PASS (core retrieval and GPU sensors) | 2026-12-31 |
| Yuriko | Core 2 Quad era (exact manufacture year not recorded) | Intel Core 2 Quad Q9400 | x86-64 hardware | Arch Linux (headless) | PASS (core retrieval) | 2027-01-01 |
| Hazuki | 2009 | Intel Celeron 900 | x86-64 hardware | Ubuntu Server 24.04 LTS | PASS (core retrieval) | 2027-01-02 |

Sekhmet and Milady ran the same C++20 retriever source and one-shot test harness. Milady required a separate cross-compiled executable, but no source-level compatibility modifications. Nadja successfully ran the existing x86-64 executable on a freshly installed Ubuntu Server system without any additional dependency installation reported.

THE Pentium 75 was tested with the i486 cross-compilation workflow on Sekhmet and the resulting executable was run locally on the physical Pentium via SSH. No retriever source modification was reported; the build procedure proposed a configurable CMake output directory to retain the native executable.

Celeron-chan compiled Yanagi natively on the physical machine and executed the resulting binary twice successfully. This is the first reported native build on an i686-era system in this log. Exact compiler version, build flags, executable format and build duration were not recorded.

Urumi compiled Yanagi natively and executed it on an active 24/7 server running other services. This was the first test in this log to return GPU temperature, fan speed and power readings. It also confirms successful RAM/swap retrieval on a system without configured swap.

Yuriko successfully executed the one-shot test on a headless Arch Linux Dell OptiPlex 780 with a Core 2 Quad Q9400. The retriever enumerated two PCI functions of her Intel integrated graphics, including one bound to `i915`. No detailed GPU telemetry was returned.

Hazuki successfully ran the test on a single-core x86-64 Celeron 900 after an Ubuntu Server update and reboot. Both Intel Mobile 4 Series graphics PCI functions were enumerated, with `i915` on the primary function. This is the first test to record both the running kernel and the installed compiler version alongside the repository HEAD.

Exact Git commits were not captured for Tests 001–007; Test 008 records repository HEAD `d7435637c933f0152f01dfa56ca7208a8d90f360`. No executable hashes have been recorded. The repository revision is not independently tied to a specific binary build; record build provenance and hashes for future tests where available.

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

For the standalone i486 build on Milady, substitute `./yanagi-486` for `./bin/yanagi-server`. On THE Pentium 75, the transferred executable is run as `~/yanagi-server`.

### Result definitions

- **PASS** — the tested retrieval functionality produced the expected data or an expected, graceful unavailable result.
- **N/A** — the field was unavailable or unimplemented in the tested version; this is not evidence that the measurement was verified.
- **NOT TESTED** — the functionality was outside the scope of the test.
- **FAIL** — an unexpected error, crash or incorrect result was observed.

## Retriever compatibility matrix

| Functionality | Sekhmet | Milady Olivetti | Nadja | THE Pentium 75 | Celeron-chan | Urumi | Yuriko | Hazuki |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| CPU identification | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| Logical CPU enumeration | PASS (8) | PASS (1) | PASS (2) | PASS (1) | PASS (1) | PASS (4) | PASS (4) | PASS (1) |
| CPU frequency | PASS | N/A (not reported) | PASS | PASS | PASS | PASS | PASS | PASS |
| CPU cache information | PASS | N/A (not reported) | PASS | N/A (not reported) | PASS | PASS | PASS | PASS |
| Overall CPU utilisation | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| Per-logical-CPU utilisation | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| RAM total and available | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| Swap total and free | PASS | PASS | PASS | PASS | PASS | PASS (no configured swap) | PASS | PASS |
| GPU retriever execution | PASS | PASS | PASS | PASS | PASS | PASS | PASS | PASS |
| PCI GPU identification | PASS (Intel) | N/A (no PCI display controller found) | PASS (NVIDIA, `10de:0426`) | PASS (Matrox PCI ID `102b:0519`; vendor name Unknown) | PASS (two controllers: NVIDIA `10de:0181`, Intel `8086:7121`) | PASS (NVIDIA, `10de:1187`) | PASS (Intel PCI functions `8086:2e12`, `8086:2e13`) | PASS (Intel PCI functions `8086:2a42`, `8086:2a43`) |
| GPU driver identification | PASS (`i915`) | N/A | N/A (not reported) | N/A (not reported) | N/A (not reported) | PASS (`nouveau`) | PASS (`i915` on `2e12`; N/A on `2e13`) | PASS (`i915` on `2a42`; N/A on `2a43`) |
| GPU model name | N/A (not implemented) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) |
| GPU clock frequency | N/A (not implemented) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) |
| GPU utilisation | N/A (not returned) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) |
| GPU VRAM total and used | N/A (not returned) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) | N/A (not returned) |
| GPU temperature | N/A (not returned) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | PASS (31.00 C) | N/A (not returned) | N/A (not returned) |
| GPU fan speed | N/A (not returned) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | PASS (1140 RPM) | N/A (not returned) | N/A (not returned) |
| GPU power | N/A (not returned) | N/A | N/A (not returned) | N/A (not returned) | N/A (not returned) | PASS (23.86 W) | N/A (not returned) | N/A (not returned) |
| Network/server operation | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED |
| Application resource overhead | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED | NOT TESTED (one-shot timing only) | NOT TESTED (one-shot timing only) | NOT TESTED (one-shot timing only) | NOT TESTED (one-shot timing only) |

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

## Test 003 — Nadja

**Date:** 2026-12-28  
**Machine:** Sony VAIO VGN-NR21S (exact production year not recorded)  
**CPU:** Intel Core 2 Duo T5450 (1.66 GHz nominal, 2 physical cores, 2 logical CPUs)  
**RAM:** Approximately 2 GB installed; 2,013,768 KiB OS-reported total  
**GPU:** NVIDIA GeForce 8400M GT (G86M; identified separately by PCI ID `10de:0426`, not by Yanagi's model-name field)  
**OS:** Fresh Ubuntu Server installation, headless (release and kernel version not recorded)  
**Architecture:** x86-64 (confirmed by `uname -m`)  
**Build / transfer:** Existing x86-64 `yanagi-server` executable run via SSH; no compiler, Git or extra dependency installation was reported. Exact build flags, Git revision and executable hash were not recorded.  
**Source changes required:** None reported.

The owner reports that Nadja's graphical output is degraded but readable, so she runs without a graphical desktop. The test deliberately used a freshly installed system without a dedicated development environment. The cause of the missing GPU driver and sensor readings was not independently established.

### Raw test output

```text
=== CPU INFORMATION ===

CPU 0
Model: Intel(R) Core(TM)2 Duo CPU     T5450  @ 1.66GHz
Frequency (MHz): 997.670
Cache: 2048 KB

CPU 1
Model: Intel(R) Core(TM)2 Duo CPU     T5450  @ 1.66GHz
Frequency (MHz): 997.653
Cache: 2048 KB

=== CPU UTILISATION ===
Total CPU: 1.01%
CPU 0: 2.00%
CPU 1: 0.00%

=== RAM INFORMATION ===
RAM total: 2013768 KiB
RAM available: 1679412 KiB
Swap total: 2097148 KiB
Swap free: 2097148 KiB

=== GPU INFORMATION ===

PCI address: 0000:01:00.0
Vendor ID: 0x10de
Device ID: 0x0426
Vendor: NVIDIA
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A
```

### Outcome

**PASS — all four retrievers executed and returned core information or graceful unavailable results.**

- Both logical CPUs were enumerated, with model, frequency, cache and utilisation information returned. The reported 2048 KB cache is shared and must not be added across the cores.
- RAM and swap retrieval worked; approximately 1.60 GiB was available and no swap was in use during the snapshot.
- The NVIDIA PCI display controller was identified by address, vendor and device ID. Model name, driver and all detailed GPU telemetry remained unavailable, without interrupting the remaining output.
- The PCI device identity was independently looked up as GeForce 8400M GT; see the [Debian PCI device database](https://wiki.debian.org/DeviceDatabase/PCI).
- The one-shot executable ran successfully on a different Linux distribution and an older dual-core x86-64 CPU. SSH was used to execute the local test, not to test Yanagi's own networking.
- The installed Ubuntu release, kernel, binary linkage, sustained workload behaviour and application overhead remain unverified.

Nadja adds a headless, discrete NVIDIA GPU and dual-core x86-64 compatibility reference to the existing modern Sekhmet and i486 Milady results.

## Test 004 — THE Pentium 75

**Date:** 2026-12-29  
**Machine:** Original family PC acquired in 1998; mid-1990s Socket 7 platform (exact assembly year not established)  
**CPU:** Intel Pentium-S 75 MHz (P54C, 1 physical core / 1 logical CPU; i586)  
**RAM:** 32 MiB installed; 27,780 KiB Linux-visible  
**GPU:** Matrox MGA 2064W Millennium (PCI ID `102b:0519`, independently identified in the fleet hardware baseline; Yanagi reports vendor Unknown)  
**OS:** SHORK 486 Linux, custom kernel 7.3.10-shork-p75 (documented fleet baseline)  
**Architecture / compiler target:** Physical i586 CPU, i486 cross-compilation target  
**Build / transfer:** Cross-compilation on Sekhmet using i486-linux-musl G++ 11.2.1 (20211120), then transfer and local execution over SSH; proposed CMake configuration uses C++20, MinSizeRel, `-march=i486 -mtune=i486` and static linking. The compiler version and successful execution were recorded, but the complete final build log, ELF inspection, executable size and hash were not supplied.  
**Source changes required:** No retriever source changes reported. A configurable CMake executable output directory was proposed to keep the native and cross-compiled builds separate.

### Raw test output

```text
=== CPU INFORMATION ===

CPU 0
Model: Pentium 75 - 200
Frequency (MHz): 74.539
Cache: N/A

=== CPU UTILISATION ===
Total CPU: 1.94%
CPU 0: 1.94%

=== RAM INFORMATION ===
RAM total: 27780 KiB
RAM available: 24352 KiB
Swap total: 32764 KiB
Swap free: 32764 KiB

=== GPU INFORMATION ===

PCI address: 0000:00:0f.0
Vendor ID: 0x102b
Device ID: 0x0519
Vendor: Unknown
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A
```

### Outcome

**PASS — all four retrievers executed successfully on a physical first-generation Pentium with 32 MiB RAM, returning core information or graceful unavailable results.**

- CPU identification, single-logical-CPU enumeration, measured frequency (74.539 MHz), and overall/per-CPU utilisation worked. The model string describes the processor family; cache information was unavailable.
- Approximately 27.13 MiB of RAM was visible to Linux, with 23.78 MiB available (87.66%) and no swap in use.
- The GPU retriever found the Matrox display controller at `0000:00:0f.0` and returned its correct PCI vendor/device IDs. The vendor name remained Unknown and the model, driver and detailed telemetry remained N/A. This is successful PCI enumeration, not a failure to detect the GPU.
- Unlike Milady Olivetti's ISA graphics, this PCI controller is visible to the retriever. Adding the Matrox vendor ID to the name lookup is a potential improvement; it would not establish support for telemetry.
- CPU utilisation was 1.94% during the system-wide snapshot. It is not a measurement of Yanagi's isolated overhead; no sustained polling or performance benchmark was run.
- SSH provided access to the actual machine, but Yanagi's networking/server functionality was not tested.

This establishes an intermediate i586 hardware reference between Milady's i486 and later i686 machines, including native execution on a pre-MMX Pentium and PCI GPU enumeration on a legacy system.

## Test 005 — Celeron-chan

**Date:** 2026-12-30  
**Machine:** Mini-tower family PC purchased new in 2000 (26 years old at the time of the test)  
**CPU:** Intel Pentium III (Coppermine), 650 MHz class, one logical CPU; reported at 651.481 MHz with 256 KB cache  
**RAM:** 375,796 KiB Linux-visible (approximately 367 MiB); installed physical capacity not independently verified in this run  
**Graphics:** NVIDIA GeForce4 MX 440 (NV18, PCI ID `10de:0181`) and Intel 82810 integrated chipset graphics (PCI ID `8086:7121`); model names independently identified from the PCI IDs, not returned by Yanagi  
**OS:** Tiny Core Linux (release and kernel not recorded in this run)  
**Architecture / compiler target:** Physical i686-class x86 CPU; native 32-bit compilation reported by the owner (exact compiler target and ELF format not inspected)  
**Build:** Native compilation on Celeron-chan herself, followed by two successful local executions of `./bin/yanagi-server`. The owner reported that compilation completed successfully but took some time. Exact CMake configuration, compiler version, compilation duration, executable size, linkage and hash were not captured.  
**Source changes required:** None reported.

Historically, the machine was referred to as "the Celeron", hence the fleet name Celeron-chan. The case bears an original-looking Intel Inside Celeron sticker, but the CPU model, frequency and 256 KB cache reported by Linux are consistent with a Pentium III Coppermine. The owner states that the PC was purchased new in 2000. It may have been assembled using a differently labelled case; the origin of the discrepancy is not verified. The historical fleet name is retained.

### Raw test output — first execution

```text
=== CPU INFORMATION ===

CPU 0
Model: Pentium III (Coppermine)
Frequency (MHz): 651.481
Cache: 256 KB

=== CPU UTILISATION ===
Total CPU: 1.01%
CPU 0: 1.01%

=== RAM INFORMATION ===
RAM total: 375796 KiB
RAM available: 282912 KiB
Swap total: 1130572 KiB
Swap free: 1130572 KiB

=== GPU INFORMATION ===

PCI address: 0000:01:04.0
Vendor ID: 0x10de
Device ID: 0x0181
Vendor: NVIDIA
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

PCI address: 0000:00:01.0
Vendor ID: 0x8086
Device ID: 0x7121
Vendor: Intel
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A
```

### Raw test output — second execution with timing

Command: `time ./bin/yanagi-server`

```text
=== CPU INFORMATION ===

CPU 0
Model: Pentium III (Coppermine)
Frequency (MHz): 651.481
Cache: 256 KB

=== CPU UTILISATION ===
Total CPU: 1.01%
CPU 0: 1.01%

=== RAM INFORMATION ===
RAM total: 375796 KiB
RAM available: 282860 KiB
Swap total: 1130572 KiB
Swap free: 1130572 KiB

=== GPU INFORMATION ===

PCI address: 0000:01:04.0
Vendor ID: 0x10de
Device ID: 0x0181
Vendor: NVIDIA
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

PCI address: 0000:00:01.0
Vendor ID: 0x8086
Device ID: 0x7121
Vendor: Intel
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A
real    0m 1.03s
user    0m 0.00s
sys     0m 0.01s
```

### PCI display controller identification

| PCI address | PCI vendor/device ID | Yanagi vendor | Independently identified device |
| --- | --- | --- | --- |
| `0000:01:04.0` | `10de:0181` | NVIDIA | GeForce4 MX 440 with AGP 8x support (NV18) |
| `0000:00:01.0` | `8086:7121` | Intel | Intel 82810 chipset graphics controller |

The NVIDIA device model is listed in the [NVIDIA GPU device ID reference](https://download.nvidia.com/developer/SDK/Individual_Samples/DEMOS/common/src/VenderDeviceIDsExample/docs/Device_IDs.pdf). The Intel device is identified in the [Intel 810 Chipset Family Programmer's Reference Manual](https://downloads.bl4ckb0x.de/download.intel.com/design/chipsets/manuals/29802601.pdf). These are external identifications; Yanagi itself reported both model names as N/A. Both device addresses, vendor IDs, device IDs and vendor names were returned on both executions. No conclusion about the actual bus interface or active display device is drawn from the model name alone.

### Outcome

**PASS — Yanagi compiled natively and all four retrievers executed successfully on a physical single-core Pentium III-era machine.**

- CPU identification, logical CPU enumeration, frequency, cache and overall/per-CPU utilisation were returned successfully. The system-wide CPU utilisation snapshot was 1.01% in both runs.
- RAM and swap retrieval succeeded. Linux reported approximately 367 MiB total RAM, with approximately 276 MiB available (75.27% in the timed run), and approximately 1,104 MiB of configured swap, none of which was in use during either snapshot.
- The GPU retriever successfully enumerated two PCI display controllers. Both vendor names were resolved. Model names, drivers and advanced telemetry were unavailable and correctly displayed as N/A, without causing a crash.
- The timed execution took 1.03 seconds wall-clock, with 0.00 seconds reported user CPU time and 0.01 seconds reported system CPU time. The deliberate one-second CPU sampling interval explains most of the elapsed time. The coarse one-shot timing supports low CPU cost for this particular run but is not a precise or sustained overhead benchmark. The reported system-wide CPU utilisation is not isolated process utilisation.
- The same core functionality succeeded in both invocations. No network/server operation, long-term polling, memory footprint or stress benchmark was performed.
- Unlike the i486 and i586 tests, the executable was built on the target machine itself, demonstrating native development-toolchain and runtime compatibility on legacy i686 hardware.

Celeron-chan adds Tiny Core Linux, native i686 compilation, and simultaneous integrated/discrete PCI GPU enumeration to the current compatibility coverage.

## Test 006 — Urumi

**Date:** 2026-12-31  
**Machine:** Active 24/7 fleet server (Haswell-era hardware; exact assembly year not recorded)  
**CPU:** Intel Core i5-4440 (3.10 GHz nominal, four physical cores and four logical CPUs)  
**RAM:** 8 GB installed; 8,060,180 KiB Linux-visible  
**Graphics:** NVIDIA GeForce GTX 760 (PCI ID `10de:1187`, identified independently); `nouveau` driver  
**OS:** Manjaro Linux (release and running kernel not recorded in this run)  
**Architecture / compiler target:** x86-64 hardware; native compilation  
**Build:** The initial CMake invocation returned `cmake: command not found`. Installation of the standard Manjaro development packages (`base-devel`, `cmake`) was suggested; the exact installation and compilation logs were not supplied. The owner subsequently executed the locally compiled Yanagi binary successfully. Exact compiler version, CMake flags, build duration, executable size, linkage and hash were not recorded.  
**Source changes required:** None reported.

Urumi is an active server hosting the fleet's Gitea repositories and other production services. Unlike a dedicated retro test machine, she provides a reference for running the retrievers alongside an existing server workload. This test did not exercise Yanagi's own network/server functionality or establish the impact of sustained polling.

### Raw test output

Command: `time ./bin/yanagi-server`

```text
=== CPU INFORMATION ===

CPU 0
Model: Intel(R) Core(TM) i5-4440 CPU @ 3.10GHz
Frequency (MHz): 800.119
Cache: 6144 KB

CPU 1
Model: Intel(R) Core(TM) i5-4440 CPU @ 3.10GHz
Frequency (MHz): 2200.000
Cache: 6144 KB

CPU 2
Model: Intel(R) Core(TM) i5-4440 CPU @ 3.10GHz
Frequency (MHz): 800.000
Cache: 6144 KB

CPU 3
Model: Intel(R) Core(TM) i5-4440 CPU @ 3.10GHz
Frequency (MHz): 800.000
Cache: 6144 KB

=== CPU UTILISATION ===
Total CPU: 2.27%
CPU 0: 1.01%
CPU 1: 3.06%
CPU 2: 2.02%
CPU 3: 2.02%

=== RAM INFORMATION ===
RAM total: 8060180 KiB
RAM available: 6666644 KiB
Swap total: 0 KiB
Swap free: 0 KiB

=== GPU INFORMATION ===

PCI address: 0000:01:00.0
Vendor ID: 0x10de
Device ID: 0x1187
Vendor: NVIDIA
Model: N/A
Driver: nouveau
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: 31.00 C
Fan speed: 1140 RPM
Power: 23.86 W

real    0m1.014s
user    0m0.000s
sys     0m0.011s
```

### GPU telemetry results

| Field | Reported value | Retrieval result |
| --- | --- | --- |
| PCI address | `0000:01:00.0` | PASS |
| Vendor/device ID | `10de:1187` | PASS |
| Vendor | NVIDIA | PASS |
| Model | N/A | N/A |
| Driver | `nouveau` | PASS |
| Temperature | 31.00 C | PASS |
| Fan speed | 1140 RPM | PASS |
| Power | 23.86 W | PASS |
| Utilisation | N/A | N/A |
| Clock | N/A | N/A |
| VRAM total | N/A | N/A |
| VRAM used | N/A | N/A |

The PCI ID `10de:1187` corresponds to a GeForce GTX 760 according to [NVIDIA's supported GPU device list](https://download.nvidia.com/XFree86/Linux-x86_64/319.32/README/supportedchips.html). This identifies the device independently; Yanagi's model field itself remains N/A. The sensor values demonstrate successful retrieval through the available driver interfaces, but their accuracy and exact power-measurement semantics have not been independently validated.

### Outcome

**PASS — all four retrievers executed successfully on Urumi, including the first recorded successful retrieval of detailed GPU sensor values.**

- All four logical CPUs were enumerated. CPU model, per-CPU frequency, shared 6144 KB cache and overall/per-CPU utilisation were returned. The shared cache field must not be added across CPUs.
- System-wide CPU utilisation was 2.27% in this snapshot. This is not a measurement of Yanagi's isolated resource use.
- RAM retrieval reported approximately 7.69 GiB total and 6.36 GiB available (82.71%). Swap total and free were both zero, which correctly represents a system with no configured swap.
- The NVIDIA PCI display controller was detected, and the `nouveau` driver was identified. Temperature (31.00 C), fan speed (1140 RPM) and power (23.86 W) were retrieved. Model, clock, utilisation and both VRAM fields remained unavailable and were correctly displayed as N/A.
- The timed execution took 1.014 seconds wall-clock, with 0.000 seconds reported user CPU time and 0.011 seconds reported system CPU time. Most elapsed time is accounted for by the deliberate one-second CPU sampling interval. This is one-shot timing, not a statistically meaningful performance benchmark or measurement of long-term polling overhead.
- The application completed its local snapshot while the normal server services were running. No Yanagi network/server test, sustained polling, memory-footprint measurement or stress test was performed.

Urumi adds Manjaro Linux, an active server workload, a zero-swap configuration and verified availability of GPU temperature, fan-speed and power fields through `nouveau` to the compatibility coverage.

## Test 007 — Yuriko

**Date:** 2027-01-01  
**Machine:** Dell OptiPlex 780 (Core 2 Quad era; exact manufacture year not recorded)  
**CPU:** Intel Core 2 Quad Q9400 (2.66 GHz nominal, four physical cores and four logical CPUs)  
**RAM:** 4 GB DDR2 installed according to the fleet baseline; 3,833,724 KiB Linux-visible  
**Graphics:** Intel 4 Series integrated graphics (GMA 4500 family, recorded in the fleet hardware baseline), PCI IDs `8086:2e12` and `8086:2e13`; `i915` bound to `2e12`  
**OS:** Arch Linux (headless via SSH; exact release and running kernel not recorded in this run)  
**Architecture / compiler target:** x86-64 hardware; exact executable architecture and compiler flags not inspected in this test  
**Build:** Native compilation was proposed. The supplied terminal transcript confirms successful local execution of `./bin/yanagi-server` on Yuriko, but does not include the build log, compiler version, compilation duration, executable linkage, size, Git commit or hash.  
**Source changes required:** None reported.

Yuriko is the fleet's headless experimental and saturation-test workstation. Her hardware and operating system context are taken from the fleet overview; the following data are from the actual Yanagi run. This is the first recorded Core 2 Quad and headless Arch Linux test in the Yanagi compatibility log.

### Raw test output

Command: `time ./bin/yanagi-server`

```text
=== CPU INFORMATION ===

CPU 0
Model: Intel(R) Core(TM)2 Quad CPU    Q9400  @ 2.66GHz
Frequency (MHz): 2660.114
Cache: 3072 KB

CPU 1
Model: Intel(R) Core(TM)2 Quad CPU    Q9400  @ 2.66GHz
Frequency (MHz): 2660.114
Cache: 3072 KB

CPU 2
Model: Intel(R) Core(TM)2 Quad CPU    Q9400  @ 2.66GHz
Frequency (MHz): 2660.114
Cache: 3072 KB

CPU 3
Model: Intel(R) Core(TM)2 Quad CPU    Q9400  @ 2.66GHz
Frequency (MHz): 2660.114
Cache: 3072 KB

=== CPU UTILISATION ===
Total CPU: 6.30%
CPU 0: 5.05%
CPU 1: 4.08%
CPU 2: 7.07%
CPU 3: 9.80%

=== RAM INFORMATION ===
RAM total: 3833724 KiB
RAM available: 3181572 KiB
Swap total: 1916412 KiB
Swap free: 1916412 KiB

=== GPU INFORMATION ===

PCI address: 0000:00:02.1
Vendor ID: 0x8086
Device ID: 0x2e13
Vendor: Intel
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

PCI address: 0000:00:02.0
Vendor ID: 0x8086
Device ID: 0x2e12
Vendor: Intel
Model: N/A
Driver: i915
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

real	0m1.004s
user	0m0.001s
sys	0m0.003s
```

### PCI display controller identification

| PCI address | PCI vendor/device ID | Yanagi vendor | Yanagi driver | Independent identification |
| --- | --- | --- | --- | --- |
| `0000:00:02.1` | `8086:2e13` | Intel | N/A | Intel 4 Series integrated graphics controller, secondary PCI function |
| `0000:00:02.0` | `8086:2e12` | Intel | `i915` | Intel 4 Series integrated graphics controller, primary PCI function |

Both device IDs are listed as Intel 4 Series integrated graphics controllers in the [PCI Utilities device database](https://kernel.googlesource.com/pub/scm/utils/pciutils/pciutils/%2B/v3.1.0/pci.ids). The addresses identify two functions of the same PCI device, not evidence of two separate physical GPUs. Yanagi itself returned N/A for both model names. The absence of a reported driver on the secondary function is not evidence that the primary graphics driver is nonfunctional.

### Outcome

**PASS — all four retrievers executed successfully on a physical Core 2 Quad system and returned core information or graceful unavailable results.**

- All four logical CPUs were enumerated correctly. CPU model, frequency (2660.114 MHz on each logical CPU), cache and overall/per-CPU utilisation were returned.
- The Q9400 has 6 MB of L2 cache arranged as two shared 3 MB caches, as documented in [Intel's processor specification update](https://www.intel.la/content/dam/www/public/us/en/documents/specification-updates/core-2-extreme-quad-45nm-process-spec-update.pdf#page=16). The 3072 KB field repeated for each logical CPU must not be added across all four CPUs; cache topology is not independently retrieved by this Yanagi version.
- System-wide CPU utilisation was 6.30% during the snapshot, not an isolated measurement of Yanagi's CPU usage.
- RAM retrieval reported approximately 3.66 GiB total and 3.03 GiB available (83.0%). Approximately 1.83 GiB of swap was configured and none was in use during the snapshot.
- Both Intel PCI graphics functions were detected, with vendor names and IDs returned. The primary function reported `i915`; the secondary function reported no driver. All detailed GPU telemetry fields were unavailable and correctly displayed as N/A.
- The run took 1.004 seconds wall-clock, with 0.001 seconds reported user CPU time and 0.003 seconds reported system CPU time (0.004 seconds combined). The deliberate one-second sampling interval accounts for most elapsed time. This is a one-shot timing, not a sustained polling or resource-overhead benchmark.
- Network/server operation, sustained polling, application memory footprint and stress behaviour were not tested.

Yuriko adds an older quad-core x86-64 processor, a headless Arch Linux environment, and integrated graphics exposing multiple PCI functions to the compatibility coverage. This brings the recorded total to seven successful functional hardware compatibility tests, with no failed runs in the log to date.

## Test 008 — Hazuki

**Date:** 2027-01-02  
**Machine:** Dell Inspiron 1545 (2009, according to the fleet baseline)  
**CPU:** Intel Celeron 900 (2.20 GHz nominal, one physical core and one logical CPU)  
**RAM:** 4 GB DDR2-800 (2 × 2 GB, fleet baseline); 3,972,180 KiB Linux-visible  
**Graphics:** Intel Mobile 4 Series chipset integrated graphics; PCI IDs `8086:2a42` and `8086:2a43`; `i915` bound to `2a42`  
**OS / kernel:** Ubuntu Server 24.04 LTS; Linux `6.8.0-163-generic`  
**Architecture / compiler target:** x86-64, confirmed by `uname -a`; precise compiler target and executable ELF format not inspected  
**Installed compiler:** G++ 13.3.0 (`Ubuntu 13.3.0-6ubuntu2~24.04.2`)  
**Repository HEAD:** `d7435637c933f0152f01dfa56ca7208a8d90f360`  
**Build:** Native compilation was proposed; successful local execution is confirmed. The supplied transcript records the installed compiler and repository HEAD, but not the build command, compiler flags, compilation duration, working-tree status, executable linkage, size or hash. The exact source revision used to build the binary is therefore not independently confirmed.  
**Source changes required:** None reported.

Hazuki is the fleet's single-core C++ test laptop and an established Freia Thiwi reference machine. She was updated and rebooted before this Yanagi run and was accessed over Wi-Fi via SSH. This is the first recorded single-core x86-64 machine in the Yanagi compatibility log. SSH access is not a test of Yanagi's own network/server implementation.

### Raw test output

Command: `time ./bin/yanagi-server`

```text
=== CPU INFORMATION ===

CPU 0
Model: Intel(R) Celeron(R) CPU          900  @ 2.20GHz
Frequency (MHz): 2194.541
Cache: 1024 KB

=== CPU UTILISATION ===
Total CPU: 1.02%
CPU 0: 1.02%

=== RAM INFORMATION ===
RAM total: 3972180 KiB
RAM available: 3522656 KiB
Swap total: 2097148 KiB
Swap free: 2097148 KiB

=== GPU INFORMATION ===

PCI address: 0000:00:02.1
Vendor ID: 0x8086
Device ID: 0x2a43
Vendor: Intel
Model: N/A
Driver: N/A
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

PCI address: 0000:00:02.0
Vendor ID: 0x8086
Device ID: 0x2a42
Vendor: Intel
Model: N/A
Driver: i915
Utilisation: N/A
Clock: N/A
VRAM total: N/A
VRAM used: N/A
Temperature: N/A
Fan speed: N/A
Power: N/A

real	0m1.027s
user	0m0.001s
sys	0m0.005s
```

### Development environment and repository revision

```text
$ uname -a
Linux hazuki 6.8.0-163-generic #163-Ubuntu SMP PREEMPT_DYNAMIC Mon Dec  7 15:11:42 UTC 2026 x86_64 x86_64 x86_64 GNU/Linux

$ g++ --version
g++ (Ubuntu 13.3.0-6ubuntu2~24.04.2) 13.3.0
Copyright (C) 2023 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

$ git rev-parse HEAD
d7435637c933f0152f01dfa56ca7208a8d90f360
```

### PCI display controller identification

| PCI address | PCI vendor/device ID | Yanagi vendor | Yanagi driver | Independent identification |
| --- | --- | --- | --- | --- |
| `0000:00:02.1` | `8086:2a43` | Intel | N/A | Intel Mobile 4 Series integrated graphics controller, secondary PCI function |
| `0000:00:02.0` | `8086:2a42` | Intel | `i915` | Intel Mobile 4 Series integrated graphics controller, primary PCI function |

Both IDs are listed as Mobile 4 Series chipset integrated graphics controllers in the [PCI Utilities device database](https://kernel.googlesource.com/pub/scm/utils/pciutils/pciutils/%2B/v3.1.0/pci.ids). As on Yuriko, the two addresses represent functions of a single PCI device, rather than two separate physical GPUs. The PCI names were identified independently; Yanagi returned N/A for both model-name fields. The exact graphics variant and acceleration behaviour were not tested.

### Outcome

**PASS — all four retrievers executed successfully on a physical single-core x86-64 Celeron 900 system, returning expected core information or graceful unavailable results.**

- The single logical CPU was identified correctly. The measured frequency was 2194.541 MHz and the reported cache was 1024 KB. Both total and per-CPU utilisation were 1.02%, consistent with the single-CPU configuration. This is a system-wide utilisation snapshot, not a measurement of isolated Yanagi resource use.
- RAM retrieval reported approximately 3.79 GiB total and 3.36 GiB available (88.68%). Approximately 2.00 GiB of swap was configured and none was in use at the time of the snapshot.
- Both Intel graphics PCI functions were detected with their addresses, vendor names and device IDs. The primary function reported `i915`; the secondary function reported N/A. All detailed GPU telemetry fields remained unavailable and were correctly displayed as N/A.
- The timed execution took 1.027 seconds wall-clock, with 0.001 seconds reported user CPU time and 0.005 seconds reported system CPU time (0.006 seconds combined). The deliberate one-second CPU sampling interval accounts for most elapsed time. This is a single execution, not a statistically meaningful comparison or a sustained overhead benchmark.
- The kernel, installed compiler version and repository HEAD are now explicitly recorded for reproducibility. The build provenance and executable hash remain unverified.
- No Yanagi network/server operation, sustained polling, memory-footprint measurement or stress test was performed.

Hazuki adds a single-core x86-64 reference, Ubuntu Server on Intel integrated graphics, and a recorded source checkout revision to compatibility coverage. This brings the cumulative total to eight successful physical-hardware functional tests, with no failed runs in the log to date.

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

Potential future test coverage: additional legacy i686 and single-core systems, AMD GPUs, additional NVIDIA driver configurations, independent sensor validation, and ARM hardware. Network operation and performance measurements should be documented separately once those tests are implemented.
