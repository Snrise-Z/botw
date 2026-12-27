#include "Game/UI/uiHeartGaugeState.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayer.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"

namespace uking::ui {

namespace {

bool shouldHideExtraLife(const HeartGaugeState& state) {
    return (state.mDispFlags & 0x0a) != 0x0a && isEventPlaying();
}

u32 adjustLifeForEvent(const HeartGaugeState& state, u32 life) {
    if (shouldHideExtraLife(state)) {
        if (auto* player = getPlayerActor(nullptr))
            life -= u32(player->getExtraLife());
    }
    return life;
}

u32 getDisplayLife(const HeartGaugeState& state) {
    if (state.mSnapshotActive)
        return u32(state.mSnapshotLife);
    return adjustLifeForEvent(state, u32(getUiLife()));
}

u32 getDisplayMaxLife(const HeartGaugeState& state) {
    if (state.mSnapshotActive)
        return u32(state.mSnapshotMaxLife);
    return adjustLifeForEvent(state, u32(getUiMaxLife()));
}

u32 getDisplayExtraLife(const HeartGaugeState& state) {
    if (state.mSnapshotActive)
        return u32(state.mSnapshotExtraLife);
    auto* player = getPlayerActor(nullptr);
    if (!player || shouldHideExtraLife(state))
        return 0;
    return u32(player->getExtraLife());
}

u32 calcExtraHeartRows(u32 max_life) {
    return u32(sead::Mathf::ceil(max_life * 0.25f)) >> 4;
}

}  // namespace

void HeartGaugeState::initAndRequestHeartHudOpen() {
    init();
    mHeartHudState = 1;
}

void HeartGaugeState::init() {
    mLife = getDisplayLife(*this);
    mMaxLife = getDisplayMaxLife(*this);
    mExtraLife = getDisplayExtraLife(*this);
    mExtraHeartRows = calcExtraHeartRows(mMaxLife);
    mState = State::Normal;
    mSubState = 7;
    mSequenceStartLife = 0;
    mFlags = 0;
    mAnimFinished = 0;
    mMoveCenterHeart = 0;
    mDispFlags = (mDispFlags & 0xf0) | 0x0a;
}

// NON_MATCHING: The compiler reads the state once and tests Normal before NotInitialized.
// The original tests NotInitialized first and reloads the state with no intervening calls.
void HeartGaugeState::update() {
    if (getDisplayMaxLife(*this) == 0)
        return;

    if (mSnapshotActive) {
        updateWithPreview();
        return;
    }

    if (mState == State::NotInitialized) {
        init();
        mFlags |= Flag_Refresh;
    } else if (mState == State::Normal) {
        updateLifeChangeFlags();
    } else {
        updateCenterHeartSequence();
    }
    updateCenterHeartGaugeDemoScreen();
    updateWolfLinkHeartGaugeState(this);
}

// NON_MATCHING: The compiler schedules the recover-loop flag selection differently and
// shares the final clearing of the preview change flag between zero and nonzero gains.
void HeartGaugeState::updateWithPreview() {
    if (mPreviewFlags & PreviewFlag_Committed)
        return;
    mFlags = 0;
    if (mPreviewFlags & PreviewFlag_ChangeNotified)
        return;

    const u32 life = getDisplayLife(*this);
    if (mPreviewFlags & PreviewFlag_LifeIncreased) {
        mFlags |= Flag_LifeIncreased;
        mPreviewFlags &= ~PreviewFlag_LifeIncreased;
    }
    mLife = life;
    if (!mPreviewFlags)
        mLife += u32(mLifeGainPreview);

    u32 max_life = getDisplayMaxLife(*this);
    if (!mPreviewFlags)
        max_life += u32(mExtraLifeGainPreview);
    if (mMaxLife != max_life) {
        mFlags |= Flag_MaxLifeChanged;
        mMaxLife = max_life;
        mExtraHeartRows = calcExtraHeartRows(max_life);
    }

    mExtraLife = getDisplayExtraLife(*this);
    if (!mPreviewFlags)
        mExtraLife += u32(mExtraLifeGainPreview);

    // A preview doesn't stop the alert for the player's actual life.
    if (life <= 4)
        mFlags |= Flag_HeartAlert;
    else
        mHeartAlertSoundPlayed = false;

    if (mPreviewFlags) {
        if (mPreviewFlags & PreviewFlag_ChangePending) {
            mFlags |= Flag_PreviewChanged;
            mPreviewFlags &= ~PreviewFlag_ChangePending;
            mPreviewFlags |= PreviewFlag_ChangeNotified;
        }
        return;
    }

    if (mLifeGainPreview != 0) {
        if (mLifeGainPreviewChanged)
            mFlags |= Flag_KeepRecoverLoop | Flag_PlayRecoverLoop;
        else
            mFlags = (mFlags & ~Flag_PlayRecoverLoop) | Flag_KeepRecoverLoop;
    }
    mLifeGainPreviewChanged = false;
}

// NON_MATCHING: The compiler selects the max-life flag masks directly. The original also
// stores extra life early on an extra-heart loss, then repeats the store before any use.
void HeartGaugeState::updateLifeChangeFlags() {
    mFlags = 0;
    const u32 life = getDisplayLife(*this);
    const u32 max_life = getDisplayMaxLife(*this);
    const u32 extra_life = getDisplayExtraLife(*this);

    if (mLife > life) {
        if (isPlayerPullingSword()) {
            if (max_life == mMaxLife) {
                mFlags |= Flag_LifeDecreased;
                if (life % 4 == 0)
                    mFlags |= Flag_LifeDecreasedToWholeHeart;
            }
        } else {
            mFlags |= Flag_LifeDecreased;
        }
    } else if (mLife < life && mMaxLife == max_life) {
        mFlags |= Flag_LifeIncreased;
    }
    mLife = life;

    if (mMaxLife > max_life) {
        if (mExtraLife != 0 && mMaxLife - mExtraLife == max_life - extra_life)
            mFlags |= Flag_ExtraLifeChanged;
        else
            mFlags |= Flag_MaxLifeDecreased;
    } else if (mMaxLife < max_life) {
        if (mExtraLife < extra_life)
            mFlags |= Flag_ExtraLifeChanged | Flag_ExtraLifeIncreased;
        else
            mFlags |= Flag_MaxLifeIncreased;
    }
    if (mMaxLife != max_life) {
        mMaxLife = max_life;
        mExtraHeartRows = calcExtraHeartRows(max_life);
    }
    mExtraLife = extra_life;

    if (life > 0 && life <= 4 && life < max_life) {
        if (isMainScreenGaugeHidden())
            mHeartAlertSoundPlayed = true;
        else
            mFlags |= Flag_HeartAlert;
    } else {
        mHeartAlertSoundPlayed = false;
    }
}

void clearHeartGaugePreviewFlagsMaybe(HeartGaugeState* state) {
    if ((state->mPreviewFlags & HeartGaugeState::PreviewFlag_Synced) == 0)
        state->mPreviewFlags = 0;
}

bool syncHeartGaugeIfPreviewActiveMaybe(HeartGaugeState* state) {
    if (state->mPreviewFlags == 0)
        return false;

    state->syncLifeValues();
    state->mPreviewFlags |= HeartGaugeState::PreviewFlag_Synced;
    return true;
}

s32 clampExtraLifeGain(HeartGaugeState* state, u32 life_gain) {
    if (life_gain == 0)
        return 0;

    const u32 extra_life = state->mSnapshotExtraLife;
    if (extra_life > life_gain)
        return 0;

    const s32 remaining = static_cast<s32>(state->mSnapshotMaxLife - extra_life);
    if (remaining == 0x78)
        return 0;

    if (static_cast<u32>(remaining) + life_gain > 0x78)
        return 0x78 - remaining;

    return static_cast<s32>(life_gain);
}

// NON_MATCHING: codegen only. The compiler keeps the snapshot/gain values in different
// registers and folds the preview stores differently (including an extra zero store of an
// already-zero gain); the same values are stored under the same conditions.
void calcLifeGainPreview(HeartGaugeState* state, s32 life_gain, u32 extra_life_gain) {
    const u32 extra_life = state->mSnapshotExtraLife;

    s32 extra_gain = 0;
    if (extra_life_gain != 0 && extra_life <= extra_life_gain) {
        const s32 remaining = state->mSnapshotMaxLife - static_cast<s32>(extra_life);
        s32 gain = static_cast<s32>(extra_life_gain);
        if (static_cast<u32>(remaining) + extra_life_gain > 0x78)
            gain = 0x78 - remaining;
        if (remaining != 0x78)
            extra_gain = gain;
    }
    state->mExtraLifeGainPreview = extra_gain;

    s32 life_gain_actual = 0;
    if (life_gain != 0) {
        u32 max_life;
        if (state->mSnapshotActive) {
            max_life = state->mSnapshotMaxLife;
        } else {
            max_life = getUiMaxLife();
            if ((state->mDispFlags & 0x0A) != 0x0A && isEventPlaying()) {
                if (act::Player* player = getPlayerActor(nullptr))
                    max_life -= player->getExtraLife();
            }
        }

        if (static_cast<u32>(state->mSnapshotLife + static_cast<s32>(life_gain)) > max_life)
            life_gain_actual = static_cast<s32>(max_life) - state->mSnapshotLife;
        else
            life_gain_actual = static_cast<s32>(life_gain);
    }

    s32 extra_gain_total = state->mExtraLifeGainPreview;
    state->mLifeGainPreview = life_gain_actual;
    if (extra_life != 0 && extra_gain_total != 0) {
        extra_gain_total -= static_cast<s32>(extra_life);
        state->mExtraLifeGainPreview = extra_gain_total;
    }
    state->mLifeGainPreview = life_gain_actual + extra_gain_total;
    state->mLifeGainPreviewChanged = true;
}

}  // namespace uking::ui
