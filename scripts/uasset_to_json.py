#!/usr/bin/env python3
"""
UAsset to JSON converter for reflection extraction.
Extracts properties, functions, and super class from cooked UE4.21 uasset files.
Outputs JSON format compatible with 17-extract-reflection.py
"""
import json
import struct
import sys
import re
from pathlib import Path
from typing import Dict, List, Any, Optional, BinaryIO

class UAssetParser:
    def __init__(self, data: bytes):
        self.data = data
        self.pos = 0
        self.string_table: List[str] = []
        self.name_table: List[Dict] = []
        self.import_table: List[Dict] = []
        self.export_table: List[Dict] = []
        self.export_data_offset = 0
        
    def read_u32(self) -> int:
        val = struct.unpack_from("<I", self.data, self.pos)[0]
        self.pos += 4
        return val
    
    def read_i32(self) -> int:
        val = struct.unpack_from("<i", self.data, self.pos)[0]
        self.pos += 4
        return val
    
    def read_u64(self) -> int:
        val = struct.unpack_from("<Q", self.data, self.pos)[0]
        self.pos += 8
        return val
    
    def read_fstring(self) -> str:
        length = self.read_i32()
        if length == 0:
            return ""
        if length < 0:
            # Unicode string
            length = -length
            raw = self.data[self.pos:self.pos + length * 2]
            self.pos += length * 2
            return raw.decode("utf-16-le", errors="replace").rstrip("\x00")
        else:
            # ANSI string
            raw = self.data[self.pos:self.pos + length - 1]
            self.pos += length
            return raw.decode("utf-8", errors="replace")
    
    def read_name(self) -> str:
        idx = self.read_i32()
        instance = self.read_i32()
        if idx < 0 or idx >= len(self.name_table):
            return f"InvalidName({idx})"
        entry = self.name_table[idx]
        name = entry.get("name", f"Name{idx}")
        if instance > 0:
            return f"{name}_{instance}"
        return name
    
    def parse(self) -> Dict[str, Any]:
        # Read header
        magic = self.read_u32()
        if magic != 0x9E2A83C1:
            raise ValueError(f"Invalid magic: {magic:08x}")
        
        # Skip header fields we don't need
        self.pos += 4  # legacy_file_version
        self.pos += 4  # legacy_ue3_version
        file_version = self.read_i32()
        self.pos += 4  # file_version_ue4
        
        # Read various offsets
        self.pos += 8  # folder_name (FName)
        self.pos += 4  # package_flags
        self.pos += 4  # name_count
        self.pos += 8  # name_offset
        self.pos += 4  # gatherable_text_data_count
        self.pos += 8  # gatherable_text_data_offset
        self.pos += 4  # export_count
        export_offset = self.read_u64()
        self.pos += 4  # import_count
        import_offset = self.read_u64()
        self.pos += 4  # depends_offset
        self.pos += 8  # soft_package_references_count
        self.pos += 8  # soft_package_references_offset
        self.pos += 8  # searchable_names_offset
        self.pos += 8  # thumbnail_table_offset
        self.pos += 8  # guid
        self.pos += 4  # generations_count
        self.pos += 8  # generations_offset
        self.pos += 4  # engine_version
        self.pos += 4  # compatible_engine_version
        self.pos += 32  # compression_flags (4 u32)
        self.pos += 4  # package_source
        self.pos += 8  # additional_packages_to_cook_offset
        
        # Skip to name table
        # We need to find name table offset - it's in the header at offset 24 (name_offset)
        # Let's just read from the beginning of name table
        # Actually, let's seek to name_offset
        name_count = struct.unpack_from("<i", self.data, 24)[0]
        name_offset = struct.unpack_from("<Q", self.data, 28)[0]
        
        self.pos = name_offset
        for _ in range(name_count):
            name_str = self.read_fstring()
            self.pos += 4  # hash
            self.name_table.append({"name": name_str})
        
        # Parse import table
        import_count = struct.unpack_from("<i", self.data, 36)[0]
        import_offset = struct.unpack_from("<Q", self.data, 40)[0]
        
        if import_count > 0:
            self.pos = import_offset
            for _ in range(import_count):
                class_package = self.read_name()
                class_name = self.read_name()
                outer_index = self.read_i32()
                object_name = self.read_name()
                self.import_table.append({
                    "class_package": class_package,
                    "class_name": class_name,
                    "outer_index": outer_index,
                    "object_name": object_name
                })
        
        # Parse export table
        export_count = struct.unpack_from("<i", self.data, 48)[0]
        export_offset = struct.unpack_from("<Q", self.data, 52)[0]
        
        if export_count > 0:
            self.pos = export_offset
            for _ in range(export_count):
                class_index = self.read_i32()
                super_index = self.read_i32()
                outer_index = self.read_i32()
                object_name = self.read_name()
                object_flags = self.read_u32()
                serial_size = self.read_i32()
                serial_offset = self.read_u64() if file_version >= 450 else 0
                
                # Skip additional fields for UE4.21
                if file_version >= 526:  # VER_UE4_64BIT_EXPORTMAP_SERIALSIZES
                    self.pos += 8  # serial_size64
                else:
                    pass
                
                self.pos += 4  # export_flags
                
                self.export_table.append({
                    "class_index": class_index,
                    "super_index": super_index,
                    "outer_index": outer_index,
                    "object_name": object_name,
                    "object_flags": object_flags,
                    "serial_size": serial_size,
                    "serial_offset": serial_offset
                })
        
        # Find the export data offset (first export's serial_offset or after export table)
        if self.export_table:
            self.export_data_offset = min(e["serial_offset"] for e in self.export_table if e["serial_offset"] > 0)
        
        return {
            "name_table": self.name_table,
            "import_table": self.import_table,
            "export_table": self.export_table
        }
    
    def parse_export_data(self) -> List[Dict]:
        """Parse the export data section to extract properties and functions."""
        results = []
        
        for exp in self.export_table:
            if exp["serial_size"] <= 0 or exp["serial_offset"] == 0:
                continue
            
            self.pos = exp["serial_offset"]
            export_data = self._parse_export_object(exp)
            if export_data:
                results.append(export_data)
        
        return results
    
    def _parse_export_object(self, exp: Dict) -> Optional[Dict]:
        """Parse a single export object's data."""
        # Get class name
        class_name = ""
        if exp["class_index"] > 0 and exp["class_index"] <= len(self.import_table):
            imp = self.import_table[exp["class_index"] - 1]
            class_name = imp["object_name"]
        elif exp["class_index"] < 0:
            idx = -exp["class_index"] - 1
            if idx < len(self.export_table):
                class_name = self.export_table[idx]["object_name"]
        
        # Get super class name
        super_name = ""
        if exp["super_index"] > 0 and exp["super_index"] <= len(self.import_table):
            imp = self.import_table[exp["super_index"] - 1]
            super_name = imp["object_name"]
        elif exp["super_index"] < 0:
            idx = -exp["super_index"] - 1
            if idx < len(self.export_table):
                super_name = self.export_table[idx]["object_name"]
        
        # Try to parse properties from the object data
        # This is a simplified parser - real UE4 property parsing is complex
        properties = []
        functions = []
        
        # Read the object data
        end_pos = self.pos + exp["serial_size"]
        saved_pos = self.pos
        
        # Look for property data patterns in the export
        # We'll do a simpler approach: scan for known property names
        data_slice = self.data[self.pos:end_pos]
        
        # Try to find property names in the string data
        prop_names = self._find_property_names(data_slice)
        
        # Create property records
        for name in prop_names:
            properties.append({
                "name": name,
                "type": "Object",  # default, would need full parsing
                "inner": None,
                "array_dim": "TArray",
                "element_size": 0,
                "flags": "CPF_Edit, CPF_BlueprintVisible"
            })
        
        # Find function names
        func_names = self._find_function_names(data_slice)
        functions = func_names
        
        return {
            "object_name": exp["object_name"],
            "class_name": class_name,
            "super_name": super_name,
            "properties": properties,
            "functions": functions
        }
    
    def _find_property_names(self, data: bytes) -> List[str]:
        """Find property names in export data by scanning for known patterns."""
        names = []
        # Look for strings that look like property names
        strings = re.findall(rb"[A-Za-z_][A-Za-z0-9_]{2,}", data)
        seen = set()
        for s in strings:
            try:
                name = s.decode("utf-8")
                # Filter for likely property names (not too long, not code)
                if 2 < len(name) < 50 and name not in seen:
                    # Skip common false positives
                    if not any(skip in name for skip in ["CallFunc", "Temp_", "K2Node", "ReturnValue", "Return"]):
                        seen.add(name)
                        names.append(name)
            except:
                pass
        return names[:50]  # Limit
    
    def _find_function_names(self, data: bytes) -> List[str]:
        """Find function names in export data."""
        names = []
        strings = re.findall(rb"[A-Za-z_][A-Za-z0-9_]{2,}", data)
        seen = set()
        for s in strings:
            try:
                name = s.decode("utf-8")
                if 2 < len(name) < 80 and name not in seen:
                    if name.startswith("ExecuteUbergraph") or name.startswith("UserConstructionScript") or "Function" in name:
                        seen.add(name)
                        names.append(name)
            except:
                pass
        return names


def uasset_to_reflection_json(uasset_path: Path, uexp_path: Optional[Path] = None) -> List[Dict]:
    """Convert a uasset/uexp pair to reflection JSON records."""
    # Read uasset
    with open(uasset_path, "rb") as f:
        uasset_data = f.read()
    
    parser = UAssetParser(uasset_data)
    parser.parse()
    exports = parser.parse_export_data()
    
    records = []
    for exp in exports:
        # Only process Blueprint classes (end with _C)
        if not exp["object_name"].endswith("_C"):
            continue
        
        props = []
        for p in exp["properties"]:
            props.append({
                "name": p["name"],
                "type": p["type"],
                "inner": p["inner"],
                "array_dim": p["array_dim"],
                "element_size": p["element_size"],
                "flags": p["flags"]
            })
        
        records.append({
            "source": uasset_path.name,
            "class": exp["object_name"],
            "super": exp["super_name"] if exp["super_name"] else None,
            "functions": exp["functions"],
            "property_count": len(props),
            "properties": props[:400]
        })
    
    return records


def main():
    if len(sys.argv) < 2:
        print("Usage: uasset_to_json.py <uasset_file_or_dir> [output.jsonl]")
        return 1
    
    src = Path(sys.argv[1])
    out = Path(sys.argv[2]) if len(sys.argv) > 2 else Path(r"C:\dds-root\dds-decomp\inventory\reflection.jsonl")
    
    files = []
    if src.is_dir():
        files = list(src.rglob("*.uasset"))
    else:
        files = [src]
    
    all_records = []
    for f in files:
        try:
            print(f"Processing {f}...")
            records = uasset_to_reflection_json(f)
            all_records.extend(records)
        except Exception as e:
            print(f"Error processing {f}: {e}")
            continue
    
    with open(out, "a", encoding="utf-8") as fh:
        for rec in all_records:
            fh.write(json.dumps(rec) + "\n")
    
    print(f"Wrote {len(all_records)} class records from {len(files)} file(s) -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())