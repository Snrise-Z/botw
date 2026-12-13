#include "Game/Actor/AI/aiDungeonRotateTagInOrder.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DungeonRotateTagInOrder::DungeonRotateTagInOrder(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool DungeonRotateTagInOrder::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTagInOrder::enter_(ksys::act::ai::InlineParamPack* params) {
    mLastBasicSig = false;

    if (getActor()->checkBasicSig())
        changeChild("回転");
    else
        changeChild("待機");
}

void DungeonRotateTagInOrder::calc_() {
    auto* actor = getActor();
    bool isRotateTurnOn;
    if (mLastBasicSig == actor->checkBasicSig()) {
        isRotateTurnOn = true;
    } else {
        mLastBasicSig = actor->checkBasicSig();
        if (*mRotateTurnOn_s)
            isRotateTurnOn = !actor->checkBasicSig();
        else
            isRotateTurnOn = false;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転"))
            changeChild("待機");
    } else if (child->isChangeable()) {
        const bool is_wait = isCurrentChild("待機");
        if (!isRotateTurnOn && is_wait)
            changeChild("回転");
    }
}

void DungeonRotateTagInOrder::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagInOrder::loadParams_() {
    getStaticParam(&mRotateTurnOn_s, "RotateTurnOn");
}

}  // namespace uking::ai
