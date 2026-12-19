#include "Game/Actor/Action/actionSiteBossLswordThrowFireBall.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SiteBossLswordThrowFireBall::FireBallLinks::~FireBallLinks() = default;

SiteBossLswordThrowFireBall::SiteBossLswordThrowFireBall(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossLswordThrowFireBall::~SiteBossLswordThrowFireBall() = default;

bool SiteBossLswordThrowFireBall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossLswordThrowFireBall::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mThrowASName_s.cstr(), true, 0, 0, -1.0f);

    if (!mBindNodeName_s.isEmpty()) {
        for (u32 i = 0; i < SiteBossChildActors::cNumChildDevices; ++i) {
            auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
            if (!boss)
                continue;

            auto& link = boss->mChildActors.mChildDeviceLinks[i];
            if (link.hasProc())
                sendParamToChild(&link, i);
        }

        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy) {
            const sead::SafeString& name = mPartsName_d;
            auto* parts = enemy->getPartsActorList();
            if (ksys::act::getActorPartsActor(parts, name).hasProc()) {
                auto& link = ksys::act::getActorPartsActor(parts, name);
                if (link.hasProc())
                    sendParamToChild(&link, 0);
            }
        }
    }

    mHasThrownFireBalls = false;
    mFlags.reset(Flag::Changeable);
}

void SiteBossLswordThrowFireBall::leave_() {
    if (mHasThrownFireBalls)
        return;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!boss)
        return;

    for (s32 i = 0; i < SiteBossChildActors::cNumChildDevices; ++i)
        boss->mChildActors.deleteLaterChildDevice(i);
}

void SiteBossLswordThrowFireBall::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mFireBallAng_s, "FireBallAng");
    getStaticParam(&mIsThrowAll_s, "IsThrowAll");
    getStaticParam(&mThrowASName_s, "ThrowASName");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getDynamicParam(&mIsThrowChildDevice_d, "IsThrowChildDevice");
    getDynamicParam(&mPartsName_d, "PartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void SiteBossLswordThrowFireBall::calc_() {
    if (mActor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true)) {
        mHasThrownFireBalls = true;
        sendThrowFireBallMessages();
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: codegen only. The message type temporary is placed one word lower on the stack;
// the values, the calls and the function size are identical.
void SiteBossLswordThrowFireBall::sendParamToChild(ksys::act::BaseProcLink* link, s32 index) {
    if (!link)
        return;

    const s32 entry_index = static_cast<u32>(index) < cNumFireBallLinks ? index : 0;
    auto& entry = mFireBallLinks.mEntries[entry_index];
    entry.mTargetPos = sead::Vector3f::zero;
    entry.mRotOffset = sead::Vector3f::zero;
    entry.mTargetActor.reset();
    entry.mInitVelocity = 0;
    entry.mName.copy(mBindNodeName_s);

    const ksys::MessageType message_type(0x08000058);
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), message_type, &entry, true);
}

// NON_MATCHING: codegen only. The optional child link is selected with a conditional move and an
// extra null check instead of a branch, and the local offset table is materialized with a different
// register allocation; the values and the calls are identical.
void SiteBossLswordThrowFireBall::sendThrowFireBallMessages() {
    if (*mIsThrowChildDevice_d) {
        sead::Vector3f pos = *mTargetPos_d;
        // Offsets around the target at which the fire balls are thrown when all of them are
        // thrown at once.
        const sead::Vector3f offsets[] = {
            {0.0f, 0.0f, 0.0f},    {0.0f, 2.0f, 0.0f},  {0.0f, -2.0f, 0.0f},  {2.0f, 0.0f, 0.0f},
            {-2.0f, 0.0f, 0.0f},   {0.0f, 0.0f, 2.0f},  {0.0f, 0.0f, -2.0f},  {2.0f, 2.0f, 2.0f},
            {-2.0f, -2.0f, -2.0f}, {-2.0f, 2.0f, 2.0f}, {2.0f, -2.0f, -2.0f}, {-2.0f, 2.0f, -2.0f},
            {2.0f, -2.0f, 2.0f},   {0.0f, 5.0f, 0.0f},  {0.0f, -5.0f, 0.0f},  {5.0f, 0.0f, 0.0f},
            {-5.0f, 0.0f, 0.0f},   {0.0f, 0.0f, 5.0f},  {0.0f, 0.0f, -5.0f},  {1.5f, 1.5f, 0.0f},
        };

        for (u32 i = 0; i < SiteBossChildActors::cNumChildDevices; ++i) {
            const sead::Vector3f throw_pos(pos.x + offsets[i].x, pos.y + offsets[i].y,
                                           pos.z + offsets[i].z);
            auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
            ksys::act::BaseProcLink* link = nullptr;
            if (boss)
                link = &boss->mChildActors.mChildDeviceLinks[i];
            sendThrowFireBallMessage(8.0f, link, throw_pos, i);
        }
    } else {
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        ksys::act::BaseProcLink* link = nullptr;
        if (enemy) {
            auto* parts = enemy->getPartsActorList();
            if (ksys::act::getActorPartsActor(parts, mPartsName_d).hasProc())
                link = &ksys::act::getActorPartsActor(parts, mPartsName_d);
        }
        sendThrowFireBallMessage(1.0f, link, *mTargetPos_d, 20);
    }
}

// NON_MATCHING: codegen only. The message type temporary is placed one word lower on the stack;
// the values, the calls and the function size are identical.
void SiteBossLswordThrowFireBall::sendThrowFireBallMessage(f32 velocity_scale,
                                                           ksys::act::BaseProcLink* link,
                                                           const sead::Vector3f& target_pos,
                                                           s32 index) {
    if (!link)
        return;

    const s32 entry_index = static_cast<u32>(index) < cNumFireBallLinks ? index : 0;
    auto& entry = mFireBallLinks.mEntries[entry_index];
    entry.mTargetPos = target_pos;
    entry.mRotOffset = sead::Vector3f::zero;
    entry.mTargetActor = *mTargetActor_d;
    entry.mInitVelocity = *mInitVelocity_s * velocity_scale;
    entry.mName.clear();

    const ksys::MessageType message_type(0x0800003A);
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), message_type, &entry, true);
}

}  // namespace uking::action
