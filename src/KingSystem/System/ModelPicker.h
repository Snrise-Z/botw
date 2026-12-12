#pragma once

#include <heap/seadDisposer.h>

namespace ksys {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class ModelPicker {
    SEAD_SINGLETON_DISPOSER(ModelPicker)

public:
    void init(sead::Heap* heap);
    void postCalc();
};

}  // namespace ksys
