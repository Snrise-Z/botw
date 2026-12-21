#include "Game/Actor/Player/Action/actionPlayerDamage.h"

#include <math/seadMatrix.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Event/eventDemoCall.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/Rumble.h"

namespace uking::action {

PlayerDamage::PlayerDamage(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: pure codegen. The compiler keeps the player pointer alive instead of reloading
// the actor member for every statement, selects the minimum with the mirrored comparison and
// lays the damage reaction cases out in a different order; the calls, the stored values and the
// conditions are identical.
void PlayerDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* player = static_cast<uking::act::Player*>(mActor);

    // While the player is in the state marked by this flag the rigid body transform takes
    // precedence over the actor transform, so the basis has to be taken from the physics.
    if (player->mStateFlags & 0x80000) {
        sead::Matrix34f mtx;
        if (auto* controller = mActor->getCharacterController())
            controller->getRigidBodyTransform(&mtx);
        player->mBasis = mtx;
    }

    PlayerAction::enter_(params);

    player->mStateFlags |= 0x80000000;
    player->mPlayerFlags3 |= 0x80;
    player->mPlayerFlags6.setBit(13);
    if (!player->stillAliveImpl())
        player->mPlayerFlags3 |= 0x100;
    player->mClimbSpeedDecRate = 0.0f;

    // The knock-back speed scales with the accumulated impulse and is capped by the maximum
    // speed; the damage reaction selects the matching parameter set. The speed the player has
    // to bleed off every frame is stored for calc_.
    f32 speed = 0.0f;
    if (auto* dmg = uking::act::getDamageMgrDerived(mActor)) {
        const s32 impulse = dmg->getImpulse();
        switch (dmg->getReactionType()) {
        case 0:
            speed = sead::Mathf::min(*mBaseInitSpeedNSword_s + impulse * *mAddSpeedNSword_s,
                                     *mMaxSpeedNSword_s);
            player->mClimbSpeedDecRate = *mDecSpeedNSword_s;
            break;
        case 1:
            speed = sead::Mathf::min(*mBaseInitSpeedLSword_s + impulse * *mAddSpeedLSword_s,
                                     *mMaxSpeedLSword_s);
            player->mClimbSpeedDecRate = *mDecSpeedLSword_s;
            break;
        case 2:
            speed = sead::Mathf::min(*mBaseInitSpeedSpear_s + impulse * *mAddSpeedSpear_s,
                                     *mMaxSpeedSpear_s);
            player->mClimbSpeedDecRate = *mDecSpeedSpear_s;
            break;
        default:
            speed = sead::Mathf::min(*mBaseInitSpeedOther_s + impulse * *mAddSpeedOther_s,
                                     *mMaxSpeedOther_s);
            player->mClimbSpeedDecRate = *mDecSpeedOther_s;
            break;
        }
    }

    player->mWaterFallClimbSpeedInit = speed;
    player->mWaterFallClimbSpeed.value = speed;
    player->mWaterFallClimbSpeed.prev_value = speed;

    player->updateDamageDirectionASKey();
    player->switchToAnimSequenceMaybe("DamageS", true, -1.0f);
    ksys::Rumble::instance()->start(0, 1);
}

void PlayerDamage::leave_() {
    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;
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
