#include "Game/Actor/Player/Action/actionPlayerDamage.h"

#include <math/seadMatrix.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Event/eventDemoCall.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/Rumble.h"

namespace uking::action {

PlayerDamage::PlayerDamage(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: pure codegen. The compiler caches the address of the actor member in an extra
// callee-saved register and tests the damage reaction cases in a different order; the calls, the
// stored values and the conditions are identical.
void PlayerDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    // While the player is in the state marked by this flag the rigid body transform takes
    // precedence over the actor transform, so the basis has to be taken from the physics.
    if (static_cast<uking::act::Player*>(mActor)->mStateFlags & 0x80000) {
        sead::Matrix34f mtx;
        if (auto* controller = mActor->getCharacterController())
            controller->getRigidBodyTransform(&mtx);
        static_cast<uking::act::Player*>(mActor)->mBasis = mtx;
    }

    PlayerAction::enter_(params);

    static_cast<uking::act::Player*>(mActor)->mStateFlags |= 0x80000000;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x80;
    static_cast<uking::act::Player*>(mActor)->mPlayerFlags6.setBit(13);
    if (!static_cast<uking::act::Player*>(mActor)->stillAliveImpl())
        static_cast<uking::act::Player*>(mActor)->mPlayerFlags3 |= 0x100;
    static_cast<uking::act::Player*>(mActor)->mClimbSpeedDecRate = 0.0f;

    // The knock-back speed scales with the accumulated impulse; the damage reaction selects the
    // matching parameter set.
    f32 speed = 0.0f;
    if (auto* dmg = uking::act::getDamageMgrDerived(mActor)) {
        const s32 impulse = dmg->getImpulse();
        switch (dmg->getReactionType()) {
        case 0:
            speed = sead::Mathf::min(*mBaseInitSpeedNSword_s + impulse * *mAddSpeedNSword_s,
                                     *mDecSpeedNSword_s);
            static_cast<uking::act::Player*>(mActor)->mClimbSpeedDecRate = *mMaxSpeedNSword_s;
            break;
        case 1:
            speed = sead::Mathf::min(*mBaseInitSpeedLSword_s + impulse * *mAddSpeedLSword_s,
                                     *mDecSpeedLSword_s);
            static_cast<uking::act::Player*>(mActor)->mClimbSpeedDecRate = *mMaxSpeedLSword_s;
            break;
        case 2:
            speed = sead::Mathf::min(*mBaseInitSpeedSpear_s + impulse * *mAddSpeedSpear_s,
                                     *mDecSpeedSpear_s);
            static_cast<uking::act::Player*>(mActor)->mClimbSpeedDecRate = *mMaxSpeedSpear_s;
            break;
        default:
            speed = sead::Mathf::min(*mBaseInitSpeedOther_s + impulse * *mAddSpeedOther_s,
                                     *mDecSpeedOther_s);
            static_cast<uking::act::Player*>(mActor)->mClimbSpeedDecRate = *mMaxSpeedOther_s;
            break;
        }
    }

    static_cast<uking::act::Player*>(mActor)->mWaterFallClimbSpeedInit = speed;
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = speed;
        player->mWaterFallClimbSpeed.prev_value = speed;
    }

    static_cast<uking::act::Player*>(mActor)->updateDamageDirectionASKey();
    static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DamageS", true, -1.0f);
    ksys::Rumble::instance()->start(0, 1);
}

void PlayerDamage::leave_() {
    {
        auto* player = static_cast<uking::act::Player*>(mActor);
        player->mWaterFallClimbSpeed.value = 0.0f;
        player->mWaterFallClimbSpeed.prev_value = 0.0f;
    }
}

void PlayerDamage::loadParams_() {
    getStaticParam(&mBaseInitSpeedNSword_s, "BaseInitSpeedNSword");
    getStaticParam(&mBaseInitSpeedLSword_s, "BaseInitSpeedLSword");
    getStaticParam(&mBaseInitSpeedSpear_s, "BaseInitSpeedSpear");
    getStaticParam(&mBaseInitSpeedOther_s, "BaseInitSpeedOther");
    getStaticParam(&mAddSpeedNSword_s, "AddSpeedNSword");
    getStaticParam(&mAddSpeedLSword_s, "AddSpeedLSword");
    getStaticParam(&mAddSpeedSpear_s, "AddSpeedSpear");
    getStaticParam(&mAddSpeedOther_s, "AddSpeedOther");
    getStaticParam(&mMaxSpeedNSword_s, "MaxSpeedNSword");
    getStaticParam(&mMaxSpeedLSword_s, "MaxSpeedLSword");
    getStaticParam(&mMaxSpeedSpear_s, "MaxSpeedSpear");
    getStaticParam(&mMaxSpeedOther_s, "MaxSpeedOther");
    getStaticParam(&mDecSpeedNSword_s, "DecSpeedNSword");
    getStaticParam(&mDecSpeedLSword_s, "DecSpeedLSword");
    getStaticParam(&mDecSpeedSpear_s, "DecSpeedSpear");
    getStaticParam(&mDecSpeedOther_s, "DecSpeedOther");
}

void PlayerDamage::calc_() {
    if (!static_cast<uking::act::Player*>(mActor)->stillAliveImpl())
        uking::event::callPlayerGameOverDemo(static_cast<uking::act::Player*>(mActor));

    auto* player = static_cast<uking::act::Player*>(mActor);
    const f32 zero = 0.0f;
    player->mWaterFallClimbSpeed.chase(zero, player->mClimbSpeedDecRate);
    checkASFinishedOrHoldEvent();
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerDamage::isChangeable() const {
    return mIsASHoldEvent;
}

}  // namespace uking::action
