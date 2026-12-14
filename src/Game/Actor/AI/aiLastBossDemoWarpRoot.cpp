#include "Game/Actor/AI/aiLastBossDemoWarpRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

LastBossDemoWarpRoot::LastBossDemoWarpRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossDemoWarpRoot::~LastBossDemoWarpRoot() = default;

bool LastBossDemoWarpRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossDemoWarpRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPreWarp();
    clearBoneControlLookAt(mActor);
}

void LastBossDemoWarpRoot::leave_() {
    restoreAfterWarp();
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
}

void LastBossDemoWarpRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ワープ前"))
            changeToWarp();
        else if (isCurrentChild("ワープ"))
            changeToPostWarp();
        else if (isCurrentChild("ワープ後")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        }
    }
}

void LastBossDemoWarpRoot::changeToPreWarp() {
    ksys::act::ai::InlineParamPack params;
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ前", &params);
}

void LastBossDemoWarpRoot::changeToWarp() {
    changeChild("ワープ");
}

void LastBossDemoWarpRoot::changeToPostWarp() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(sead::Vector3f::zero, "TargetPos", -1);
    params.addBool(false, "IsKeepDisableDraw", -1);
    params.addBool(*mIsPartsActorTgOn_s, "IsPartsActorTgOn", -1);
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ後", &params);
}

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void LastBossDemoWarpRoot::restoreAfterWarp() {
    uking::act::addTgtRigidBodiesToWorld(mActor);

    if (!*mIsPartsActorTgOn_s)
        return;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    for (auto& entry : *enemy->getPartsActorList()) {
        auto& link = entry->mLink;
        if (!link.hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.isStateCalc()) {
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(0x08000030), nullptr, true);
        }
    }
}

void LastBossDemoWarpRoot::loadParams_() {
    getStaticParam(&mIsPartsActorTgOn_s, "IsPartsActorTgOn");
}

}  // namespace uking::ai
