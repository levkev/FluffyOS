#!/usr/bin/env python3
import argparse
import collections
import json
import os
from pathlib import Path
import time


PROC = Path("/proc")


def active_cpu_ticks():
    with (PROC / "stat").open() as statistics:
        fields = statistics.readline().split()
    if fields[0] != "cpu" or len(fields) < 8:
        raise RuntimeError("Cannot read aggregate CPU counters")
    user, nice, system, _, _, irq, softirq = map(int, fields[1:8])
    return user + nice + system + irq + softirq


def proportional_memory():
    by_process = collections.Counter()
    for process in PROC.iterdir():
        if not process.name.isdecimal():
            continue
        try:
            name = (process / "comm").read_text(errors="replace").strip()
            with (process / "smaps_rollup").open() as memory:
                for line in memory:
                    if line.startswith("Pss:"):
                        by_process[name] += int(line.split()[1])
                        break
        except (FileNotFoundError, ProcessLookupError):
            continue
    return by_process


def main():
    parser = argparse.ArgumentParser(description="Measure aggregate CPU activity and process PSS")
    parser.add_argument("profile", choices=["stock", "neon", "reduced", "gaming"])
    parser.add_argument("--seconds", type=int, default=60)
    options = parser.parse_args()
    if not 1 <= options.seconds <= 3600:
        parser.error("--seconds must be between 1 and 3600")
    if os.geteuid() != 0:
        parser.error("Use sudo to read PSS for the full desktop and its services")

    start_ticks = active_cpu_ticks()
    start = time.monotonic()
    time.sleep(options.seconds)
    elapsed = time.monotonic() - start
    used_ticks = active_cpu_ticks() - start_ticks
    pss = proportional_memory()
    report = {
        "profile": options.profile,
        "kernel": os.uname().release,
        "logical_cpus": os.cpu_count(),
        "seconds": round(elapsed, 2),
        "cpu_percent_of_one_logical_cpu": round(used_ticks * 100 / (os.sysconf("SC_CLK_TCK") * elapsed), 2),
        "total_pss_mib": round(pss.total() / 1024, 2),
        "process_pss_mib": {name: round(kib / 1024, 2) for name, kib in pss.most_common()},
    }
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
