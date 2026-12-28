#include "Game/Actor/AI/aiGanonNormalRoot.h"

#include "Game/Actor/AI/aiIsPlayerActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"

namespace uking::ai {

GanonNormalRoot::GanonNormalRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonNormalRoot::~GanonNormalRoot() = default;

bool GanonNormalRoot::init_(sead::Heap* heap) {
    const auto request_weapon = [this](s32 slot, const char* name) {
        ksys::act::ActorCreator::instance()->requestCreateActor(
            name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mWeaponHandles[slot],
            nullptr, nullptr, 1);
    };
    request_weapon(0, "Enemy_Ganon_Lsword_Weapon");
    request_weapon(1, "Enemy_Ganon_Sword_Weapon_FL");
    request_weapon(2, "Enemy_Ganon_Sword_Weapon_MR");
    request_weapon(3, "Enemy_Ganon_Sword_Weapon_FR");
    return true;
}

void GanonNormalRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

bool GanonNormalRoot::ensureEnemyTargetFromAwareness() {
    if (auto* link = getEnemyTargetLink(mActor); link && link->hasProc())
        return true;

    auto* awareness = mActor->getAwareness();
    if (!awareness || awareness->mMaxNoticeLevel == 0)
        return false;

    IsPlayerActorFilter filter;
    auto* source = awareness->getSourcePool().getNextSource(&filter);
    if (!source || source->getNoticeLevel() == 0)
        return false;

    const auto& mtx = source->getMtx();
    sead::Vector3f home;
    mActor->getHomePos(&home);
    setEnemyTarget(mActor, &source->getTargetLink(), &mtx, nullptr);
    return true;
}

void GanonNormalRoot::calc_() {
    for (s32 slot = 2; slot < 4; ++slot) {
        if (isWeaponHolsteredMaybe(mActor, slot))
            drawWeapon(mActor, slot);
    }

    if (isCurrentChild("未発見") && ensureEnemyTargetFromAwareness()) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
            enemy->mLifeGageState = 4;
        changeChild("発見", nullptr);
    }
}

void GanonNormalRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonNormalRoot::loadParams_() {}

}  // namespace uking::ai
