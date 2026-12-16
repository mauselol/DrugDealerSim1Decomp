# Provenance tags for names (Q9)

Every function name needs an allowed source + a tag:
- `// src: reflection <pak object path>` - strongest (UE reflection metadata)
- `// src: UE4.21 <Engine/... path>` - stock engine function (cite, don't decompile)
- `// src: RTTI <address>` - class name from MSVC RTTI
- `// src: DDS2 <function>` - twin in the sequel's decompile
- `// src: community <guide/mod>` - public modding facts (hint until verified)
- `// src: reasoned` - your own reasoned name from the decompile (weakest; Q9 debt if FUN_)

Rules: one name = one address. Placeholder `FUN_<addr>` is accepted but flagged as debt.
Never claim provenance you don't have - "reasoned" is honest, invented sources are not.
