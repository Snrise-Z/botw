#include "Game/Actor/AI/aiGuardianRoot.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GuardianRoot::GuardianRoot(const InitArg& arg) : GuardianAI(arg) {}

GuardianRoot::~GuardianRoot() = default;

bool GuardianRoot::MessageReceiver::receive(const ksys::Message& message) {
    return 0;
}

bool GuardianRoot::init_(sead::Heap* heap) {
    return GuardianAI::init_(heap);
}

void GuardianRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianAI::enter_(params);
}

void GuardianRoot::changeToSoundReactionChild() {
    sead::Vector3f target_pos;
    if (!getGuardianSoundReactionTargetPos(this, &target_pos))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    // Unlike the sight reaction, the sound reaction builds the pack but does not pass it on.
    changeChild("音反応", nullptr);
    setMode(2);
    setGuardianStateBit(this, false);
}

void GuardianRoot::changeToSightReactionChild() {
    sead::Vector3f target_pos;
    if (!getGuardianTargetPos(this, &target_pos))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("視覚反応", &pack);
    setMode(4);
    setGuardianStateBit(this, false);
}

void GuardianRoot::leave_() {
    GuardianAI::leave_();
}

void GuardianRoot::loadParams_() {
    GuardianAI::loadParams_();
    getMapUnitParam(&mIsSuspended_m, "IsSuspended");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
}

}  // namespace uking::ai
