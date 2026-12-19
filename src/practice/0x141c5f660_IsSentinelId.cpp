// src: reasoned 0x141c5f660
// Original size: 40 bytes
// Flags: /O2 /GS- (pack) - original is an unoptimized /Od build; see best_attempts.json

// Returns true when the 16-bit id equals the sentinel 0xFF00.
bool IsSentinelId(unsigned short Id) {
    // Explicit bool cast keeps the /Od byte-wide temp (c6 04 24 imm8).
    return (bool)(Id == 0xff00);
}
