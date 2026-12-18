#include "Game/Actor/Action/actionSiteBossShootIceSplinter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SiteBossShootIceSplinter::SplinterLinks::SplinterLinks() = default;

SiteBossShootIceSplinter::SiteBossShootIceSplinter(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossShootIceSplinter::~SiteBossShootIceSplinter() = default;

bool SiteBossShootIceSplinter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossShootIceSplinter::enter_(ksys::act::ai::InlineParamPack* params) {
    mThrowStarted = isFinishedAS(0, 0);
    mKeepChildDevices = true;
    mThrowASStarting = false;
    mSentCount = 0;
    sendMessageToSplinterSlot(*mThrowIdxOffset_s);
    ++mSentCount;
}

void SiteBossShootIceSplinter::leave_() {
    if (mKeepChildDevices)
        return;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!boss)
        return;

    for (u32 i = *mThrowIdxOffset_s; i < cNumSplinterLinks; ++i)
        boss->mChildActors.sleepChildDevice(i);
}

void SiteBossShootIceSplinter::loadParams_() {
    getStaticParam(&mThrowIdxOffset_s, "ThrowIdxOffset");
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mThrowASName_s, "ThrowASName");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void SiteBossShootIceSplinter::calc_() {
    if (mThrowStarted) {
        mThrowASStarting = false;
        if (mActor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                        &ksys::as::startASCallback1, 0, true)) {
            sendMessageToSplinterSlot(*mThrowIdxOffset_s + mSentCount);
            ++mSentCount;
        }

        if (isFinishedAS(0, 0))
            setFinished();
    } else if (isFinishedAS(0, 0)) {
        mThrowStarted = true;
        mThrowASStarting = true;
        playAS(mThrowASName_s.cstr(), true, 0, 0, -1.0f);
    }
}

// NON_MATCHING: codegen only. The target position components are kept in different registers and
// the message type temporary is placed one word lower on the stack; the values, the calls and the
// function size are identical.
void SiteBossShootIceSplinter::sendMessageToSplinterSlot(s32 index) {
    const f32 target_x = mTargetPos_d->x;
    const f32 target_y = mTargetPos_d->y;
    const f32 target_z = mTargetPos_d->z;

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!boss)
        return;

    const s32 device_index =
        static_cast<u32>(index) < SiteBossChildActors::cNumChildDevices ? index : 0;
    auto& link = boss->mChildActors.mChildDeviceLinks[device_index];
    if (!link.hasProc())
        return;

    const s32 entry_index = static_cast<u32>(index) < cNumSplinterLinks ? index : 0;
    auto& entry = mSplinterLinks.mEntries[entry_index];
    entry.mTargetPos.x = target_x;
    entry.mTargetPos.y = target_y + 1.0f;
    entry.mTargetPos.z = target_z;
    entry.mTargetActor = *mTargetActor_d;
    entry.mInitVelocity = *mInitVelocity_s;
    entry.mName.clear();

    const ksys::MessageType message_type(0x0800003A);
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), message_type, &entry, true);
}

bool SiteBossShootIceSplinter::isFinished() const {
    if (!mThrowStarted || mThrowASStarting)
        return false;

    if (mFlags.isOn(Flag::Finished))
        return true;

    return isFinishedAS(0, 0);
}

}  // namespace uking::action
