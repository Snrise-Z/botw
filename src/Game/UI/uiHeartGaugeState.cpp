#include "Game/UI/uiHeartGaugeState.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"

namespace uking::ui {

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
