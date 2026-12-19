#!/usr/bin/env python3
"""Build the canonical function list from the PE exception directory (.pdata).

Reads IMAGE_DIRECTORY_ENTRY_EXCEPTION (data directory 3) from a PE32/PE32+
image, decodes each 12-byte RUNTIME_FUNCTION entry
(BeginAddress, EndAddress, UnwindInfoAddress -- all RVAs), and writes:

  - pdata-functions.csv     index,begin_va,end_va,size,unwind_va
                            (index is 0-based, in .pdata directory order)
  - fragment-addresses.txt  Ghidra entries whose *address* lies strictly
                            inside a .pdata range (capped at 5000 lines)

It then compares the .pdata list with Ghidra's all-functions.csv
(address,size[,name] per line, header optional):
  - exact match  = same begin VA *and* same size
  - pdata-only   = .pdata (begin,size) with no exact Ghidra match
  - ghidra-only  = Ghidra (begin,size) with no exact .pdata match
and reports size distribution, total bytes covered, and fragment counts.

A "fragment" here is strictly: pdata_begin < ghidra_begin < pdata_end.
Entries that merely share a .pdata begin but have a smaller Ghidra size are
proper subranges starting at a real function start, NOT interior fragments,
so they are reported separately and are not written to the skip list.

Read-only on the exe and on the Ghidra CSV. Usage:
  23-pdata-functions.py [exe] [all-functions.csv] [pdata-functions.csv]
                        [fragment-addresses.txt]
All arguments default to the canonical DDS1 project paths.
"""
import argparse
import csv
import heapq
import struct
import sys
from collections import Counter
from pathlib import Path

DEFAULT_EXE = Path(r"C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe")
DEFAULT_GHIDRA = Path(r"C:\dds-root\dds-decomp\inventory\all-functions.csv")
DEFAULT_OUT = Path(r"C:\dds-root\dds-decomp\inventory\pdata-functions.csv")
DEFAULT_FRAGMENTS = Path(r"C:\dds-root\dds-decomp\inventory\fragment-addresses.txt")
FRAGMENT_CAP = 5000
ENTRY_SIZE = 12  # sizeof(RUNTIME_FUNCTION)


def parse_int(text):
    text = text.strip()
    try:
        return int(text, 0)
    except ValueError:
        return int(text, 10)


def fmt(va):
    return f"0x{va:x}"


def parse_pe(data):
    """Return (imagebase, exc_rva, exc_size, sections).

    sections: list of (name, virtual_address, virtual_size, raw_ptr, raw_size)
    """
    if len(data) < 64 or data[:2] != b"MZ":
        raise SystemExit("not a valid MZ/PE image (missing MZ header)")
    pe_off = struct.unpack_from("<I", data, 0x3C)[0]
    if data[pe_off:pe_off + 4] != b"PE\x00\x00":
        raise SystemExit(f"missing PE signature at file offset 0x{pe_off:x}")
    nsec = struct.unpack_from("<H", data, pe_off + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe_off + 20)[0]
    opt = pe_off + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic == 0x20B:  # PE32+
        imagebase = struct.unpack_from("<Q", data, opt + 24)[0]
        num_dirs = struct.unpack_from("<I", data, opt + 108)[0]
        dirs_off = opt + 112
    elif magic == 0x10B:  # PE32
        imagebase = struct.unpack_from("<I", data, opt + 28)[0]
        num_dirs = struct.unpack_from("<I", data, opt + 92)[0]
        dirs_off = opt + 96
    else:
        raise SystemExit(f"unknown optional-header magic 0x{magic:x}")
    if num_dirs <= 3:
        raise SystemExit(f"only {num_dirs} data directories; no exception directory")
    exc_rva, exc_size = struct.unpack_from("<II", data, dirs_off + 3 * 8)

    sections = []
    sec_off = opt + opt_size
    for i in range(nsec):
        o = sec_off + i * 40
        name = data[o:o + 8].rstrip(b"\x00").decode(errors="replace")
        vsize, vaddr, raw_size, raw_ptr = struct.unpack_from("<IIII", data, o + 8)
        sections.append((name, vaddr, vsize, raw_ptr, raw_size))
    return imagebase, exc_rva, exc_size, sections


def rva_to_file_offset(rva, sections):
    for name, vaddr, vsize, raw_ptr, raw_size in sections:
        span = max(vsize, raw_size)
        if vaddr <= rva < vaddr + span:
            delta = rva - vaddr
            if delta >= raw_size:
                raise SystemExit(
                    f"RVA 0x{rva:x} in section {name} is beyond its raw data")
            return raw_ptr + delta, name
    raise SystemExit(f"RVA 0x{rva:x} is not in any section")


def read_ghidra_csv(path):
    """Return list of (begin_va, size, name) from all-functions.csv."""
    entries = []
    with path.open(newline="", encoding="utf-8", errors="replace") as f:
        for row in csv.reader(f):
            if not row or all(not c.strip() for c in row):
                continue
            try:
                begin = parse_int(row[0])
                size = parse_int(row[1]) if len(row) > 1 else 0
            except (ValueError, IndexError):
                # Header row (e.g. "address,size,name") -- skip it.
                continue
            name = ",".join(row[2:]).strip() if len(row) > 2 else ""
            entries.append((begin, size, name))
    return entries


def percentile(sorted_vals, q):
    if not sorted_vals:
        return 0
    idx = min(len(sorted_vals) - 1, max(0, int(q * len(sorted_vals))))
    return sorted_vals[idx]


def find_fragments(pdata_sorted, ghidra):
    """Ghidra entries with pdata_begin < g_begin < pdata_end.

    Sweep-line stabbing query: handles overlapping .pdata ranges too.
    Returns a set of indices into `ghidra` (original order).
    """
    fragments = set()
    active = []  # heap of (pdata_end, pdata_begin)
    p_idx = 0
    order = sorted(range(len(ghidra)), key=lambda i: ghidra[i][0])
    for gi in order:
        g_begin = ghidra[gi][0]
        while p_idx < len(pdata_sorted) and pdata_sorted[p_idx][0] < g_begin:
            pb, pe = pdata_sorted[p_idx][0], pdata_sorted[p_idx][1]
            heapq.heappush(active, (pe, pb))
            p_idx += 1
        while active and active[0][0] <= g_begin:
            heapq.heappop(active)
        if active:
            fragments.add(gi)
    return fragments, order


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("exe", nargs="?", type=Path, default=DEFAULT_EXE)
    ap.add_argument("ghidra_csv", nargs="?", type=Path, default=DEFAULT_GHIDRA)
    ap.add_argument("out_csv", nargs="?", type=Path, default=DEFAULT_OUT)
    ap.add_argument("fragment_file", nargs="?", type=Path, default=DEFAULT_FRAGMENTS)
    args = ap.parse_args(argv)

    data = args.exe.read_bytes()
    imagebase, exc_rva, exc_size, sections = parse_pe(data)
    if exc_rva == 0 or exc_size == 0:
        raise SystemExit("exception directory (data dir 3) is empty")
    if exc_size % ENTRY_SIZE:
        raise SystemExit(
            f"exception directory size {exc_size} is not a multiple of {ENTRY_SIZE}")
    exc_off, exc_section = rva_to_file_offset(exc_rva, sections)
    if exc_off + exc_size > len(data):
        raise SystemExit("exception directory extends past end of file")

    def rva_to_va(rva):
        return imagebase + rva if rva else 0

    pdata = []  # (begin_va, end_va, unwind_va) in directory order
    for i in range(exc_size // ENTRY_SIZE):
        begin_rva, end_rva, unwind_rva = struct.unpack_from(
            "<III", data, exc_off + i * ENTRY_SIZE)
        pdata.append((rva_to_va(begin_rva), rva_to_va(end_rva), rva_to_va(unwind_rva)))
    invalid = sum(1 for b, e, _ in pdata if e <= b)

    # ---- emit pdata-functions.csv ----------------------------------------
    args.out_csv.parent.mkdir(parents=True, exist_ok=True)
    with args.out_csv.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["index", "begin_va", "end_va", "size", "unwind_va"])
        for idx, (begin, end, unwind) in enumerate(pdata):
            w.writerow([idx, fmt(begin), fmt(end), end - begin, fmt(unwind)])

    # ---- load Ghidra list and compare ------------------------------------
    ghidra = read_ghidra_csv(args.ghidra_csv)
    pdata_pairs = [(b, e - b) for b, e, _ in pdata]
    ghidra_pairs = [(a, s) for a, s, _ in ghidra]
    ghidra_pair_set = set(ghidra_pairs)
    pdata_pair_set = set(pdata_pairs)
    exact_count = len(pdata_pair_set & ghidra_pair_set)
    pdata_only = [(b, e, u) for (b, e, u), pair in zip(pdata, pdata_pairs)
                  if pair not in ghidra_pair_set]
    ghidra_only = [g for g, pair in zip(ghidra, ghidra_pairs)
                   if pair not in pdata_pair_set]

    # Supplementary begin-only breakdown (explains size-only differences).
    pdata_size_by_begin = {}
    for begin, size in pdata_pairs:
        pdata_size_by_begin.setdefault(begin, size)
    ghidra_begin_set = {a for a, _ in ghidra_pairs}
    same_begin_exact = same_begin_larger = same_begin_smaller = 0
    for begin, size in ghidra_pairs:
        if begin in pdata_size_by_begin:
            psize = pdata_size_by_begin[begin]
            if size == psize:
                same_begin_exact += 1
            elif size > psize:
                same_begin_larger += 1
            else:
                same_begin_smaller += 1
    pdata_begins_in_ghidra = sum(1 for b, _ in pdata_pairs if b in ghidra_begin_set)

    # ---- size distribution / coverage ------------------------------------
    sizes = sorted(e - b for b, e, _ in pdata)
    total_bytes = sum(sizes)
    union_bytes = 0
    cur_b = cur_e = None
    for b, e in sorted((b, e) for b, e, _ in pdata if e > b):
        if cur_b is None or b > cur_e:
            if cur_b is not None:
                union_bytes += cur_e - cur_b
            cur_b, cur_e = b, e
        else:
            cur_e = max(cur_e, e)
    if cur_b is not None:
        union_bytes += cur_e - cur_b
    buckets = [("<16", 0, 16), ("16..63", 16, 64), ("64..255", 64, 256),
               ("256..1023", 256, 1024), ("1024..4095", 1024, 4096),
               (">=4096", 4096, None)]
    bucket_counts = []
    for label, lo, hi in buckets:
        n = sum(1 for s in sizes if s >= lo and (hi is None or s < hi))
        bucket_counts.append((label, n))

    # ---- fragments ---------------------------------------------------------
    pdata_sorted = sorted(pdata, key=lambda t: t[0])
    frag_indices, _ = find_fragments(pdata_sorted, ghidra)
    fragments_in_file_order = [ghidra[i] for i in range(len(ghidra)) if i in frag_indices]

    args.fragment_file.parent.mkdir(parents=True, exist_ok=True)
    truncated = len(fragments_in_file_order) > FRAGMENT_CAP
    with args.fragment_file.open("w", encoding="utf-8", newline="\n") as f:
        for begin, _size, _name in fragments_in_file_order[:FRAGMENT_CAP]:
            f.write(fmt(begin) + "\n")

    # ---- report ------------------------------------------------------------
    print("=== .pdata (IMAGE_DIRECTORY_ENTRY_EXCEPTION, data dir 3) ===")
    print(f"exe:              {args.exe}")
    print(f"imagebase:        {fmt(imagebase)}")
    print(f"exception dir:    RVA {fmt(exc_rva)} size {exc_size} bytes "
          f"({exc_size // ENTRY_SIZE} entries) in section {exc_section} "
          f"at file offset {fmt(exc_off)}")
    print(f"pdata entries:    {len(pdata)}")
    if invalid:
        print(f"WARNING: {invalid} entries have end <= begin")
    print(f"wrote:            {args.out_csv}")

    print()
    print("=== comparison vs Ghidra all-functions.csv "
          "(exact = same begin AND same size) ===")
    print(f"ghidra csv:       {args.ghidra_csv}")
    print(f"ghidra entries:   {len(ghidra)}")
    print(f"exact matches:    {exact_count}")
    print(f"pdata-only:       {len(pdata_only)}")
    print(f"ghidra-only:      {len(ghidra_only)}")
    print()
    print("first 20 pdata-only (begin_va end_va size unwind_va):")
    for begin, end, unwind in pdata_only[:20]:
        print(f"  {fmt(begin)} {fmt(end)} {end - begin} {fmt(unwind)}")
    print("first 20 ghidra-only (begin_va size name):")
    for begin, size, name in ghidra_only[:20]:
        print(f"  {fmt(begin)} {size} {name}".rstrip())
    print()
    print("--- supplementary: begin-address-only breakdown ---")
    print(f"pdata begins also in ghidra:        {pdata_begins_in_ghidra}")
    print(f"  same begin, same size:            {same_begin_exact}")
    print(f"  same begin, ghidra size larger:   {same_begin_larger}")
    print(f"  same begin, ghidra size smaller:  {same_begin_smaller}")
    print(f"  (smaller = proper subrange sharing the .pdata begin; "
          f"not an interior fragment)")

    print()
    print("=== .pdata size distribution ===")
    print(f"entries:          {len(sizes)}")
    print(f"total bytes (sum of sizes): {total_bytes}")
    print(f"total bytes (union of ranges): {union_bytes}")
    if sizes:
        print(f"min / max:        {sizes[0]} / {sizes[-1]}")
        print(f"mean / median:    {total_bytes / len(sizes):.1f} / "
              f"{percentile(sizes, 0.5)}")
        for q, label in [(0.25, "p25"), (0.75, "p75"), (0.90, "p90"),
                         (0.95, "p95"), (0.99, "p99")]:
            print(f"{label}:             {percentile(sizes, q)}")
    for label, n in bucket_counts:
        print(f"bucket {label:<10} {n}")

    print()
    print("=== fragments (ghidra begin strictly inside a .pdata range) ===")
    print("definition:       pdata_begin < ghidra_begin < pdata_end")
    print(f"fragments found:  {len(fragments_in_file_order)}")
    for begin, size, name in fragments_in_file_order[:20]:
        print(f"  {fmt(begin)} {size} {name}".rstrip())
    print(f"wrote:            {args.fragment_file} "
          f"({min(len(fragments_in_file_order), FRAGMENT_CAP)} lines)")
    if truncated:
        print(f"WARNING: fragment file TRUNCATED at {FRAGMENT_CAP} lines; "
              f"{len(fragments_in_file_order) - FRAGMENT_CAP} fragments omitted")
    return 0


if __name__ == "__main__":
    sys.exit(main())
