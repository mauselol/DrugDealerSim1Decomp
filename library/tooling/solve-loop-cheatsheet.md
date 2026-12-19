# Solve-loop cheatsheet (exact commands)

```powershell
# 1. Ghidra batch decompile (serialized lock)
powershell -NoProfile -ExecutionPolicy Bypass -File C:\drugdealersimdecomp\scripts\11b-ghidra-run-locked.ps1 DecompileBatch.java C:\dds-root\dds-decomp\subagents\<agent>\addrs.txt > C:\dds-root\dds-decomp\subagents\<agent>\decompile.log 2>&1

# 2. Lint
python C:\drugdealersimdecomp\checker\ddscheck.py lint <file.cpp>

# 3. Original bytes
python C:\drugdealersimdecomp\scripts\12-extract-func-bytes.py "C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe" <addr> <size> <orig.bin>

# 4. Compile with the ORIGINAL toolchain (v141)
cmd /c ""C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 && cl /nologo /O2 /GS- /c /Fo"<abs obj>" "<abs cpp>""

# 5. Extract .text$mn from the .obj then compare
python C:\drugdealersimdecomp\checker\ddscheck.py compare <orig.bin> <cand.bin>

# 6. Semantic oracle (relocation-only cases)
python C:\drugdealersimdecomp\scripts\13-emulate-func.py "C:\dds-root\dds-decomp\work\exe-copy\DrugDealerSimulator-Win64-Shipping.exe" <addr> 8 [--seed-args]
```
Record rows with tools=... and evidence; verified only with observed MATCH or SEMANTIC evidence.
