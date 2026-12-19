# c2scope (MSVC c2.dll back-end tracer) - applicability note

Project: https://github.com/NoahBPeterson/c2scope (MIT)

What it does: hooks Microsoft's `c2.dll` while it compiles and traces register
allocation, IL passes, scheduling and block layout; ships models and search tools
(`rasim`, `symkeys`, `slots`, `sched`, `ncolsim`, `tsweep`, `helpersweep`,
`rwsweep`, `c2force`, `slotwant`, `il2c_lift`, `lift2il64`, ...) that answer
"which source edit gives these variables these registers?".

Supported c2 builds (exact builds, hash-checked): VC6+Processor Pack (13.00.9044),
VS .NET 2002 (13.00.9466), VS .NET 2003 (13.10), VS2005 (14.00), VS2008 (15.00),
VS2012 x64 (17.00), Xbox 360 XDK.

Relevance to DDS1: the target was built with VS2017 v141 (cl 19.16.27054, c2 19.16).
c2scope covers c2 up to 17.00, so it does NOT apply to our primary toolchain.
It would help only for functions proven to come from an older MSVC, or as
methodology for our own allocator probes. Setup also needs uv, Rust, PDB symbols
and a patched private c2 copy - not worth it while v141 is the target.

Codegen failures we keep hitting that this class of tool addresses: register
allocation (rax vs rdx), tail-call collapse, block-order/polarity, immediate
materialization. Our current workaround remains probing source spellings + flags
and recording honest failures.
