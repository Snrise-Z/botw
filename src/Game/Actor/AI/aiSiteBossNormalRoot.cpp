#include "Game/Actor/AI/aiSiteBossNormalRoot.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SiteBossNormalRoot::SiteBossNormalRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossNormalRoot::~SiteBossNormalRoot() = default;

bool SiteBossNormalRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossNormalRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* awareness = mActor->getAwareness())
        awareness->enable();

    changeChild("攻撃", nullptr);
}

void SiteBossNormalRoot::calc_() {
    if (getCurrentChild()->isFinished()) {
        changeChild("攻撃", nullptr);
        return;
    }

    if (isCurrentChild("待機")) {
        auto* awareness = mActor->getAwareness();
        if (awareness && awareness->mMaxNoticeLevel != 0)
            changeChild("攻撃", nullptr);
    }
}

bool SiteBossNormalRoot::isChangeable() const {
    if (const s32* life = mActor->getLife(); life && *life < 1)
        return true;

    const auto* child = getCurrentChild();
    return child && child->isChangeable();
}

void SiteBossNormalRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossNormalRoot::loadParams_() {}

}  // namespace uking::ai
