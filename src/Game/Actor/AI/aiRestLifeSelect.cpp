#include "Game/Actor/AI/aiRestLifeSelect.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

RestLifeSelect::RestLifeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RestLifeSelect::~RestLifeSelect() = default;

bool RestLifeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

s32 RestLifeSelect::getLifeValue() const {
    s32* life = getActor()->getLife();
    return life ? *life : 1;
}

bool RestLifeSelect::isNearDeath(f32 life) const {
    const f32 max_life = static_cast<f32>(getActor()->getMaxLife());
    const f32 life_ratio = *mLifeRatio_s;
    return max_life * life_ratio > life || (life <= 0.0f && life_ratio < 0.0f);
}

void RestLifeSelect::changeToHealthyOrNearDeath(ksys::act::ai::InlineParamPack* params) {
    if (isNearDeath(static_cast<f32>(getLifeValue()))) {
        if (!isCurrentChild("瀕死"))
            changeChild("瀕死", params);
    } else {
        if (!isCurrentChild("元気"))
            changeChild("元気", params);
    }
}

void RestLifeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!*mIsEnter_s && *mIsTrgOnly_s && isNearDeath(static_cast<f32>(getLifeValue()))) {
        changeChild("元気", params);
    } else {
        changeToHealthyOrNearDeath(params);
    }

    mIsTriggered = false;
    mPrevLife = getLifeValue();
}

// NON_MATCHING: clang reloads the child's vtable pointer after the isFinished/isFailed
// branch instead of before it, which moves one instruction (the function is 4 bytes larger).
void RestLifeSelect::calc_() {
    if (*mIsTrgOnly_s) {
        const s32 life = getLifeValue();
        if (!isNearDeath(static_cast<f32>(mPrevLife))) {
            if (isNearDeath(static_cast<f32>(getLifeValue())))
                mIsTriggered = true;
        }
        mPrevLife = life;
    }

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else if (child->isChangeable() && !*mIsEnter_s && (!*mIsTrgOnly_s || mIsTriggered)) {
        changeToHealthyOrNearDeath(nullptr);
    }
}

void RestLifeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RestLifeSelect::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mIsTrgOnly_s, "IsTrgOnly");
    getStaticParam(&mIsEnter_s, "IsEnter");
}

}  // namespace uking::ai
