#include "Game/Actor/Damage/actClothStiffnessMgr.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "KingSystem/Physics/Cloth/physClothResource.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physParamSet.h"
#include "KingSystem/Resource/Actor/resResourcePhysics.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/VFR.h"

namespace uking {

ClothStiffnessMgr::Slot*
ClothStiffnessMgr::findSlotByClothName(const sead::SafeString& cloth_name) {
    mCS.lock();

    Slot* result = nullptr;
    for (auto& slot : mSlots) {
        if (slot.mRefCount > 0 && slot.mClothName == cloth_name) {
            result = &slot;
            break;
        }
    }

    mCS.unlock();
    return result;
}

// NON_MATCHING: identical instruction sequence; the compiler only chooses a different register for
// the intermediate stiffness product and places the early-return block inline instead of merging it
// with the "no free slot" return.
bool ClothStiffnessMgr::addActorCloth(ksys::act::Actor* actor, f32 stiffness30, f32 stiffness20) {
    const sead::SafeString cloth_name =
        actor->getParam()->getRes().mPhysics->getParamSet().cloth_set->cloth_setup_file_path.ref();

    auto* physics = actor->getPhysics();
    if (!physics)
        return false;
    auto* cloth_set = physics->getClothSet();
    if (!cloth_set)
        return false;
    auto* cloth_resource = cloth_set->getClothResource();
    if (!cloth_resource)
        return false;

    mCS.lock();
    Slot* slot = findSlotByClothName(cloth_name);
    if (slot) {
        ++slot->mRefCount;
    } else {
        mCS.lock();
        slot = &mSlots[0];
        if (slot->mRefCount != 0) {
            slot = &mSlots[1];
            if (slot->mRefCount != 0) {
                slot = &mSlots[2];
                if (slot->mRefCount != 0) {
                    mCS.unlock();
                    mCS.unlock();
                    return false;
                }
            }
        }
        mCS.unlock();

        slot->mRefCount = 1;
        slot->mClothName = cloth_name;
        slot->mStiffness30 = stiffness30;
        slot->mStiffness20 = stiffness20;
        slot->mClothResource = cloth_resource;

        sead::FormatFixedSafeString<128> path("Physics/Cloth/%s", cloth_name.cstr());

        ksys::res::SimpleLoadRequest request;
        request.mHasHandle = true;
        request.mLaneId = 1;
        request.mPath = path;
        request.mRequester = "ClothStiffnessMgr";
        ksys::res::Handle::Status status = ksys::res::Handle::Status::NoFile;
        slot->mHandle.load(path, &request, &status);

        const f32 delta = ksys::VFR::instance()->getDeltaFrame();
        mCS.lock();
        if (slot->mRefCount > 0 && slot->mClothResource != nullptr) {
            if (delta <= 1.0f)
                ksys::phys::setClothStiffness(slot->mClothResource, slot->mStiffness30);
            else {
                const f32 scaled = delta * slot->mStiffness20 * (2.0f / 3.0f);
                ksys::phys::setClothStiffness(slot->mClothResource, sead::Mathf::min(1.0f, scaled));
            }
        }
        mCS.unlock();
    }

    mCS.unlock();
    return true;
}

void ClothStiffnessMgr::removeActorCloth(ksys::act::Actor* actor) {
    const sead::SafeString cloth_name =
        actor->getParam()->getRes().mPhysics->getParamSet().cloth_set->cloth_setup_file_path.ref();

    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* cloth_set = physics->getClothSet();
    if (!cloth_set)
        return;
    if (!cloth_set->getClothResource())
        return;

    mCS.lock();
    if (auto* slot = findSlotByClothName(cloth_name)) {
        if (--slot->mRefCount == 0)
            slot->mHandle.requestUnload();
    }
    mCS.unlock();
}

void ClothStiffnessMgr::clearSlots() {
    mCS.lock();

    for (auto& slot : mSlots) {
        slot.mClothResource = nullptr;
        slot.mRefCount = 0;
    }

    mCS.unlock();
}

// NON_MATCHING: identical instruction sequence; the compiler only chooses a different register for
// the intermediate stiffness product.
void ClothStiffnessMgr::updateStiffnessForDeltaTime() {
    if (!mCS.tryLock())
        return;

    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    if (delta != mLastDeltaFrame) {
        for (auto& slot : mSlots) {
            mCS.lock();
            if (slot.mRefCount > 0 && slot.mClothResource != nullptr) {
                if (delta <= 1.0f)
                    ksys::phys::setClothStiffness(slot.mClothResource, slot.mStiffness30);
                else {
                    const f32 scaled = delta * slot.mStiffness20 * (2.0f / 3.0f);
                    ksys::phys::setClothStiffness(slot.mClothResource,
                                                  sead::Mathf::min(1.0f, scaled));
                }
            }
            mCS.unlock();
        }
        mLastDeltaFrame = delta;
    }

    mCS.unlock();
}

}  // namespace uking
