// src: reasoned 0x141c5f630
// Original size: 38 bytes
// Flags: /O2 /GS- (pack) - original is an unoptimized /Od build; see best_attempts.json

// Returns true when the 16-bit id equals the primary id (1).
bool IsPrimaryId(unsigned short Id) {
    // Explicit bool cast keeps the /Od byte-wide temp (c6 04 24 imm8).
    return (bool)(Id == 1);
}
