#include "Game/Actor/AI/aiSwarmStopTimerEscape.h"

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "Game/StasisMgrSecondaryBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

SwarmStopTimerEscape::SwarmStopTimerEscape(const InitArg& arg) : SwarmEscapeDie(arg) {}

SwarmStopTimerEscape::~SwarmStopTimerEscape() = default;

bool SwarmStopTimerEscape::init_(sead::Heap* heap) {
    return SwarmEscapeDie::init_(heap);
}

void SwarmStopTimerEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    SwarmEscapeDie::enter_(params);
    // Creation uses the swarm's DeadActorName, not the StopActorName loaded by this AI.
    act::requestCreateSwarmDeadActor(mActor, &mStopActorHandle, nullptr);
}

void SwarmStopTimerEscape::calc_() {
    SwarmEscapeDie::calc_();
    if (!mStopActorHandle.isAllocatedOrFailed())
        return;

    if (mStopActorHandle.isProcReady())
        wakeAndPlaceSwarmActorAtSwarmCenter();
    else if (mStopActorHandle.hasProcCreationFailed())
        mStopActorHandle.deleteProcIfFailed();
}

void SwarmStopTimerEscape::wakeAndPlaceSwarmActorAtSwarmCenter() {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mStopActorHandle.releaseAndWakeProc());
    if (!actor)
        return;

    if (auto* swarm = sead::DynamicCast<act::Swarm>(mActor)) {
        sead::Vector3f pos = sead::Vector3f::zero;
        sead::Matrix33f rotation = sead::Matrix33f::ident;
        for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
            if (auto* unit = swarm->mUnits[i])
                pos += unit->mLocalMtx.getTranslation();
        }
        pos *= 1.0f / swarm->mUnits.size();

        // Replace the active unit nearest the center with the actor that will receive Stasis.
        if (auto* unit = act::findNearestSwarmUnitToPos(swarm, pos)) {
            unit->release();
            unit->mLocalMtx.getTranslation(pos);
            rotation = unit->mLocalMtx;
        }
        actor->setMatrix(pos, rotation, nullptr);
    } else {
        actor->setMatrix(mActor->getMtx(), nullptr);
    }

    if (auto* root = actor->getRootAi()) {
        const sead::SafeString enable_on_sleep = "EnableStopTimerOnSleep";
        root->getAiTreeParams().setAITreeVariable(enable_on_sleep, ksys::AIDefParamType::Bool,
                                                  true);
    }

    if (auto* stasis = ksys::act::ActorSystem::instance()->getStasisMgr()) {
        constexpr s32 cStasisOnMessageType = 0x03000003;
        stasis->sendMessageToActor(actor, cStasisOnMessageType, false);
    }
}

void SwarmStopTimerEscape::leave_() {
    if (mStopActorHandle.isAllocatedOrFailed())
        mStopActorHandle.deleteProc();
    SwarmEscapeDie::leave_();
}

void SwarmStopTimerEscape::loadParams_() {
    SwarmEscapeDie::loadParams_();
    getStaticParam(&mStopActorName_s, "StopActorName");
}

}  // namespace uking::ai
