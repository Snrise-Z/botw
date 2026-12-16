#include "Game/Actor/AI/aiForestGiantRecognizeTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForestGiantRecognizeTarget::ForestGiantRecognizeTarget(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

ForestGiantRecognizeTarget::~ForestGiantRecognizeTarget() = default;

bool ForestGiantRecognizeTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ForestGiantRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    if (getActor()->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsAware)) {
        changeToFound();
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("気づき", &pack);
    }

    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
}

void ForestGiantRecognizeTarget::changeToFound() {
    clearBoneControlLookAt(getActor());

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("発見", &pack);
}

// NON_MATCHING: codegen only - the compiler keeps a pointer to the action's actor member in a
// callee-saved register across the accessor destructor instead of reloading it from the action;
// the branches and the computed values are identical.
void ForestGiantRecognizeTarget::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("気づき")) {
            changeToFound();
            return;
        }

        if (child->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (child->isChangeable()) {
        auto* link = getEnemyTargetLinkOrEmpty(getActor());
        if (link->hasProc()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(link, &accessor);
            if (accessor.checkFlag2(0x1a)) {
                setFinished();
                return;
            }
        }
    }

    child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");
    if (isCurrentChild("気づき"))
        setBoneControlLookAtPosWithOffset(getActor(), *getEnemyTargetPos(getActor()));
}

void ForestGiantRecognizeTarget::leave_() {
    clearBoneControlLookAt(getActor());
}

void ForestGiantRecognizeTarget::loadParams_() {}

}  // namespace uking::ai
