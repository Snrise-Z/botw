#include "Game/Actor/AI/aiSiteBossReflectArrowRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message sent by a bow child device when it breaks or disappears. The payload is its ID.
static constexpr u32 cDestroyedMessageType = 0x08000057;

// The minimum distance between the boss and a child device for it to be picked as the reflect
// target. Devices that are closer are ignored.
static constexpr f32 cMinChildDeviceDistance = 15.0f;

SiteBossReflectArrowRoot::SiteBossReflectArrowRoot(const InitArg& arg)
    : SiteBossShootNormalArrowRoot(arg) {}

SiteBossReflectArrowRoot::~SiteBossReflectArrowRoot() = default;

bool SiteBossReflectArrowRoot::isChangeable() const {
    return false;
}

bool SiteBossReflectArrowRoot::isHoldTimeOver() {
    return checkHoldTimeOver(this, false);
}

bool SiteBossReflectArrowRoot::init_(sead::Heap* heap) {
    return SiteBossShootNormalArrowRoot::init_(heap);
}

void SiteBossReflectArrowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossShootNormalArrowRoot::enter_(params);

    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!site_boss) {
        setFailed();
        return;
    }

    mNumAvailableChildDevices = 0;
    for (s32 i = 0; i < SiteBossChildActors::cNumChildDevices; ++i) {
        auto& link = site_boss->mChildActors.mChildDeviceLinks[i];
        if (link.hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&link, &accessor);
            if (accessor.isStateCalc()) {
                ++mNumAvailableChildDevices;
                mIsChildDeviceUnusable[i] = false;
                mIsChildDeviceSelected[i] = false;
                mChildDeviceDistances[i] = 0.0f;
                continue;
            }
        }

        mIsChildDeviceUnusable[i] = true;
        mIsChildDeviceSelected[i] = false;
        mChildDeviceDistances[i] = -1.0f;
    }

    if (mNumAvailableChildDevices > SiteBossChildActors::cNumChildDevices) {
        mNumAvailableChildDevices = SiteBossChildActors::cNumChildDevices;
    } else if (mNumAvailableChildDevices == 0) {
        setFinished();
    }

    mSearchedArrowIndex = -1;
    mTargetChildDeviceIndex = -1;
}

void SiteBossReflectArrowRoot::leave_() {
    SiteBossShootNormalArrowRoot::leave_();

    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!site_boss)
        return;

    site_boss->mChildActors.sendMsg800004F(getEnemyTargetLink(mActor),
                                           SiteBossChildActors::cNumChildDevices);
}

void SiteBossReflectArrowRoot::loadParams_() {
    SiteBossShootNormalArrowRoot::loadParams_();
    getDynamicParam(&mIsReflectAmongChild_d, "IsReflectAmongChild");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void SiteBossReflectArrowRoot::calc_() {
    updateChildDeviceDistances();
    SiteBossShootNormalArrowRoot::calc_();
}

// NON_MATCHING: pure codegen difference. The normalized boss direction and the boss position are
// kept in different registers and stack slots, the rejected distance is loaded before the minimum
// distance test instead of being written by a separate block the test jumps to, and the final
// if/else is lowered to a conditional move; the calls, the computed distances and the values
// stored are identical.
void SiteBossReflectArrowRoot::updateChildDeviceDistances() {
    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!site_boss)
        return;

    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f dir(mtx(0, 2), mtx(1, 2), mtx(2, 2));
    dir.normalize();
    const sead::Vector3f pos = mtx.getTranslation();

    sead::Vector3f device_pos;
    for (s32 i = 0; i < *mArrowNum_s; ++i) {
        if (mIsChildDeviceUnusable[i]) {
            mChildDeviceDistances[i] = -1.0f;
            continue;
        }

        auto& link = site_boss->mChildActors.mChildDeviceLinks[i];
        if (!link.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.isStateCalc())
            device_pos = accessor.getActorMtx().getTranslation();

        sead::Vector3f to_device(device_pos.x - pos.x, 0.0f, device_pos.z - pos.z);
        const f32 dist = to_device.normalize();
        if (dist < cMinChildDeviceDistance) {
            mChildDeviceDistances[i] = -1.0f;
            continue;
        }

        const f32 angle = sead::Mathf::deg2rad(getChildDeviceSearchAngle());
        if (to_device.dot(dir) >= sead::Mathf::cos(angle))
            mChildDeviceDistances[i] = dist;
        else
            mChildDeviceDistances[i] = -1.0f;
    }
}

void SiteBossReflectArrowRoot::onShootArrow() {}

void SiteBossReflectArrowRoot::changeToShootArrow() {
    onShootArrow();

    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target_pos;

    if (!getTargetChildDevicePos(&target_pos))
        SiteBossShootNormalArrowRoot::getTargetPos(&target_pos);

    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addPointer(nullptr, "ArrowHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.acquireActor(nullptr, "IgniteActor", -1);
    pack.addInt(mArrowIndex, "Index", -1);
    pack.addInt(SiteBossShootNormalArrowRoot::getAtAttr(), "AtAttr", -1);
    changeChild("弾発射", &pack);
}

// NON_MATCHING: pure codegen difference. The result is kept in another register, the two constant
// offsets of the child device link address are folded into one, and the store of the searched
// arrow index is hoisted out of the branches because both of them store the same value; the
// control flow, the values stored and the result are identical.
bool SiteBossReflectArrowRoot::getTargetChildDevicePos(sead::Vector3f* pos) {
    auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!site_boss)
        return false;

    const u32 index = mArrowIndex;
    if (index > SiteBossChildActors::cNumChildDevices - 1)
        return false;

    bool searched = false;
    if (mSearchedArrowIndex != static_cast<s32>(index)) {
        mSearchedArrowIndex = index;
        searched = true;
    } else if (mTargetChildDeviceIndex == -1) {
        mSearchedArrowIndex = index;
        searched = true;
    }

    if (searched) {
        const u32 num = *mArrowNum_s;
        for (u32 i = 0; i < num; ++i) {
            if (mIsChildDeviceSelected[i])
                continue;
            if (mChildDeviceDistances[i] > 0.0f) {
                mIsChildDeviceSelected[i] = true;
                mTargetChildDeviceIndex = i;
                break;
            }
        }
    }

    if (mTargetChildDeviceIndex == -1)
        return false;

    const bool use_current = searched || mChildDeviceDistances[mTargetChildDeviceIndex] > 0.0f;
    if (!use_current) {
        mIsChildDeviceSelected[mTargetChildDeviceIndex] = false;
        bool found = false;
        const u32 num = *mArrowNum_s;
        for (u32 i = 0; i < num; ++i) {
            if (mChildDeviceDistances[i] > 0.0f) {
                mIsChildDeviceSelected[i] = true;
                mTargetChildDeviceIndex = i;
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    auto& link = site_boss->mChildActors.mChildDeviceLinks[mTargetChildDeviceIndex];
    if (!link.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    if (accessor.isStateCalc()) {
        const sead::Matrix34f& mtx = accessor.getActorMtx();
        pos->x = mtx(0, 3);
        pos->y = mtx(1, 3);
        pos->z = mtx(2, 3);
        return true;
    }
    return false;
}

void SiteBossReflectArrowRoot::getTargetPos(sead::Vector3f* pos) {
    if (getTargetChildDevicePos(pos))
        return;
    SiteBossShootNormalArrowRoot::getTargetPos(pos);
}

void SiteBossReflectArrowRoot::getShootTargetPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    const sead::Matrix34f& mtx = accessor.getActorMtx();
    pos->x = mtx(0, 3);
    pos->y = mtx(1, 3);
    pos->z = mtx(2, 3);
}

bool SiteBossReflectArrowRoot::isAllArrowsShot() {
    return SiteBossShootNormalArrowRoot::isAllArrowsShot() |
           (mArrowIndex >= mNumAvailableChildDevices);
}

bool SiteBossReflectArrowRoot::canContinueShooting() {
    return true;
}

const sead::Vector3f* SiteBossReflectArrowRoot::getArrowPosOffset() {
    return &sead::Vector3f::zero;
}

bool SiteBossReflectArrowRoot::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value != cDestroyedMessageType)
        return false;

    if (!msg->getUserData())
        return false;

    const s32 id = *static_cast<s32*>(msg->getUserData());
    if (static_cast<u32>(id) > static_cast<u32>(SiteBossChildActors::cNumChildDevices))
        return true;

    mIsChildDeviceUnusable[id] = true;
    return true;
}

f32 SiteBossReflectArrowRoot::getChildDeviceSearchAngle() {
    return 40.0f;
}

}  // namespace uking::ai
