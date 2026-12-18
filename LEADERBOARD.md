# Leaderboard

Generated from `tracker/functions.csv` by `checker/leaderboard.py`.
Last tracker update: **2026-12-17 17:44** (UTC).

## Overall

- **3,598** functions verified - **74,283** of 32,113,152 `.text` bytes (**0.231 %**)
- 1,339 byte-exact matches, 2,259 semantic-verified
- 459 logged failures (see `tracker/failures.csv`)

Progress:

```
------------------------ 0.231%
```

## Contributors

| # | solver | functions | bytes | byte-exact | semantic |
|---|---|---|---|---|---|
| 1 | Nuhhder | 3598 | 74,283 | 1339 | 2259 |

## Models

| # | model | functions | bytes | byte-exact | semantic |
|---|---|---|---|---|---|
| 1 | Muse Ember 1.1 | 1817 | 44,759 | 619 | 1198 |
| 2 | SubQ Savant 1.4 | 1337 | 20,609 | 502 | 835 |
| 3 | Iceman Free | 298 | 5,350 | 153 | 145 |
| 4 | DeepSeek V4.1 Flash | 53 | 2,137 | 43 | 10 |
| 5 | Nemotron 3.5 Super VL | 90 | 1,352 | 22 | 68 |
| 6 | Inkling 2 Mini | 2 | 46 | 0 | 2 |
| 7 | fallout4-decompiler (LM Studio) | 1 | 30 | 0 | 1 |

## Progress by function size

| size band (bytes) | verified functions | verified bytes |
|---|---|---|
| 0-15 | 1341 | 14,048 |
| 16-31 | 2168 | 51,706 |
| 32-63 | 14 | 657 |
| 64-127 | 66 | 6,602 |
| 128-255 | 9 | 1,270 |
| 256-511 | 0 | 0 |
| 512-1023 | 0 | 0 |
| 1024-4095 | 0 | 0 |
| 4096+ | 0 | 0 |

## Largest verified functions

| address | size | name | match |
|---|---|---|---|
| 0x140053c90 | 150 | opus_packet_unpad | semantic |
| 0x1400d9d00 | 150 | CopyStructToGlobals | semantic |
| 0x14004bbf0 | 142 | opus_packet_get_nb_samples | semantic |
| 0x140033c6d | 141 | WordSwapAndCallAesDecrypt | semantic |
| 0x140033ffd | 141 | WordSwapAndCallAesEncrypt | semantic |
| 0x1400b4400 | 140 | PackBits | semantic |
| 0x1400972d0 | 138 | LogBytes | semantic |
| 0x14009f4b0 | 135 | UpdateGate | semantic |
| 0x1400a3890 | 133 | FillFloats | semantic |
| 0x1400d36e0 | 126 | CopyGlobalValue4 | semantic |
| 0x1400d37f0 | 126 | CopyGlobalValue4b | semantic |
| 0x1400d3fa0 | 126 | CopyGlobalValue4c | semantic |
| 0x1400d4a90 | 126 | InitAudioCapture | semantic |
| 0x1400902a0 | 124 | WaitForReady | semantic |
| 0x141c2cd20 | 119 | ReadPacked16 | byte-exact |

## Latest verified

| when (UTC) | address | name | status |
|---|---|---|---|
| 2026-12-17 17:44 | 0x141382930 | GetNestedPtr | verified |
| 2026-12-17 17:35 | 0x140dbdd40 | vtbl7_call_return_u8 | verified |
| 2026-12-17 17:35 | 0x140e5a240 | setFlagField_u32 | verified_semantic |
| 2026-12-17 17:35 | 0x140c9b2f0 | manage_refcount_array | verified_semantic |
| 2026-12-17 17:35 | 0x140e11c60 | reset_critical_section_state | verified_semantic |
| 2026-12-17 17:21 | 0x1404d40a0 | flag_small_global | verified_semantic |
| 2026-12-17 17:19 | 0x1412e81e0 | forward_to_7d880 | verified_semantic |
| 2026-12-17 17:19 | 0x141a2eb20 | set_vtable_quad | verified_semantic |
| 2026-12-17 17:19 | 0x141b15b90 | forward_string_data | verified_semantic |
| 2026-12-17 17:19 | 0x141b16ff0 | set_vtable_float_attr | verified_semantic |
| 2026-12-17 17:19 | 0x141b17000 | set_vtable_box2i_attr | verified_semantic |
| 2026-12-17 17:19 | 0x1411feb40 | fwd_f1411f9410 | verified_semantic |
| 2026-12-17 17:19 | 0x1412dd090 | fwd_f1412e3ee0 | verified_semantic |
| 2026-12-17 17:19 | 0x1412e81d0 | fwd_f14027d880 | verified_semantic |
| 2026-12-17 17:08 | 0x1412b4aa0 | set_neg_one_if_nonzero | verified |
