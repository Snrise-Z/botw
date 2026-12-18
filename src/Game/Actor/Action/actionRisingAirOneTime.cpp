#include "Game/Actor/Action/actionRisingAirOneTime.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

RisingAirOneTime::RisingAirOneTime(const InitArg& arg)
    : AscendingCurrent(arg), mTimer(mActor, 0.0f, 0.0f) {}

RisingAirOneTime::~RisingAirOneTime() = default;

bool RisingAirOneTime::init_(sead::Heap* heap) {
    return AscendingCurrent::init_(heap);
}

void RisingAirOneTime::enter_(ksys::act::ai::InlineParamPack* params) {
    AscendingCurrent::enter_(params);
    mTimer.reset(-1.0f, 0.0f);
    mActor->setFlag(ksys::act::Actor::ActorFlag::IsInAir, true);
}

void RisingAirOneTime::leave_() {
    AscendingCurrent::leave_();
}

void RisingAirOneTime::loadParams_() {
    AscendingCurrent::loadParams_();
    getStaticParam(&mLostCounter_s, "LostCounter");
}

// NON_MATCHING: codegen only; the epsilon comparison is emitted with a different but equivalent
// floating-point branch condition.
void RisingAirOneTime::calc_() {
    AscendingCurrent::calc_();

    if (mTimer.getValue() <= sead::Mathf::epsilon()) {
        bool is_super_jumping;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            act::PlayerInfo::getPlayerMaybe(&accessor);
            is_super_jumping = act::PlayerBase::isSuperJumping(accessor);
        }

        if (is_super_jumping) {
            bool is_in_air;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                act::PlayerInfo::getPlayerMaybe(&accessor);
                is_in_air = act::PlayerBase::isInAirMaybe(accessor);
            }

            if (is_in_air)
                mTimer.reset(*mLostCounter_s);
        }
    }

    bool is_super_jumping;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        is_super_jumping = act::PlayerBase::isSuperJumping(accessor);
    }

    if (!is_super_jumping) {
        if (mTimer.getValue() > sead::Mathf::epsilon()) {
            mTimer.update();
            if (mTimer.getValue() <= sead::Mathf::epsilon())
                setFinished();
        }
    }
}

}  // namespace uking::action
