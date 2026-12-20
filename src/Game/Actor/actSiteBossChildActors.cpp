#include "Game/Actor/actSiteBossChildActors.h"

#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking {

namespace {

/// The transceiver ID that is stored for child devices whose actor does not exist.
ksys::MesTransceiverId sInvalidTransceiverId;

/// Puts the actor linked to @a link to sleep if it is being calculated.
void sleepLinkedActorIfCalc(ksys::act::BaseProcLink& link) {
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    if (access.isStateCalc())
        access.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

/// Requests the deletion of the actor linked to @a link.
void deleteLaterLinkedActor(ksys::act::BaseProcLink& link) {
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

/// Wraps @a index around the range of child device slots.
s32 wrapChildDeviceIndex(s32 index) {
    if (index < 0)
        return SiteBossChildActors::cNumChildDevices - 1;
    if (index < SiteBossChildActors::cNumChildDevices)
        return index;
    return 0;
}

/// Returns the child device index that follows @a index, wrapping around the slot range.
s32 nextChildDeviceIndex(s32 index) {
    const s32 next = index + 1;
    if (next == SiteBossChildActors::cNumChildDevices)
        return 0;
    return next;
}

}  // namespace

void SiteBossChildActors::sendMsg800005C(int value) {
    sendMessageToChildDevices(mOwner, nullptr, ksys::MessageType(0x0800005c), value, 0, nullptr);
}

bool SiteBossChildActors::sendPendingChildMessage(s32 index) {
    if (mPendingMessages[index].value == 0)
        return false;

    mMessagePayloads[index].mParentProc->sendMessageMaybe(
        mChildDeviceTransceiverIds[index], mPendingMessages[index], &mMessagePayloads[index], true);
    mPendingMessages[index] = 0;
    return true;
}

void SiteBossChildActors::setChildDevice(ksys::act::Actor* actor, s32 index) {
    if (actor == nullptr)
        return;

    auto& link = mChildDeviceLinks[index];
    if (link.hasProc())
        return;

    link.acquire(actor, false);
    mChildDeviceTransceiverIds[index] = *actor->getMessageTransceiver().getId();
}

void SiteBossChildActors::setNormalArrow(ksys::act::Actor* actor, s32 index) {
    if (actor != nullptr && !mNormalArrowLinks[index].hasProc()) {
        mNormalArrowLinks[index].acquire(actor, false);
        return;
    }

    auto& link = mNormalArrowLinks[index];
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    link.acquire(actor, false);
}

void SiteBossChildActors::setPierceBullet(ksys::act::Actor* actor) {
    if (actor != nullptr && !mPierceBulletLink.hasProc()) {
        mPierceBulletLink.acquire(actor, false);
        return;
    }

    if (!mPierceBulletLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&mPierceBulletLink, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    mPierceBulletLink.acquire(actor, false);
}

void SiteBossChildActors::setReflectArrow(ksys::act::Actor* actor, s32 index) {
    if (actor != nullptr && !mReflectArrowLinks[index].hasProc()) {
        mReflectArrowLinks[index].acquire(actor, false);
        return;
    }

    auto& link = mReflectArrowLinks[index];
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    link.acquire(actor, false);
}

void SiteBossChildActors::setArrowRainChild(ksys::act::Actor* actor, s32 index) {
    if (actor != nullptr && !mArrowRainChildLinks[index].hasProc()) {
        mArrowRainChildLinks[index].acquire(actor, false);
        return;
    }

    auto& link = mArrowRainChildLinks[index];
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    link.acquire(actor, false);
}

ksys::act::BaseProcLink* SiteBossChildActors::getNormalArrowLink(s32 index) {
    return &mNormalArrowLinks[index];
}

ksys::act::BaseProcLink* SiteBossChildActors::getPierceBulletLink() {
    return &mPierceBulletLink;
}

ksys::act::BaseProcLink* SiteBossChildActors::getReflectArrowLink(s32 index) {
    return &mReflectArrowLinks[index];
}

ksys::act::BaseProcLink* SiteBossChildActors::getArrowRainChildLink(s32 index) {
    return &mArrowRainChildLinks[index];
}

// NON_MATCHING: pure codegen difference. The fallback search loop counts in the opposite direction
// and the wrapped next index is forwarded through an extra, equivalent comparison; the candidates
// that are visited, the live device checks and the returned link are identical.
ksys::act::BaseProcLink* SiteBossChildActors::getRandomOtherChildLink(s32 index) {
    u32 live_mask = 0;
    for (s32 i = 0; i < cNumChildDevices; ++i) {
        if (mChildDeviceLinks[i].hasProc() && i != index)
            live_mask |= 1 << i;
    }

    s32 r = sead::GlobalRandom::instance()->getU32(cNumChildDevices);
    if (!(live_mask & (1 << r))) {
        for (s32 i = 0; i < cNumChildDevices; ++i) {
            r = nextChildDeviceIndex(r);
            if (r == index)
                r = nextChildDeviceIndex(index);
            if (live_mask & (1 << r))
                break;
        }
    }

    return &mChildDeviceLinks[r];
}

// NON_MATCHING: pure codegen difference. The index wrap and the search loop were compiled with
// the upper-bound test and the loop counter in a different order; the indices that are visited,
// the links that are checked for being live and the returned index are identical.
s32 SiteBossChildActors::findNextLiveChildDeviceIdx(s32 start, s32 step, s32 skip) {
    s32 index = wrapChildDeviceIndex(start + step);
    if (index == skip)
        index = wrapChildDeviceIndex(skip + step);

    if (mChildDeviceLinks[index].hasProc())
        return index;

    for (s32 i = 0; i < cNumChildDevices; ++i) {
        index = wrapChildDeviceIndex(index + step);
        if (index == skip)
            index = wrapChildDeviceIndex(skip + step);
        if (mChildDeviceLinks[index].hasProc())
            break;
    }

    return index;
}

// NON_MATCHING: pure codegen difference. The compiler merges two stores when copying the actor's
// position into the velocity calculation (244 instead of 245 instructions); the values, the
// conditions and the order of the calls are identical.
void SiteBossChildActors::setChildDeviceTransformAndVelocity(const sead::Vector3f* pos, s32 index,
                                                             f32 speed, f32 scale) {
    auto& handle = mChildDeviceHandles[index];
    if (handle.isAllocatedOrFailed() && handle.isProcReady()) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(handle.getProc());
        if (actor != nullptr) {
            if (mChildDeviceLinks[0].hasProc()) {
                ksys::act::ActorLinkConstDataAccess access;
                ksys::act::acquireActor(&mChildDeviceLinks[0], &access);

                const sead::Vector3f cur_pos = access.getActorMtx().getTranslation();
                const sead::Matrix33f rot(access.getActorMtx());
                const sead::Vector3f new_scale(scale, scale, scale);
                actor->setMatrix(cur_pos, rot, &new_scale);
                actor->setRootAiIndexBeforeCalc(2);

                sead::Vector3f velocity = *pos;
                velocity.y += 2.0f;
                velocity -= cur_pos;
                velocity.normalize();
                velocity *= speed;
                actor->setVelocity(&velocity, nullptr);
            }
        }

        handle.releaseAndWakeProc();
        mChildDeviceLinks[index].acquire(actor, false);
        mChildDeviceTransceiverIds[index] = *actor->getMessageTransceiver().getId();
    } else if (mChildDeviceLinks[index].hasProc()) {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(&mChildDeviceLinks[index], &access);

        const sead::Vector3f cur_pos = access.getActorMtx().getTranslation();
        const sead::Vector3f new_scale(scale, scale, scale);

        sead::Vector3f velocity = *pos;
        velocity.y += 2.0f;
        velocity -= cur_pos;
        velocity.normalize();
        velocity *= speed;
        access.setProperties(access.getActorMtx(), &velocity, nullptr, &new_scale, false, 2, -1);
    }
}

// NON_MATCHING: pure codegen difference. The incoming arguments are kept in different registers and
// the transform built from @a mtx is constructed in a different order; the same values are stored
// and the same functions are called in the same order.
void SiteBossChildActors::setupChildDeviceAtMtx(ksys::act::Actor* owner, const sead::Matrix34f* mtx,
                                                s32 index, const AfterImagePayload& payload) {
    auto& handle = mChildDeviceHandles[index];
    if (handle.isAllocatedOrFailed() && handle.isProcReady()) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(handle.getProc());
        if (actor != nullptr) {
            const sead::Vector3f pos = mtx->getTranslation();
            const sead::Matrix33f rot(*mtx);
            const sead::Vector3f scale = sead::Vector3f::ones;
            actor->setMatrix(pos, rot, &scale);

            handle.releaseAndWakeProc();
            mChildDeviceLinks[index].acquire(actor, false);
            mChildDeviceTransceiverIds[index] = *actor->getMessageTransceiver().getId();
            mChildDeviceCreatedMask |= 1 << index;
            actor->clearFadeInCreate();
        }
    } else if (mChildDeviceLinks[index].hasProc()) {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(&mChildDeviceLinks[index], &access);
        if (access.isStateSleep())
            access.setProperties(*mtx, nullptr, nullptr, nullptr, false, 0, -1);
    }

    const bool has_link = mChildDeviceLinks[index].hasProc();
    if (owner != nullptr && has_link) {
        auto& after_image = mAfterImagePayloads[index];
        after_image.mOwnerActor = owner;
        after_image.mPos = payload.mPos;
        after_image.mFrame = payload.mFrame;
        after_image.mIsFlagSet = payload.mIsFlagSet;
        after_image.mIsShieldRepair = payload.mIsShieldRepair;
        after_image.mIsElecSword = payload.mIsElecSword;
        after_image.mIsElecShield = payload.mIsElecShield;
    }
}

// NON_MATCHING: pure codegen difference. The transform built from the boss's matrix is constructed
// in a different order, which needs a slightly smaller stack frame; the same values are stored and
// the same functions are called in the same order.
void SiteBossChildActors::updateChildDeviceCreation(s32 index) {
    auto& handle = mChildDeviceHandles[index];
    if (handle.isAllocatedOrFailed() && handle.isProcReady()) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(handle.getProc());
        if (actor != nullptr) {
            if (mAutoCreateChildDevices) {
                sead::Vector3f pos = mOwner->getMtx().getTranslation();
                pos.y += 3.0f;
                const sead::Matrix33f rot(mOwner->getMtx());
                const sead::Vector3f scale(mScale, mScale, mScale);
                actor->setMatrix(pos, rot, &scale);
            }

            handle.releaseAndWakeProc();
            mChildDeviceLinks[index].acquire(actor, false);
            mChildDeviceTransceiverIds[index] = *actor->getMessageTransceiver().getId();
            mChildDeviceCreatedMask |= 1 << index;
        }
    } else if (mChildDeviceLinks[index].hasProc()) {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(&mChildDeviceLinks[index], &access);
        if (mAutoCreateChildDevices) {
            sead::Vector3f pos = mOwner->getMtx().getTranslation();
            pos.y += 3.0f;
            const sead::Matrix34f mtx(sead::Matrix33f::ident, pos);
            const sead::Vector3f scale(mScale, mScale, mScale);
            access.setThisActorAsChild(mOwner, false);
            access.setProperties(mtx, nullptr, nullptr, &scale, false, 3, -1);
        } else {
            access.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }
}

// NON_MATCHING: pure codegen difference. The invalid transceiver ID is copied from a global whose
// offset in the data segment differs because the original shares the translation unit with another
// static that has not been decompiled; the values, conditions and calls are otherwise identical.
void SiteBossChildActors::calcChildDeviceSpawn(f32 delta) {
    for (u32 i = 0; i < cNumChildDevices; ++i) {
        if (!mChildDeviceLinks[i].hasProc())
            mChildDeviceTransceiverIds[i] = sInvalidTransceiverId;

        if (mAutoCreateChildDevices && i >= mChildDeviceCount)
            break;
        if (!mChildDeviceUpdateEnabled)
            break;

        updateChildDeviceCreation(i);
    }

    if (mAutoCreateChildDevices) {
        mChildDeviceSpawnTimer -= delta;
        if (mChildDeviceSpawnTimer < 0.0f) {
            mChildDeviceSpawnTimer = mChildDeviceSpawnInterval;
            for (s32 i = 0; i < cNumChildDevices; ++i) {
                if (mChildDeviceLinks[i].hasProc())
                    continue;

                auto& handle = mChildDeviceHandles[i];
                if (handle.isAllocatedOrFailed() && !handle.isProcReady())
                    continue;
                if (handle.isAllocatedOrFailed() && !handle.hasProcCreationFailed())
                    continue;

                ksys::act::InstParamPack params;
                params->add(mAttackPower, "AttackPower");
                params->add(mScaleTime, "ScaleTime");
                params->add(mRange, "Range");
                ksys::act::ActorCreator::addScale(params, mScale);
                params->add(mAtkRadiusMax, "AtkRadiusMax");
                params->add(mAtMinDamage, "AtMinDamage");
                params->add(mPosOffset, "PosOffset");
                params->add(i, "Count");
                params->add(i, "PatternID");

                const char* name = mChildDeviceActorName.cstr();
                mChildDeviceUpdateEnabled = true;
                act::requestCreateActorOrCheckReady(
                    name, &handle, &params,
                    ksys::act::ActorHeapUtil::instance()->getBaseProcHeap());
            }
        }
    }

    for (s32 i = 0; i < cNumChildDevices; ++i) {
        auto& payload = mAfterImagePayloads[i];
        if (payload.mOwnerActor == nullptr)
            continue;

        payload.mOwnerActor->sendMessageMaybe(mChildDeviceTransceiverIds[i],
                                              ksys::MessageType(0x0800004d), &payload, true);
        payload.mOwnerActor = nullptr;
    }
}

void SiteBossChildActors::sleepChildDevice(s32 index) {
    auto& link = mChildDeviceLinks[index];
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
}

void SiteBossChildActors::deleteLaterChildDevice(s32 index) {
    auto& link = mChildDeviceLinks[index];
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&link, &access);
    access.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

void SiteBossChildActors::sleepChildLinks() {
    for (s32 i = 0; i < cNumArrowLinks; ++i)
        sleepLinkedActorIfCalc(mNormalArrowLinks[i]);
    sleepLinkedActorIfCalc(mPierceBulletLink);
    for (s32 i = 0; i < cNumArrowRainChildren; ++i)
        sleepLinkedActorIfCalc(mArrowRainChildLinks[i]);
    for (s32 i = 0; i < cNumArrowLinks; ++i)
        sleepLinkedActorIfCalc(mReflectArrowLinks[i]);
}

void SiteBossChildActors::deleteChildDevices() {
    for (s32 i = 0; i < cNumChildDevices; ++i) {
        auto& handle = mChildDeviceHandles[i];
        if (handle.isAllocatedOrFailed())
            handle.deleteProc();
    }

    mAutoCreateChildDevices = false;

    for (s32 i = 0; i < cNumChildDevices; ++i)
        deleteLaterLinkedActor(mChildDeviceLinks[i]);
}

void SiteBossChildActors::deleteLaterAllChildDevices(s32 count) {
    mChildDeviceCount = count;

    for (s32 i = 0; i < cNumChildDevices; ++i)
        deleteLaterLinkedActor(mChildDeviceLinks[i]);
}

}  // namespace uking
