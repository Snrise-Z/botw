#include "Game/Actor/Damage/actCommonDamageStatus.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace uking::act {

static f32 getWaterDepth(ksys::act::Actor* actor) {
    if (!actor->getInWater())
        return 0.0f;
    const f32 actor_y = actor->getMtx()(1, 3);
    return actor->getWaterSurfaceY() - actor_y;
}

static f32 getWaterIntervalRate(ksys::act::Actor* owner, s32 deep_interval, s32 interval,
                                f32 start_depth, f32 deep_depth) {
    if (deep_interval < 0)
        return interval < 0 ? 0.0f : 1.0f;
    if (deep_interval == 0 || deep_depth <= 0.0f)
        return 1.0f;

    const f32 range = deep_depth - start_depth;
    if (range <= 0.0f)
        return static_cast<f32>(deep_interval);

    // The deep-water rate is an integer ratio. Beyond deep_depth the rate keeps increasing
    // (or decreasing) along the same line.
    const f32 depth = sead::Mathf::max(0.0f, getWaterDepth(owner) - start_depth);
    const f32 rate = static_cast<f32>(interval / deep_interval);
    return (rate - 1.0f) * (depth / range) + 1.0f;
}

f32 CommonDamageStatus::getColdWaterDamageIntervalRate() const {
    auto* owner = mOwner;
    const auto* param = getDamageParam();
    if (!param || !isInWaterIce(mOwner))
        return 0.0f;
    const auto* water = getDamageParam();
    if (!water || !(getWaterDepth(mOwner) > water->mColdWaterDamageStartDepth.ref()) ||
        isStatusActive(Freeze))
        return 0.0f;

    return getWaterIntervalRate(
        owner, param->mColdWaterDamageIntervalDeep.ref(), param->mColdWaterDamageInterval.ref(),
        param->mColdWaterDamageStartDepth.ref(), param->mColdWaterDamageDeepDepth.ref());
}

f32 CommonDamageStatus::getHotWaterHealIntervalRate() const {
    auto* owner = mOwner;
    const auto* param = getDamageParam();
    if (!param || !isInWaterHot(mOwner))
        return 0.0f;
    const auto* water = getDamageParam();
    if (!water || !(getWaterDepth(mOwner) > water->mHotWaterHealStartDepth.ref()) ||
        isStatusActive(Freeze))
        return 0.0f;

    return getWaterIntervalRate(
        owner, param->mHotWaterHealIntervalDeep.ref(), param->mHotWaterHealInterval.ref(),
        param->mHotWaterHealStartDepth.ref(), param->mHotWaterHealDeepDepth.ref());
}

// NON_MATCHING: The compiler keeps the water and lava material indices in registers instead
// of stack temporaries, and sets the mismatch result before the submaterial string loop.
bool CommonDamageStatus::hasLeftEnvironmentStatusSource() const {
    if (!isOwnerInAir())
        return false;

    if (isStatusActive(PoisonBog)) {
        if (!mOwner->getInWater() || mOwner->getMaterial() != s32(ksys::phys::Material::Water))
            return true;
        return ksys::phys::MaterialMask::getSubMaterialName(s32(ksys::phys::Material::Water),
                                                            mOwner->getSubMaterialIndex()) !=
               "Water_Poison";
    }
    if (isStatusActive(ColdWater)) {
        if (!isInWaterIce(mOwner))
            return true;
        const auto* param = getDamageParam();
        return !param || !(getWaterDepth(mOwner) > param->mColdWaterDamageStartDepth.ref());
    }
    if (isStatusActive(Lava))
        return !mOwner->getInWater() || mOwner->getMaterial() != s32(ksys::phys::Material::Lava);
    return false;
}

bool CommonDamageStatus::canStartBurn() const {
    if (isStatusTypeDisabled(Burn))
        return false;
    const auto* param = getDamageParam();
    return param && param->mBurnable.ref();
}

}  // namespace uking::act
