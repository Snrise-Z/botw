#include "Game/Actor/AI/aiNPCGerudoQueenRoot.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include "Game/Actor/actGerudoQueenUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::ai {

namespace {

const sead::SafeString sHelmetFinishFlag("Gerudo_Ch_Helmet_Finish");
const sead::SafeString sIntoFrontThroneFlag("Npc_oasis003_IntoFrontThrone");
const sead::SafeString sIntoThroneFlag("Npc_oasis003_IntoThrone");

}  // namespace

NPCGerudoQueenRoot::NPCGerudoQueenRoot(const InitArg& arg) : NPCRoot(arg) {}

NPCGerudoQueenRoot::~NPCGerudoQueenRoot() {
    if (mBoneHandles) {
        for (s32 i = 0; i < 3; ++i)
            mActor->unbindBoneHandle(&mBoneHandles[i]);
        delete[] mBoneHandles;
    }
}

bool NPCGerudoQueenRoot::init_(sead::Heap* heap) {
    if (!NPCRoot::init_(heap))
        return false;

    mBoneHandles = new (heap, 8) ksys::act::BoneHandle[3];
    uking::act::initGerudoQueenBangsBoneHandles(mBoneHandles);
    mActor->boneHandleStuff(&mBoneHandles[0], false);
    mActor->boneHandleStuff(&mBoneHandles[1], false);
    mActor->boneHandleStuff(&mBoneHandles[2], false);
    uking::act::setGerudoQueenCrownAndBangsVisible(mActor->getModel(), mBoneHandles,
                                                   *mIsOnHelmet_m);
    return true;
}

void NPCGerudoQueenRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCRoot::enter_(params);
}

void NPCGerudoQueenRoot::calc_() {
    NPCRoot::calc_();

    auto* schedule = mActor->getSchedule();
    if (!schedule)
        return;

    // Once the player has earned the Gerudo helmet, the timeline the queen's schedule is on
    // decides which of the two oasis flags says that the player may enter the throne room.
    if (ksys::gdt::getBoolByKey(sHelmetFinishFlag, false)) {
        if (schedule->mTimelineName == "Action1") {
            if (schedule->mCurrentNodeName.isEmpty())
                ksys::gdt::setBoolByKey(true, sIntoFrontThroneFlag, false);
        }
        if (schedule->mTimelineName == "Action4") {
            if (!schedule->mCurrentNodeName.isEmpty()) {
                ksys::gdt::setBoolByKey(false, sIntoFrontThroneFlag, false);
                ksys::gdt::setBoolByKey(true, sIntoThroneFlag, false);
            }
        }
        const sead::SafeString& timeline = schedule->mTimelineName;
        if (!(timeline == "Action1" || timeline == "Action4" || timeline == "Action5")) {
            if (ksys::gdt::getBoolByKey(sIntoFrontThroneFlag, false))
                ksys::gdt::setBoolByKey(false, sIntoFrontThroneFlag, false);
            if (ksys::gdt::getBoolByKey(sIntoThroneFlag, false))
                ksys::gdt::setBoolByKey(false, sIntoThroneFlag, false);
        }
    }

    // Keep Talk and LockOn disabled while the AS entry that is checked by isEntryState is
    // playing, and re-apply the actor's own attention setup once it has stopped playing.
    if (mActor->getASList()->invokeSequenceCallback(1, nullptr, 0, 0, &ksys::as::isEntryState, 0,
                                                    true)) {
        ksys::act::setEnabledTalkAndLockOn(mActor, false);
        mIsTalkAndLockOnDisabled = true;
    } else if (mIsTalkAndLockOnDisabled) {
        mActor->updateTalkAndLockOnAttention();
    }

    // The sitting animations also require the attention to stay disabled when the schedule is not
    // driving a node.
    const sead::SafeString current_as_name = mActor->getASList()->getCurrentASName(0, 0);
    if (schedule->mCurrentNodeName.isEmpty()) {
        if (current_as_name == "Act_GdQueen_Sit" || current_as_name == "Act_SitChair_Wait")
            ksys::act::setEnabledTalkAndLockOn(mActor, false);
    }
}

void NPCGerudoQueenRoot::leave_() {
    ksys::gdt::setBoolByKey(false, sIntoFrontThroneFlag, false);
    ksys::gdt::setBoolByKey(false, sIntoThroneFlag, false);
    mIsTalkAndLockOnDisabled = false;
    NPCRoot::leave_();
}

void NPCGerudoQueenRoot::loadParams_() {
    NPCRoot::loadParams_();
    getMapUnitParam(&mIsOnHelmet_m, "IsOnHelmet");
}

}  // namespace uking::ai
