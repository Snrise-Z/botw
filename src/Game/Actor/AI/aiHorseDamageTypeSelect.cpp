#include "Game/Actor/AI/aiHorseDamageTypeSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

HorseDamageTypeSelect::HorseDamageTypeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseDamageTypeSelect::~HorseDamageTypeSelect() = default;

bool HorseDamageTypeSelect::isFailed() const {
    auto* child = getCurrentChild();
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!child)
        return false;
    return child->isFailed();
}

bool HorseDamageTypeSelect::isFinished() const {
    auto* child = getCurrentChild();
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!child)
        return false;
    return child->isFinished();
}

bool HorseDamageTypeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseDamageTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor->getDamageMgr()->getDamageType() == 0) {
        changeChild("継続ダメージ");
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return;
    }

    changeChild("その他");
}

void HorseDamageTypeSelect::calc_() {
    if (getCurrentChild()->isFinished()) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isFailed())
        setFailed();
}

void HorseDamageTypeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseDamageTypeSelect::loadParams_() {}

}  // namespace uking::ai
