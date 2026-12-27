#include "Game/Actor/Damage/actEnemyDamageStatus.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/World/worldManager.h"

namespace uking::act {

namespace {
constexpr f32 GrudgeContactDuration = 60.0f;
constexpr u16 WaterStatusMask = 0x780;
}  // namespace

void EnemyDamageStatus::reset() {
    mIgnoreColdWeather = false;
    mStatusFlags.makeAllZero();
}

void EnemyDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool EnemyDamageStatus::receiveMessage(const ksys::Message& message) {
    return mReceiver.receive(message);
}

void EnemyDamageStatus::setChemicalImmune(bool immune) {
    if (auto* chemical = mOwner->getChemicalStuff()) {
        if (immune)
            chemical->reset();
        chemical->setElementActiveMaybe(immune);
        chemical->setImmune(immune);
        chemical->setElementEnergyDisabled(immune);
        chemical->setDisabled(immune);
    }
}

inline bool EnemyDamageStatus::canStartFire() const {
    const auto* param = getDamageParam();
    return param && (param->mIsDeadBurnout.ref() || param->mIsMetamorBurnout.ref());
}

inline bool EnemyDamageStatus::canStartFreeze() const {
    const auto* param = getDamageParam();
    return param && (param->mIsDeadIce.ref() || param->mIsMetamorIce.ref());
}

inline bool EnemyDamageStatus::canStartElectric() const {
    const auto* param = getDamageParam();
    return param && (param->mIsDeadElectric.ref() || param->mIsMetamorElectric.ref());
}

inline void EnemyDamageStatus::applyFireStatus() {
    if (!canStartFire())
        return;
    DamageRequest request;
    request.status = Fire;
    request.damage = mOwner->getMaxHp();
    if (const auto* param = getDamageParam(); param && param->mIsMetamorBurnout.ref())
        request.causeFlags = 0x20;
    requestDamage(request);
    mStatusFlags.setBit(Fire);
}

inline void EnemyDamageStatus::applyFreezeStatus() {
    if (!canStartFreeze())
        return;
    DamageRequest request;
    request.status = Freeze;
    request.damage = mOwner->getMaxHp();
    if (const auto* param = getDamageParam(); param && param->mIsMetamorIce.ref())
        request.causeFlags = 0x20;
    requestDamage(request);
    mStatusFlags.setBit(Freeze);
}

void EnemyDamageStatus::applyElectricStatusFromChemical() {
    auto* owner = mOwner;
    if (!canStartElectric())
        return;
    if (auto* chemical = owner->getChemicalStuff())
        chemical->updateEnergyDensity(chemical->getDischargeEnergy(), 1.0f, 1.0f);
    DamageRequest request;
    request.status = Electric;
    request.damage = mOwner->getMaxHp();
    if (const auto* param = getDamageParam(); param && param->mIsMetamorElectric.ref())
        request.causeFlags = 0x20;
    requestDamage(request);
    mStatusFlags.setBit(Electric);
}

inline bool EnemyDamageStatus::canStartColdWater() const {
    const auto* param = getDamageParam();
    return param && param->mColdWaterFrozenTime.ref() >= 0;
}

inline bool EnemyDamageStatus::canStartHotWater() const {
    const auto* param = getDamageParam();
    return param && param->mHotWaterBoiledTime.ref() >= 0;
}

inline bool EnemyDamageStatus::canStartHeavySnow() const {
    const auto* param = getDamageParam();
    return param && param->mHeavySnowColdTime.ref() >= 0;
}

inline void EnemyDamageStatus::startColdWaterStatus() {
    if (!canStartColdWater())
        return;
    const auto* param = getDamageParam();
    mWaterTimer = param ? param->mColdWaterFrozenTime.ref() : -1;
    mStatusFlags.setBit(ColdWater);
}

inline void EnemyDamageStatus::startHotWaterStatus() {
    if (!canStartHotWater())
        return;
    const auto* param = getDamageParam();
    mWaterTimer = param ? param->mHotWaterBoiledTime.ref() : -1;
    mStatusFlags.setBit(HotWater);
}

inline void EnemyDamageStatus::startHeavySnowStatus() {
    if (!canStartHeavySnow())
        return;
    const auto* param = getDamageParam();
    mHeavySnowTimer = param ? param->mHeavySnowColdTime.ref() : -1;
    mStatusFlags.setBit(HeavySnow);
}

inline bool EnemyDamageStatus::isInDeepLava(ksys::act::Actor* owner) const {
    const auto* param = getDamageParam();
    if (!param || !(param->mLavaDeepDepth.ref() >= 0.0f))
        return false;
    const f32 depth =
        owner->getInWater() ? owner->getWaterSurfaceY() - owner->getMtx()(1, 3) : 0.0f;
    return depth >= param->mLavaDeepDepth.ref();
}

inline void EnemyDamageStatus::requestDeepLavaDamage() {
    if (!mOwner->getDamageMgr())
        return;
    DamageRequest request;
    request.status = Lava;
    const auto* param = getDamageParam();
    request.damage = param ? param->mLavaDeepDamage.ref() : 0;
    request.causeFlags = 4;
    requestDamage(request);
}

// NON_MATCHING: The material index stays in a register instead of going through a stack
// temporary, and the two loads for the depth calculation are scheduled in reverse order.
void EnemyDamageStatus::startLavaStatus() {
    const auto* param = getDamageParam();
    mWaterTimer = param ? param->mLavaDamageInterval.ref() : 0;
    mStatusFlags.setBit(Lava);

    auto* owner = mOwner;
    if (owner->getInWater() && owner->getMaterial() == s32(ksys::phys::Material::Lava) &&
        isInDeepLava(owner)) {
        requestDeepLavaDamage();
    } else if (mWaterTimer >= 0.0f) {
        mWaterTimer = 3.0f;
    }
}

inline void EnemyDamageStatus::startCurseStatus() {
    const auto* interval = getDamageParam();
    mCurseDamageTimer = interval ? interval->mCurseInterval.ref() : 0;
    mStatusFlags.setBit(Curse);
    if (const auto* param = getDamageParam(); param && param->mCurseDamage.ref() > 0) {
        DamageRequest request;
        request.status = Curse;
        request.damage = param->mCurseDamage.ref();
        requestDamage(request);
    }
}

void EnemyDamageStatus::startStatus(s32 status) {
    switch (status) {
    case HeavySnow:
        if (canStartHeavySnow())
            startHeavySnowStatus();
        break;
    case Fire:
        if (canStartFire())
            applyFireStatus();
        break;
    case Freeze:
        if (canStartFreeze())
            applyFreezeStatus();
        break;
    case Electric:
        if (canStartElectric())
            applyElectricStatusFromChemical();
        break;
    case ColdWater:
        if (canStartColdWater())
            startColdWaterStatus();
        break;
    case HotWater:
        if (canStartHotWater())
            startHotWaterStatus();
        break;
    case Lava:
        if (const auto* param = getDamageParam(); param && param->mLavaAffect.ref())
            startLavaStatus();
        break;
    case Curse:
        if (const auto* param = getDamageParam(); param && param->mCurseAffect.ref())
            startCurseStatus();
        break;
    }
}

void EnemyDamageStatus::endStatus(s32 status) {
    mStatusFlags.resetBit(status);
}

// NON_MATCHING: The original spills the material index and compares the same value with Lava
// again on the already-active path. The two loads for the depth calculation are reordered.
void EnemyDamageStatus::updateWaterEnvironmentStatus() {
    if (!mOwner->getInWater() && mStatusFlags.isOff(WaterStatusMask))
        return;

    if (isInWaterIce(mOwner)) {
        if (canStartColdWater() && !isStatusActive(ColdWater)) {
            endEnvironmentStatuses();
            startColdWaterStatus();
        }
    } else if (isInWaterHot(mOwner)) {
        if (canStartHotWater() && !isStatusActive(HotWater)) {
            endEnvironmentStatuses();
            startHotWaterStatus();
        }
    } else {
        const auto* param = getDamageParam();
        auto* owner = mOwner;
        if (!param || !param->mLavaAffect.ref() || !owner->getInWater() ||
            owner->getMaterial() != s32(ksys::phys::Material::Lava)) {
            endEnvironmentStatuses();
        } else if (!isStatusActive(Lava)) {
            endEnvironmentStatuses();
            startLavaStatus();
        } else if (isInDeepLava(owner)) {
            requestDeepLavaDamage();
        }
    }
}

void EnemyDamageStatus::updateWaterEnvironmentStatusTimer() {
    if (mStatusFlags.isOff(WaterStatusMask) || mWaterTimer < 0.0f)
        return;
    ksys::Timer::update(&mWaterTimer, -1.0f);
    if (!(mWaterTimer <= 0.0f))
        return;

    if (isStatusActive(ColdWater)) {
        applyFreezeStatus();
    } else if (isStatusActive(HotWater)) {
        DamageRequest request;
        request.status = HotWater;
        request.damage = mOwner->getMaxHp();
        request.causeFlags = 0x20;
        requestDamage(request);
    } else if (isStatusActive(Lava)) {
        if (const auto* param = getDamageParam(); param && param->mLavaDamage.ref() > 0) {
            DamageRequest request;
            request.status = Lava;
            request.damage = param->mLavaDamage.ref();
            request.causeFlags = 1;
            requestDamage(request);
        }
        const auto* interval = getDamageParam();
        mWaterTimer = interval ? interval->mLavaDamageInterval.ref() : 0;
    }
}

bool EnemyDamageStatus::isTouchingGrudge() const {
    auto* owner = mOwner;
    if (owner->getInWater() && owner->getMaterial() == s32(ksys::phys::Material::Grudge))
        return true;
    if (auto* controller = owner->getCharacterController()) {
        if (auto* contacts = controller->getContactPointInfo()) {
            for (const auto* point : *contacts) {
                if (point->material_mask_b.getMaterial() == ksys::phys::Material::Grudge)
                    return true;
            }
        }
    }
    return mReceiver.mReceived && (mReceiver.mValue == 0 || mReceiver.mValue == 1);
}

void EnemyDamageStatus::updateGrudgeContactStatus() {
    if (isTouchingGrudge()) {
        const auto* param = getDamageParam();
        if (param && param->mCurseAffect.ref() && !isStatusActive(Curse)) {
            endCurseStatus();
            startCurseStatus();
        }
        mGrudgeContactTimer = GrudgeContactDuration;
    } else if (mGrudgeContactTimer > 0.0f) {
        ksys::Timer::update(&mGrudgeContactTimer, -1.0f);
    } else {
        endCurseStatus();
    }

    MessageReceiverLink& receiver = mReceiver;
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

void EnemyDamageStatus::updateGrudgeStatusTimer() {
    if (!isStatusActive(Curse) || mCurseDamageTimer < 0.0f ||
        mGrudgeContactTimer < GrudgeContactDuration)
        return;
    ksys::Timer::update(&mCurseDamageTimer, -1.0f);
    if (mCurseDamageTimer < 0.0f && isStatusActive(Curse)) {
        if (const auto* param = getDamageParam();
            param && param->mCurseContinuousDamage.ref() > 0) {
            DamageRequest request;
            request.status = Curse;
            request.damage = param->mCurseContinuousDamage.ref();
            request.causeFlags = 1;
            requestDamage(request);
        }
        const auto* interval = getDamageParam();
        mCurseDamageTimer = interval ? interval->mCurseInterval.ref() : 0;
    }
}

void EnemyDamageStatus::updateWeatherStatus() {
    auto* world = ksys::world::Manager::instance();
    auto* weather_mgr = world ? world->getWeatherMgr() : nullptr;
    if (weather_mgr) {
        const auto weather = weather_mgr->getWeather();
        if (u32(weather) < ksys::world::NumWeatherTypes &&
            (weather == ksys::world::WeatherType::HeavySnow ||
             u8(world->getTempExtreme()) == u8(ksys::world::Manager::TemperatureExtreme::Cold)) &&
            !mIgnoreColdWeather) {
            auto* chemical = mOwner->getChemicalStuff();
            if (!chemical || (chemical->mElementState != ksys::act::ElementState::Burning &&
                              !(chemical->mStatusFlags & 4))) {
                if (!isStatusActive(HeavySnow) && canStartHeavySnow())
                    startHeavySnowStatus();
                return;
            }
        }
    }
    if (isStatusActive(HeavySnow))
        endStatus(HeavySnow);
}

void EnemyDamageStatus::updateWeatherStatusTimer() {
    if (!isStatusActive(HeavySnow) || mHeavySnowTimer < 0.0f)
        return;
    ksys::Timer::update(&mHeavySnowTimer, -1.0f);
    if (mHeavySnowTimer <= 0.0f)
        applyFreezeStatus();
}

}  // namespace uking::act
