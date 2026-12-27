#include "Game/Actor/NPC/actNpc.h"

#include <heap/seadHeap.h>
#include <limits>
#include <new>

#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBoneControl.h"
#include "KingSystem/Mii/miiPartName.h"
#include "KingSystem/Physics/Rig/physIkController.h"

namespace uking::act {

// NON_MATCHING: the compiler merges some redundant stores that the original keeps (the
// mProcLinkSlots array zeroing, reloading the zero vector) and orders a few stores differently.
NPC::NPC(const ksys::act::BaseProc::CreateArg& arg)
    : NPCBase(arg), mActorAtk(this), mWeapons(this), mDamageMgr(this), mRideInfo(this),
      mPartsActorList(this) {}

// NON_MATCHING: the compiler inlines RideInfo's destructor, including the link reset and the
// call to HorseRideInfo's destructor. The original calls it out of line. NPC's secondary tables
// still start one slot earlier because its final virtual method, calcDamage, is undeclared.
NPC::~NPC() = default;

NPC* NPC::construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) NPC(arg);
}

void NPC::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {
    NPCBase::onPreDeleteStart_(arg);
}

// NON_MATCHING: the pre-delete callbacks are devirtualised and the pre-delete2 dispatch is
// elided because DamageMgrNPC does not override it; the rest is identical.
void NPC::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    NPCBase::preDelete2_(arg);

    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    mActorAtk.free();
    mDamageMgr.deleteCallbacks();
    mDamageMgr.preDelete1();
    mDamageMgr.preDelete2();

    mShopData.freeItemBuffer();

    mCurveSpeedParams.freeBuffer();

    if (mIkController) {
        ksys::phys::destroyIkController(mIkController);
        mIkController = nullptr;
    }
}

bool NPC::startPreparingForPreDelete_() {
    if ((mFlags & cFlagRideActorAttached) == 0) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mRideActorLink, &accessor))
            accessor.deleteEx(ksys::act::BaseProc::DeleteReason::Normal);
    } else if (!mRideInfo.mRiddenActorLink.isAccessingSpecifiedProcUnsafe(mRideInfo.mOwner)) {
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(
                mRideInfo.mRiddenActorLink.getProc(nullptr, mRideInfo.mOwner))) {
            actor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                            ksys::act::BaseProc::DeleteReason::Normal);
        }
    }

    return Actor::prepareForPreDelete();
}

void NPC::applyModelOpacityToMii(f32 opacity) {
    const auto* umii = mUMii;
    if (!umii)
        return;

    const f32 complement = 1.0f - mHatOpacity;
    ksys::mii::setUMiiHatOpacity(getModel(), *umii, mHatOpacity * opacity, complement * opacity);
    ksys::mii::setUMiiBackPackOpacity(getModel(), getASListIfValid(), *umii,
                                      mBackPackOpacity * opacity);
    ksys::mii::setUMiiGlassesOpacity(getModel(), *umii, mGlassesOpacity * opacity);
}

void NPC::postCalcEnd() {
    if (areAllEquippedWeaponsJobsPaused())
        updateEquippedWeaponMatrices();
}

void NPC::onModelOpacityApplied(f32 opacity) {
    applyModelOpacityToMii(opacity);
}

void NPC::onDeleteRequested_(DeleteReason reason) {
    failedDelete();
    getWeapons()->deleteAllWeapons(DeleteReason::Normal);
}

f32 NPC::getCurveSpeed(const sead::SafeString& as_name) const {
    if (mCurveSpeedParams.isBufferReady()) {
        const s32 count = mCurveSpeedParams.size();
        for (s32 i = 0; i < count; ++i) {
            if (mCurveSpeedParams[i].mName == as_name) {
                const f32 speed = mCurveSpeedParams[i].mSpeed;
                if (!(speed < std::numeric_limits<f32>::epsilon()))
                    return speed;
                break;
            }
        }
    }
    return as_name.findIndex("Walk") != -1 ? 1.309f : 2.356f;
}

bool NPC::setLookAt(bool enabled, LookAtType type, const sead::Vector3f& offset,
                    ksys::act::BaseProcLink* target, const sead::Vector3f& pos) {
    if (!getActorBoneControl() || !getActorBoneControl()->getBoneControl())
        return false;
    getActorBoneControl()->getBoneControl()->clearLookAt();
    mLookAtEnabled = enabled;
    mLookAtType = type;
    mLookAtLink.reset();
    if (type == LookAtType::Actor) {
        if (!target)
            return false;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(target, &accessor);
        if (!accessor.linkAcquire(&mLookAtLink))
            return false;
    }
    mLookAtOffset = offset;
    mLookAtPos = pos;
    return true;
}

bool NPC::clearLookAt(bool enabled) {
    if (enabled && mLookAtEnabled)
        return true;
    return setLookAt(enabled, LookAtType::None, sead::Vector3f::zero, nullptr,
                     sead::Vector3f::zero);
}

void* NPC::getIkController() {
    return mIkController;
}

void NPC::requestNoticeUIState(s32 state, f32 duration) {
    if (mRequestedNoticeUIState > state)
        return;
    mRequestedNoticeUIState = state;
    mRequestedNoticeUIDuration = duration;
}

s32 NPC::getNoticeUIState() const {
    return mNoticeUIState;
}

ksys::act::ActorWeapons* NPC::getWeapons() {
    return &mWeapons;
}

ksys::act::ActorContactCollector* NPC::getContactCollector() {
    return mContactCollector;
}

ksys::act::IDamageManager* NPC::getDamageMgr() {
    return &mDamageMgr;
}

}  // namespace uking::act
