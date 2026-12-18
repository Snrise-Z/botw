#include "Game/Actor/Action/actionVanish.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

Vanish::Vanish(const InitArg& arg) : TimeredASPlay(arg) {}

Vanish::~Vanish() = default;

bool Vanish::init_(sead::Heap* heap) {
    return TimeredASPlay::init_(heap);
}

void Vanish::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);

    // The enemy's life gage is no longer shown once it starts vanishing.
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mLifeGageState = 1;

    if (mActor->getDropData() && *mNoDrop_s) {
        if (auto* drop_data = sead::DynamicCast<uking::act::DropData>(mActor->getDropData()))
            drop_data->mFlags.set(uking::act::DropData::Flag::SuppressDrops);
    }

    if (*mDieType_s >= 0) {
        if (auto* die_info = mActor->getDieInfo()) {
            die_info->mState = uking::ai::getDieStateFromType(*mDieType_s);
            // Die state 3 is the state that getDieStateFromType() falls back to; actors that have
            // ancient disappear effects also play them in that state.
            if (die_info->mState == 3) {
                if (auto* xlink = mActor->getXLink())
                    xlink->emitDisappearAncientEffect();
            }
        }
    }
}

void Vanish::leave_() {
    TimeredASPlay::leave_();
}

void Vanish::loadParams_() {
    TimeredASPlay::loadParams_();
    getStaticParam(&mDieType_s, "DieType");
    getStaticParam(&mNoDrop_s, "NoDrop");
}

void Vanish::calc_() {
    TimeredASPlay::calc_();
}

}  // namespace uking::action
