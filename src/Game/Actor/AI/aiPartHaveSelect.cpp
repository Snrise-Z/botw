#include "Game/Actor/AI/aiPartHaveSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

PartHaveSelect::PartHaveSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PartHaveSelect::~PartHaveSelect() = default;

bool PartHaveSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PartHaveSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    selectPartPresenceChild(params);
}

void PartHaveSelect::selectPartPresenceChild(ksys::act::ai::InlineParamPack* params) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor());
    if (!enemy) {
        setFailed();
        return;
    }

    const auto& key = mPartsKey_s;
    const auto& part = ksys::act::getActorPartsActor(enemy->getPartsActorList(), key);
    if (part.hasProc()) {
        if (!isCurrentChild("パーツ有"))
            changeChild("パーツ有", params);
    } else if (!isCurrentChild("パーツ無")) {
        changeChild("パーツ無", params);
    }
}

void PartHaveSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;
    if (child->isChangeable() && *mIsCheckEveryFrame_s)
        selectPartPresenceChild(nullptr);
}

void PartHaveSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PartHaveSelect::loadParams_() {
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getStaticParam(&mPartsKey_s, "PartsKey");
}

bool PartHaveSelect::isFailed() const {
    return ksys::act::ai::Ai::isFailed() || getCurrentChild()->isFailed();
}

bool PartHaveSelect::isFinished() const {
    return ksys::act::ai::Ai::isFinished() || getCurrentChild()->isFinished();
}

}  // namespace uking::ai
