import json

d = json.load(open(r"C:\dds-root\dds-decomp\work\BP_Car.json", encoding="utf-8-sig"))
for e in d["Exports"]:
    p = e.get("Property")
    if p and e.get("ObjectName") in ("ActiveArray", "CarColorPalette"):
        rv = p.get("RawValue") or {}
        t = rv.get("$type") if isinstance(rv, dict) else type(rv).__name__
        print(e["ObjectName"], "| PropertyClass:", p.get("PropertyClass"),
              "| RawValue type:", t,
              "| raw keys:", list(rv.keys())[:8] if isinstance(rv, dict) else "")
ith = d.get("ImportTypeHierarchies") or []
print("ImportTypeHierarchies entries:", len(ith))
print(json.dumps(ith[:2], default=str)[:400])
