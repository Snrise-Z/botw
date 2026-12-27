#include "KingSystem/Sound/sndEquipNoise.h"

#include <random/seadGlobalRandom.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Sound/sndEquipNoiseQuiver.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::snd {

namespace {

constexpr const char* SpeedLabels[] = {"Strong", "Fast", "Fast", "Slow"};
constexpr const char* StrengthLabels[] = {"Slow", "Slow", "Fast", "Strong"};
constexpr const char* Variants[] = {"00", "01", "02"};

xlink2::UserInstanceSLink* getPlayerSLink() {
    act::ActorLinkConstDataAccess player;
    act::ActorSystem::instance()->getPlayer(&player);
    if (!player.hasProc())
        return nullptr;
    auto* effects = player.getXLink();
    return effects ? effects->mSLinkUserInstance : nullptr;
}

}  // namespace

EquipNoiseAssetCache EquipNoiseBase::sAssetCache;
f32 EquipNoiseBase::sFootstepDelayProbability = 0.1f;

void EquipNoiseAssetCache::init() {
    if (mReady)
        return;
    auto* user = getPlayerSLink();
    if (!user || !user->isInstanceParamValid())
        return;

    for (const auto strength : EquipNoiseStrength{}) {
        sead::FixedSafeString<48> key("EquipNoise_");
        key.append(strength.text());
        auto* asset = mStrengthAssets.emplaceBack();
        if (!asset->search(user, key)) {
            mStrengthAssets.clear();
            mSpeedAssets.clear();
            return;
        }
    }
    for (const auto speed : EquipNoiseSpeed{}) {
        sead::FixedSafeString<48> key("EquipNoise_");
        key.append(speed.text());
        auto* asset = mSpeedAssets.emplaceBack();
        if (!asset->search(user, key)) {
            mStrengthAssets.clear();
            mSpeedAssets.clear();
            return;
        }
    }
    mReady = true;
}

// NON_MATCHING: Clang stores the ready flag before computing its inverse for the retry flag.
void EquipNoiseBase::bind(const sead::SafeString& name) {
    mReady = bind_(name);
    mNeedsRetry = !mReady;
}

inline bool EquipNoiseBase::prepareEmission() {
    if (mNeedsRetry) {
        mReady = retryBind_();
        mNeedsRetry = false;
    }
    return mReady;
}

void EquipNoiseBase::emitFootstep(const EquipNoiseSpeed& speed) {
    if (prepareEmission())
        emitFootstep_(speed);
}

void EquipNoiseBase::emit(const EquipNoiseStrength& strength) {
    if (prepareEmission())
        emit_(strength);
}

void EquipNoiseBase::reset() {
    reset_();
    mReady = false;
    mNeedsRetry = false;
}

inline void EquipNoiseBase::nextVariant() {
    // Choose either of the other two samples, never the one just played.
    mVariant += (sead::GlobalRandom::instance()->getU32() & 1) ? 1 : -1;
    if (mVariant > 2)
        mVariant = 0;
    if (mVariant < 0)
        mVariant = 2;
}

inline f32 EquipNoiseBase::getFootstepDelay(const EquipNoiseSpeed& speed) {
    if (sead::GlobalRandom::instance()->getF32() < sFootstepDelayProbability) {
        switch (speed.value()) {
        case EquipNoiseSpeed::Dash:
            return 4.5f;
        case EquipNoiseSpeed::Fast:
            return 5.5f;
        case EquipNoiseSpeed::MdlSpd:
            return 7.0f;
        case EquipNoiseSpeed::Slow:
            return 9.0f;
        }
    }
    return 0.0f;
}

EquipNoise::EquipNoise() {
    sAssetCache.ensureReady();
}

bool EquipNoise::bind_(const sead::SafeString& name) {
    mName = name;
    mIsSpecialHead = mName.startsWith("Head_Special");
    return searchAsset(name);
}

bool EquipNoise::searchAsset(const sead::SafeString& name) {
    auto* user = getPlayerSLink();
    if (!user || !user->isInstanceParamValid())
        return false;

    sead::FixedSafeString<48> key("EquipNoise_");
    key.append(name);
    return user->searchAsset(&mLocator, key.cstr());
}

bool EquipNoise::retryBind_() {
    return searchAsset(mName);
}

void EquipNoise::emitFootstep_(const EquipNoiseSpeed& speed) {
    sead::FixedSafeString<48> name;
    makeSoundName(&name, speed);
    const auto* modifier = sAssetCache.get(speed);
    queueNoise(modifier, name, getFootstepDelay(speed));
}

// NON_MATCHING: Clang swaps the variant and random step registers and schedules the equipment
// name and format string loads differently on the ordinary equipment path.
void EquipNoise::makeSoundName(sead::BufferedSafeString* out, const EquipNoiseSpeed& speed) {
    nextVariant();
    if (mIsSpecialHead) {
        static constexpr const char* moving[] = {"01", "02", "03"};
        const auto* variants = speed == EquipNoiseSpeed::Slow ? Variants : moving;
        out->format("Skn_Pl_%s_%s", mName.cstr(), variants[mVariant]);
    } else {
        out->format("Skn_Pl_%s_%s%s", mName.cstr(), SpeedLabels[speed.getRelativeIndex()],
                    Variants[mVariant]);
    }
}

void EquipNoise::emit_(const EquipNoiseStrength& strength) {
    if (mIsSpecialHead && strength == EquipNoiseStrength::Minimum)
        return;

    sead::FixedSafeString<48> name;
    makeSoundName(&name, strength);
    queueNoise(sAssetCache.get(strength), name, 0.0f);
}

// NON_MATCHING: Clang swaps the variant and random step registers and schedules the equipment
// name and format string loads differently on the ordinary equipment path.
void EquipNoise::makeSoundName(sead::BufferedSafeString* out, const EquipNoiseStrength& strength) {
    nextVariant();
    if (mIsSpecialHead) {
        static constexpr const char* weak[] = {"02", "03", "04"};
        static constexpr const char* middle[] = {"01", "03", "06"};
        static constexpr const char* strong[] = {"04", "05", "06"};
        const auto* variants = strong;
        if (strength == EquipNoiseStrength::Weak)
            variants = weak;
        else if (strength == EquipNoiseStrength::Middle)
            variants = middle;
        out->format("Skn_Pl_%s_%s", mName.cstr(), variants[mVariant]);
    } else {
        out->format("Skn_Pl_%s_%s%s", mName.cstr(), StrengthLabels[strength.getRelativeIndex()],
                    Variants[mVariant]);
    }
}

void EquipNoise::reset_() {
    mIsSpecialHead = false;
}

EquipNoiseQuiver::EquipNoiseQuiver() {
    sAssetCache.ensureReady();
}

EquipNoiseQuiver::~EquipNoiseQuiver() = default;

// NON_MATCHING: Clang schedules the string setup differently. The original uses a saturating
// enum iterator for the same three indices ("0", "1to4", "Over5").
bool EquipNoiseQuiver::bind_(const sead::SafeString& name) {
    if (mReady)
        return true;
    auto* user = getPlayerSLink();
    if (!user || !user->isInstanceParamValid())
        return false;

    sead::FixedSafeString<48> key;
    for (s32 i = 0; i < NumArrowCountRanges; ++i) {
        key = "EquipNoise_BaseEquip_Quiver_";
        key.append(getArrowCountName(i));
        auto* asset = mAssets.emplaceBack();
        if (!asset->search(user, key)) {
            mAssets.clear();
            return false;
        }
    }
    return true;
}

bool EquipNoiseQuiver::retryBind_() {
    return bind_("");
}

// NON_MATCHING: Clang swaps the registers holding the variant index and the random step.
void EquipNoiseQuiver::emitFootstep_(const EquipNoiseSpeed& speed) {
    sead::FixedSafeString<48> name;
    nextVariant();
    name.format("Skn_Pl_BaseEquip_Quiver_%s_%s%s", getArrowCountName(mArrowCountRange),
                SpeedLabels[speed.getRelativeIndex()], Variants[mVariant]);
    const auto* modifier = sAssetCache.get(speed);
    queueNoise(modifier, name, getFootstepDelay(speed));
}

// NON_MATCHING: Clang swaps the registers holding the variant index and the random step.
void EquipNoiseQuiver::emit_(const EquipNoiseStrength& strength) {
    sead::FixedSafeString<48> name;
    nextVariant();
    name.format("Skn_Pl_BaseEquip_Quiver_%s_%s%s", getArrowCountName(mArrowCountRange),
                StrengthLabels[strength.getRelativeIndex()], Variants[mVariant]);
    queueNoise(sAssetCache.get(strength), name, 0.0f);
}

void EquipNoiseQuiver::reset_() {
    mAssets.clear();
}

void EquipNoiseQuiver::setArrowCount(s32 count) {
    mArrowCountRange = count > 4 ? 2 : count > 0 ? 1 : 0;
}

}  // namespace ksys::snd
