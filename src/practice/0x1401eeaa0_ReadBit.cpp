// src: reasoned from original.asm - bit-stream reader
// 0x1401eeaa0, 80 bytes, /O2 /GS-

struct BitReader {
    unsigned char* m_begin;        // +0x00
    unsigned char* m_end;          // +0x08
    unsigned long long m_bitPos;   // +0x10
    void* m_overflowCtx;           // +0x18
    void (*m_onOverflow)(void*);   // +0x20

    int ReadBit();
};

// Q14: read one bit at m_bitPos; on out-of-range, notify and return 0.
int BitReader::ReadBit() {
    unsigned long long pos = m_bitPos;
    unsigned long long idx = pos >> 3;
    if (m_begin + idx < m_end) {
        int shift = 7 - (int)(pos & 7);
        int bit = (m_begin[idx] >> shift) & 1;
        m_bitPos = pos + 1;
        return bit;
    }
    m_onOverflow(m_overflowCtx);
    return 0;
}
