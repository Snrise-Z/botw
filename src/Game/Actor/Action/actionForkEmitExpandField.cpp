#include "Game/Actor/Action/actionForkEmitExpandField.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

ForkEmitExpandField::ForkEmitExpandField(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkEmitExpandField::~ForkEmitExpandField() = default;

bool ForkEmitExpandField::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkEmitExpandField::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkEmitExpandField::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkEmitExpandField::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mCutGrassType_s, "CutGrassType");
    getStaticParam(&mAtTarget_s, "AtTarget");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mActorPowerScale_s, "ActorPowerScale");
    getStaticParam(&mIsUseAtCollision_s, "IsUseAtCollision");
    getStaticParam(&mPartsKey_s, "PartsKey");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getStaticParam(&mAtDirType_s, "AtDirType");
}

void ForkEmitExpandField::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the dummy proc link is fetched by calling getDummyBaseProcLink instead of being
// inlined into a direct load of the dummy link global; the call and values are identical.
ksys::act::BaseProcLink& ForkEmitExpandField::getEmitterActorLink() {
    if (auto* parts = mActor->getPartsActorList())
        return ksys::act::getActorPartsActor(parts, mPartsKey_s);

    return ksys::act::getDummyBaseProcLink();
}

void ForkEmitExpandField::emitFieldActor(const sead::Matrix34f& mtx) {
    const f32 scale = *mScale_s;
    const sead::Vector3f scale_vec(scale, scale, scale);

    auto& link = getEmitterActorLink();
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);

    uking::act::setBulletIsUseAtCollision(&accessor, *mIsUseAtCollision_s, mActor);

    s32 attack_attr = 0;
    switch (*mAttackIntensity_s) {
    case 0:
        attack_attr = 0;
        break;
    case 1:
        attack_attr = 1;
        break;
    case 2:
        attack_attr = 2;
        break;
    case 3:
        attack_attr = 4;
        break;
    default:
        attack_attr = 0;
        break;
    }
    uking::act::setBulletAttackAttr(&accessor, attack_attr, mActor);

    s32 attack_type = 0x8000;
    switch (*mAttackType_s) {
    case 0:
        attack_type = 0x2000;
        break;
    case 1:
        attack_type = 0x10;
        break;
    case 3:
        attack_type = 0x800;
        break;
    default:
        break;
    }
    uking::act::setBulletAttackType(&accessor, attack_type, mActor);

    const s32 base_power = *mAttackPower_s;
    const f32 power_scale = *mActorPowerScale_s;
    s32 atk_power = uking::act::getEnemyAtkPower(mActor);
    if (atk_power < 2)
        atk_power = 1;
    uking::act::setBulletAttackPower(
        &accessor, base_power + static_cast<s32>(power_scale * static_cast<f32>(atk_power)),
        mActor);

    uking::act::setBulletCutGrassType(&accessor, *mCutGrassType_s, mActor);
    uking::act::setBulletXLinkKey(&accessor, mXLinkKey_s, mActor);
    uking::act::setBulletAttackTarget(&accessor, *mAtTarget_s, mActor);
    uking::act::setBulletAttackDirType(&accessor, uking::act::parseAttackDirType(&mAtDirType_s),
                                       mActor);

    if (accessor.isStateSleep())
        accessor.setProperties(mtx, nullptr, nullptr, &scale_vec, false, 0, -1);
}

}  // namespace uking::action
