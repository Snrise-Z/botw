#include "gsys/gsysModelDebugInfo.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

ModelDebugInfo::~ModelDebugInfo() {}

void ModelDebugInfo::initializeAnimation(const nn::g3d::SkeletalAnimObj::Builder& builder,
                                         sead::Heap* heap) {
    mAnimationDebugInfo.initialize(builder, heap);
    mModel->getAnimation()->setAnimationDebugInfo(&mAnimationDebugInfo);
}

// NON_MATCHING: the compiler keeps the address of the lazily initialized type info in a register
// and derives the guard address from it, while the original loads both separately; the values and
// the control flow are identical.
void ModelDebugInfo::resetEditModelIndex() {
    mEditModelIndex = -1;

    for (s32 i = 0; i < mModel->getUnits().size(); ++i) {
        ModelUnit* unit = mModel->getUnits().unsafeAt(i)->mModelUnit;

        static const sead::RuntimeTypeInfo::Derive<ModelUnit> sModelUnitTypeInfo;
        if (unit != nullptr && unit->checkDerivedRuntimeTypeInfo(&sModelUnitTypeInfo)) {
            mEditModelIndex = i;
            return;
        }
    }
}

}  // namespace gsys
