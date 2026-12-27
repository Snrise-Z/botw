#include "Game/Actor/AI/aiGuardianMiniRoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

GuardianMiniRoot::GuardianMiniRoot(const InitArg& arg) : EnemyRoot(arg) {}

GuardianMiniRoot::~GuardianMiniRoot() = default;

void* GuardianMiniRoot::MessageSender::getUserData() {
    return &mPayload;
}

bool GuardianMiniRoot::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void GuardianMiniRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void GuardianMiniRoot::updateSearchShaderAS() {
    auto* as = mActor->getASList();
    if (!as)
        return;

    if (auto* life = mActor->getLife(); life && *life <= 0) {
        as->resetSequence(0, 1, true);
        return;
    }

    const auto name = as->getCurrentASName(0, 1);
    if (name == "RestartShader")
        return;

    const auto has_target = [this] {
        auto* target = getEnemyTargetLink(mActor);
        return target && target->hasProc();
    };
    if (as->isASFinished(0, 1) || name == "DemoFindShader") {
        if (has_target()) {
            f32 frame = 0.0f;
            if (name == "DemoFindShader")
                frame = as->getSequenceValue(0, 1, ksys::as::getSlotFrame, 0);
            as->playAS("WaitBattleShader", 0, 0, 1, 1);
            as->invokeSequenceFunction(0, 1, &ksys::as::Sequence::resetFrame, frame);
        } else {
            as->playAS("WaitShader", 0, 0, 1, 1);
        }
    } else if (name == "WaitBattleShader") {
        if (!has_target())
            as->playAS("WaitShader", 0, 0, 1, 1);
    } else if (name == "WaitShader") {
        if (has_target())
            as->playAS("FindShader", 0, 0, 1, 1);
    } else if (name.isEmpty()) {
        as->playAS("WaitShader", 0, 0, 1, 1);
    }
}

void GuardianMiniRoot::updateDamageColorAS() {
    auto* as = mActor->getASList();
    if (!as)
        return;
    auto* damage = act::getDamageMgrDerived(mActor);
    if (!damage)
        return;

    if (auto* life = mActor->getLife(); life && *life <= 0) {
        as->resetSequence(0, 1, true);
        return;
    }

    if (as->getCurrentASName(0, 1) == "ChanceWaitShader" ||
        as->getCurrentASName(0, 1) == "RestartShader")
        return;

    switch (damage->getDamageType()) {
    case -1:
    case 1:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
        return;
    case 20: {
        auto* chemical = mActor->getChemicalStuff();
        if (!chemical || chemical->mElementState == ksys::act::ElementState::Default)
            return;
        break;
    }
    }

    as->startAnimationMaybe(-1.0f, -1.0f, "DamageColor", 0, 1, true);
}

void GuardianMiniRoot::leave_() {
    EnemyRoot::leave_();
}

void GuardianMiniRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mNeckRotRatio_s, "NeckRotRatio");
    getStaticParam(&mJustGuardNumForBreak_s, "JustGuardNumForBreak");
    getStaticParam(&mRotStopSpeed_s, "RotStopSpeed");
    getAITreeVariable(&mDamagedCount_a, "DamagedCount");
    getAITreeVariable(&mIsTransformedGuardianMini_a, "IsTransformedGuardianMini");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

}  // namespace uking::ai
