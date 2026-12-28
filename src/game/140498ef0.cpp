// address: 0x140498ef0
// name: ATrainControllerCode::initOnWorld
#include "types/ATrainControllerCode.h"

// C++ has no syntax to call "the Nth virtual function," and adding real virtuals to
// ATrainControllerCode would shift its fixed layout (segments must stay at 0x330).
// Casting this to an unrelated type whose 41st virtual sits at vtable offset 0x140
// emits the game's exact 'call [rax + 0x140]' and, at runtime, dispatches through the
// object's own vtable just like the game does.
struct VirtualAt40 {
    virtual int64 v0() = 0;
    virtual int64 v1() = 0;
    virtual int64 v2() = 0;
    virtual int64 v3() = 0;
    virtual int64 v4() = 0;
    virtual int64 v5() = 0;
    virtual int64 v6() = 0;
    virtual int64 v7() = 0;
    virtual int64 v8() = 0;
    virtual int64 v9() = 0;
    virtual int64 v10() = 0;
    virtual int64 v11() = 0;
    virtual int64 v12() = 0;
    virtual int64 v13() = 0;
    virtual int64 v14() = 0;
    virtual int64 v15() = 0;
    virtual int64 v16() = 0;
    virtual int64 v17() = 0;
    virtual int64 v18() = 0;
    virtual int64 v19() = 0;
    virtual int64 v20() = 0;
    virtual int64 v21() = 0;
    virtual int64 v22() = 0;
    virtual int64 v23() = 0;
    virtual int64 v24() = 0;
    virtual int64 v25() = 0;
    virtual int64 v26() = 0;
    virtual int64 v27() = 0;
    virtual int64 v28() = 0;
    virtual int64 v29() = 0;
    virtual int64 v30() = 0;
    virtual int64 v31() = 0;
    virtual int64 v32() = 0;
    virtual int64 v33() = 0;
    virtual int64 v34() = 0;
    virtual int64 v35() = 0;
    virtual int64 v36() = 0;
    virtual int64 v37() = 0;
    virtual int64 v38() = 0;
    virtual int64 v39() = 0;
    virtual int64 v40() = 0;
};

float ATrainControllerCode::initOnWorld()
{
    if (!reinterpret_cast<VirtualAt40*>(this)->v40())
        return 0.0f;
    float result = 1.0f;
    this->isInitialized = true;
    return result;
}
