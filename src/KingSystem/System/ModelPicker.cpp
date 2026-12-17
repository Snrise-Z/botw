#include "KingSystem/System/ModelPicker.h"

namespace ksys {

void ModelPicker::init(sead::Heap* heap) {
    mHeap = heap;
}

// NON_MATCHING: the stores that zero the fields at 0x20 and 0x38 are emitted in a different
// order than in the original (same instructions, different scheduling).
SEAD_SINGLETON_DISPOSER_IMPL(ModelPicker)

}  // namespace ksys
