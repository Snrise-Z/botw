#include "KingSystem/ActorSystem/AS/ASList.h"

#include <basis/seadNew.h>
#include <cstring>

#include "KingSystem/Utils/Types.h"

namespace ksys::as {

// NON_MATCHING: the stores that initialise the members are scheduled in a different order; the
// values that are written are the same.
ASList::ASList() : mVecA(sead::Vector3f::zero), mVecB(sead::Vector3f::zero) {
    memset(mNamesBuffer, 0, sizeof(mNamesBuffer));
    initSlotNames(mNamesBuffer);

    for (s32 i = 0; i < 0x43; ++i)
        mObjectIndices[i] = -1;
}

// NON_MATCHING: the two branches that release objects with the global delete operator share a
// single block and the last loop iteration is not duplicated, so the block layout and the code size
// differ; the behaviour is identical.
ASList::~ASList() {
    reset(true);

    mSequences.freeBuffer();
    mSequenceSets.freeBuffer();

    if (mPoseBuffer) {
        delete mPoseBuffer;
        mPoseBuffer = nullptr;
    }

    for (auto& handle : mHandles)
        handle.clear();
    mHandles.freeBuffer();

    for (s32 i = 0; i < 0x43; ++i) {
        const s32 index = mObjectIndices[i];
        if (index < 0)
            continue;

        if (i == 0x15) {
            operator delete(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i == 0x40) {
            delete static_cast<Object*>(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i >= 0x2c && i <= 0x3e) {
            delete static_cast<Object*>(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i == 0x42) {
            operator delete(mObjects[index]);
            mObjects[index] = nullptr;
        }
    }
    mObjects.freeBuffer();

    destroyObjectList(&mList178);
    destroyObjectList(&mList168);
}

}  // namespace ksys::as
