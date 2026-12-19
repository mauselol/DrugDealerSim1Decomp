// src: reasoned 0x141582240 - null-guarded virtual getter (slot 32 = 0x100)
// whose float result is stored through an out pointer.

struct ProviderBase {
#define V(n) virtual void Slot##n() = 0;
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31)
#undef V
    virtual float GetValue() = 0;
};

void StoreValue(float** Out, ProviderBase** In) {
    if (*In != nullptr) {
        *(*Out) = (*In)->GetValue();
    }
}
