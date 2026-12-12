#pragma once

#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

// TODO: incomplete. Only the singleton machinery is decompiled so far.
class ModelPicker {
    SEAD_SINGLETON_DISPOSER(ModelPicker)

public:
    ModelPicker() = default;

    void init(sead::Heap* heap);
    void postCalc();

private:
    void* _20 = nullptr;
    void* _28 = nullptr;
    void* _30 = nullptr;
    s32 _38 = 0;
    sead::BoundBox2f mBounds;
    u8 _4c[0x74] = {};
};
KSYS_CHECK_SIZE_NX150(ModelPicker, 0xc0);

}  // namespace ksys
