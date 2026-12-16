#include "Game/Actor/AI/aiGanonBeastMoveSelect.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GanonBeastMoveSelect::GanonBeastMoveSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBeastMoveSelect::~GanonBeastMoveSelect() = default;

bool GanonBeastMoveSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonBeastMoveSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isMoveEnabled())
        changeChild("移動");
    else
        changeChild("待機");
}

void GanonBeastMoveSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動") && !*mIsMoveFinishEnd_s)
            changeChild("待機");
        else
            setFinished();
        return;
    }

    child->isChangeable();
}

void GanonBeastMoveSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonBeastMoveSelect::loadParams_() {
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mIsMoveFinishEnd_s, "IsMoveFinishEnd");
    getStaticParam(&mCentralPoint_s, "CentralPoint");
    getStaticParam(&mFrontOffset_s, "FrontOffset");
    getStaticParam(&mWallDist_s, "WallDist");
}

}  // namespace uking::ai
