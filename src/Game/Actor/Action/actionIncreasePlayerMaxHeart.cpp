#include "Game/Actor/Action/actionIncreasePlayerMaxHeart.h"

#include "Game/Actor/Player/actIPlayer.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

IncreasePlayerMaxHeart::IncreasePlayerMaxHeart(const InitArg& arg) : ksys::act::ai::Action(arg) {}

IncreasePlayerMaxHeart::~IncreasePlayerMaxHeart() = default;

bool IncreasePlayerMaxHeart::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void IncreasePlayerMaxHeart::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = State::ShowGauge;

    if (!act::PlayerInfo::instance()) {
        setFailed();
        return;
    }

    // Every unit of Value adds four quarter-hearts to the maximum.
    const s32 max_heart = act::PlayerInfo::instance()->getMaxHeartValue() + *mValue_d * 4;
    act::PlayerInfo::instance()->setMaxHeartValue(max_heart);

    const s32 life = act::PlayerInfo::instance()->getLifeFromPlayerActor();

    if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
        if (auto* iplayer = player->getIPlayer())
            iplayer->updateArmorEffects();
    }

    if (*mValue_d >= 1) {
        act::PlayerInfo::instance()->setLifeForPlayerActor(
            act::PlayerInfo::instance()->getMaxLifeFromPlayerActor());
    } else if (act::PlayerInfo::instance()->getLifeFromPlayerActor() > life) {
        act::PlayerInfo::instance()->setLifeForPlayerActor(life);
    }

    ui::resetHeartGaugeState();
    if (*mIsMoveCenter_d)
        ui::setHeartGaugeMoveCenter();

    ui::updateLifeAndMaxLife(act::PlayerInfo::instance()->getLifeFromPlayerActor(),
                             act::PlayerInfo::instance()->getMaxLifeFromPlayerActor());
}

void IncreasePlayerMaxHeart::leave_() {
    ksys::act::ai::Action::leave_();
}

void IncreasePlayerMaxHeart::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

void IncreasePlayerMaxHeart::calc_() {
    if (isFinished() || isFailed())
        return;

    switch (mState) {
    case State::ShowGauge:
        ui::setHeartGaugeDisplayed(true);
        mState = State::PlayDemo;
        break;
    case State::PlayDemo:
        ui::startHeartGaugeLifeUpDemo();
        mState = State::WaitForDemo;
        break;
    case State::WaitForDemo:
        if (!ui::isHeartGaugeDemoPlaying()) {
            setFinished();
            mState = State::Done;
        }
        break;
    case State::Done:
        break;
    default:
        setFailed();
        break;
    }
}

}  // namespace uking::action
