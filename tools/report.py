"""Write an objdiff progress report (build/report.json) for https://bytematch.dev.

Run it after `python dds.py verify` passed: every file in src/game then matches, so nothing is compiled here.
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import dds  # noqa: E402


def measures(items):
    """items: (size, matched, percent) per function."""
    total = sum(s for s, _, _ in items)
    code = sum(s for s, m, _ in items if m)
    count = sum(m for _, m, _ in items)
    return {
        "fuzzy_match_percent": sum(s * p for s, _, p in items) / total,
        "total_code": str(total),
        "matched_code": str(code),
        "matched_code_percent": 100 * code / total,
        "total_functions": len(items),
        "matched_functions": count,
        "matched_functions_percent": 100 * count / len(items),
        "total_units": len(items),
    }


def report():
    solved = {int(p.stem, 16): p for p in dds.solved_files()}
    attempts = {int(p.stem, 16): p for p in dds.attempt_files()}
    units, items = [], []
    for va, row in sorted(dds.functions().items()):
        if row["kind"] != "game":
            continue
        size = int(row["size"])
        source = solved.get(va) or attempts.get(va)
        text = source.read_text("utf-8-sig") if source else ""
        found = re.search(r"^// name: (.+?)\s*$", text, re.M)
        name = found[1] if found else row["name"] or f"Unknown_{va:x}"
        score = re.search(r"^// attempt: .*?(\d+) of (\d+) instructions", text, re.M)
        percent = 100.0 if va in solved else 100 * int(score[1]) / int(score[2]) if score else 0.0
        item = (size, va in solved, percent)
        items.append(item)
        owner = name.split("::")[0] if "::" in name else "other"
        unit = {
            "name": f"{owner}/{va:x}",
            "measures": measures([item]),
            "functions": [{"name": name, "size": str(size), "fuzzy_match_percent": percent,
                           "metadata": {"virtual_address": str(va)}}],
        }
        if source:
            unit["metadata"] = {"source_path": source.relative_to(dds.ROOT).as_posix()}
        units.append(unit)
    return {"version": 2, "measures": measures(items), "units": units}


if __name__ == "__main__":
    out = dds.ROOT / "build" / "report.json"
    out.parent.mkdir(exist_ok=True)
    data = report()
    out.write_text(json.dumps(data), "utf-8")
    print("{matched_functions} of {total_functions} functions, {matched_code_percent:.2f}% of code".format(**data["measures"]))
