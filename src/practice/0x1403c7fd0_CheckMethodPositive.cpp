// src: reasoned 0x1403c7fd0 - vcall slot 1 guarded by flag, int-ified result
// Original size: 36 bytes
// Flags: /O2 /GS-

struct Base {
    virtual ~Base();
    virtual int Method(int value);
};

int CheckMethodPositive(Base* self, int value, int flag) {
    if (flag != 0)
        return 0;
    if (self->Method(value) > 0)
        return 1;
    return 0;
}
