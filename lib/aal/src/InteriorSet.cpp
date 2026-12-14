#include "aal/InteriorSet.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

#include "aal/Interior.h"

namespace aal {

InteriorSet::InteriorSet() : mOverrideIndex(-1) {}

InteriorSet::~InteriorSet() {
    for (s32 i = 0; i < mInteriors.size(); i++) {
        if (Interior* interior = mInteriors[i])
            delete interior;
    }

    mInteriors.freeBuffer();
}

// NON_MATCHING: the compiler keeps the address of mInteriors in a register and uses it for the
// later accesses instead of rematerialising this + 8; the same fields are read and written.
void InteriorSet::initialize(const sead::Buffer<InteriorType>& types, sead::Heap* heap) {
    mInteriors.allocBuffer(sead::Mathi::max(types.size(), 1), heap);

    if (!mInteriors.isBufferReady() || !mInteriors.isEmpty())
        return;

    for (const InteriorType& type : types)
        mInteriors.pushBack(Interior::create(type, heap));
}

Interior* InteriorSet::getInterior(s32 index) const {
    if (!mInteriors.isBufferReady())
        return nullptr;

    if (mInteriors.isEmpty())
        return nullptr;

    if (mOverrideIndex >= 0)
        index = mOverrideIndex;

    if (index >= mInteriors.size())
        index = 0;

    return mInteriors[index];
}

s32 InteriorSet::getNumOfInterior() const {
    if (!mInteriors.isBufferReady())
        return 0;

    return mInteriors.size();
}

void InteriorSet::setInteriorSize(f32 size) {
    for (s32 i = 0; i < mInteriors.size(); i++) {
        if (Interior* interior = mInteriors[i])
            interior->setInteriorSize(size);
    }
}

}  // namespace aal
