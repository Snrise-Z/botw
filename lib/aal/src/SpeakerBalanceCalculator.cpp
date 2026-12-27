#include "aal/SpeakerBalanceCalculator.h"

#include <math/seadMathCalcCommon.h>

#include "aal/Interior.h"
#include "aal/SpeakerChannel.h"
#include "aal/SpeakerChannelVolume.h"

namespace aal {

namespace {

using Mode = SpeakerBalanceCalculator::Mode;

// Interior's angle table runs around the room, not in output channel order.
constexpr s32 cFrontRight = 0;
constexpr s32 cRearRight = 1;
constexpr s32 cRearLeft = 2;
constexpr s32 cFrontLeft = 3;
constexpr s32 cCenter = 4;
constexpr s32 cNumSpeakers = 5;

template <typename Apply>
void mix(Mode mode, Apply apply) {
    switch (mode) {
    case Mode::Add:
        apply([](f32& channel, f32 gain) { channel += gain; });
        break;
    case Mode::Max:
        apply([](f32& channel, f32 gain) { channel = sead::Mathf::max(channel, gain); });
        break;
    }
}

void mixStereo(SpeakerChannelVolume* balance, const f32* gains, f32 volume, Mode mode) {
    mix(mode, [&](auto combine) {
        combine(balance->mVolume[SpeakerChannel::FrontRight], gains[cFrontRight] * volume);
        combine(balance->mVolume[SpeakerChannel::FrontLeft], gains[cFrontLeft] * volume);
    });
}

void mixSurround(SpeakerChannelVolume* balance, const f32* gains, f32 volume, f32 rearGain,
                 Mode mode) {
    const f32 rearVolume = rearGain * volume;
    mix(mode, [&](auto combine) {
        combine(balance->mVolume[SpeakerChannel::Center], gains[cCenter] * volume);
        combine(balance->mVolume[SpeakerChannel::FrontRight], gains[cFrontRight] * volume);
        combine(balance->mVolume[SpeakerChannel::RearRight], rearVolume * gains[cRearRight]);
        combine(balance->mVolume[SpeakerChannel::RearLeft], rearVolume * gains[cRearLeft]);
        combine(balance->mVolume[SpeakerChannel::FrontLeft], gains[cFrontLeft] * volume);
    });
}

void panBetween(f32* first, f32* second, f32 ratio, SpeakerBalanceMode balanceMode) {
    if (balanceMode == SpeakerBalanceMode::Disabled) {
        *first = sead::Mathf::sqrt(1.0f - ratio);
        *second = sead::Mathf::sqrt(ratio);
    } else {
        sead::Mathf::sinCosIdx(second, first, u32(ratio * sead::Mathf::cQuarterRoundIdx));
    }
}

}  // namespace

// NON_MATCHING: The mix mode stays in a register across the LFE test rather than being saved to
// the stack. The two rear-speaker queries and all four panning paths remain distinct.
void SpeakerBalanceCalculator::calculate(SpeakerChannelVolume* balance, f32 volume, u32 angle,
                                         f32 distanceRatio, f32 spread, f32 lfe,
                                         const Interior* interior, Mode mode,
                                         SpeakerBalanceMode balanceMode) {
    // Above one, the LFE send stays at full volume and the other channels fade out.
    const f32 mainVolume = lfe > 1.0f ? (2.0f - lfe) * volume : volume;
    if (!interior) {
        mix(mode, [&](auto combine) {
            const f32 gain = mainVolume * 0.7071f;
            combine(balance->mVolume[SpeakerChannel::FrontLeft], gain);
            combine(balance->mVolume[SpeakerChannel::FrontRight], gain);
        });
        return;
    }

    if (interior->hasLFE()) {
        const f32 gain = sead::Mathf::clampMax(lfe, 1.0f) * volume;
        mix(mode, [&](auto combine) { combine(balance->mVolume[SpeakerChannel::LFE], gain); });
    }

    spread = sead::Mathf::clampMax(spread, 1.0f);
    if (spread < 0.0f) {
        // Negative spread shortens the range over which proximity widens the source.
        const f32 range = 1.0f + spread;
        distanceRatio = range > 0.0f ? distanceRatio / range : 1.0f;
        spread = 0.0f;
    }
    distanceRatio = sead::Mathf::clamp(distanceRatio, 0.0f, 1.0f);
    spread = sead::Mathf::max(spread, 1.0f - distanceRatio);
    if (interior->mSpread > 0.0f)
        spread = interior->mSpread + (1.0f - interior->mSpread) * spread;

    if (interior->hasRear())
        angle -= interior->mFrontSpeakerAngleIdx;
    else
        angle -= sead::Mathf::cQuarterRoundIdx;
    if (spread == 0.0f) {
        if (interior->hasRear())
            calcSpeakerBalanceFromAngleNoSpread_(balance, angle, mainVolume, *interior, mode,
                                                 balanceMode);
        else
            calcSpeakerBalanceFromAngleNoSpreadStereo_(balance, angle, mainVolume, mode,
                                                       balanceMode);
    } else {
        if (interior->hasRear())
            calcSpeakerBalanceFromAngleSpread_(balance, angle, spread, spread, mainVolume,
                                               *interior, mode, balanceMode);
        else
            calcSpeakerBalanceFromAngleSpreadStereo_(balance, angle, spread, spread, mainVolume,
                                                     mode, balanceMode);
    }
}

inline SpeakerBalanceCalculator::AngleSection
SpeakerBalanceCalculator::getSpeakerSection_(const Interior& interior, s32 index) {
    const auto angleAt = [&interior](s32 i) {
        return interior.mSpeakerAngleIdx[u32(i) < cNumSpeakers ? i : 0];
    };
    const u32 start = angleAt(index);
    const s32 last = interior.hasCenter() ? cCenter : cFrontLeft;
    const u32 end = index < last ? angleAt(index + 1) - 1 : 0xffffffff;
    return {start, end};
}

// NON_MATCHING: The section indices are kept in registers and the next-index bounds check is
// folded where hasCenter already bounds it. The same inclusive interval selects the same adjacent
// speakers.
void SpeakerBalanceCalculator::calcSpeakerBalanceFromAngleNoSpread_(
    SpeakerChannelVolume* balance, u32 angle, f32 volume, const Interior& interior, Mode mode,
    SpeakerBalanceMode balanceMode) {
    f32 gains[cNumSpeakers] = {};
    const s32 count = interior.hasCenter() ? 5 : 4;
    for (s32 i = 0; i < count; ++i) {
        const AngleSection section = getSpeakerSection_(interior, i);
        if (section.start <= angle && angle <= section.end) {
            const f32 ratio = static_cast<f32>(angle - section.start) /
                              static_cast<f32>(section.end - section.start + 1);
            const s32 next = i < count - 1 ? i + 1 : 0;
            panBetween(&gains[i], &gains[next], ratio, balanceMode);
            break;
        }
    }
    mixSurround(balance, gains, volume, interior.mRearSpeakerGain, mode);
}

// NON_MATCHING: The half-turn selection uses a mask and conditional indices rather than a branch
// and two stack slots. Both pan laws still exchange left and right in the second half.
void SpeakerBalanceCalculator::calcSpeakerBalanceFromAngleNoSpreadStereo_(
    SpeakerChannelVolume* balance, u32 angle, f32 volume, Mode mode,
    SpeakerBalanceMode balanceMode) {
    f32 gains[cNumSpeakers] = {};
    s32 first = cFrontRight;
    s32 second = cFrontLeft;
    u32 start = 0;
    if (angle >= sead::Mathf::cHalfRoundIdx) {
        first = cFrontLeft;
        second = cFrontRight;
        start = sead::Mathf::cHalfRoundIdx;
    }
    const f32 ratio = static_cast<f32>(angle - start) / sead::Mathf::cHalfRoundIdx;
    panBetween(&gains[first], &gains[second], ratio, balanceMode);
    mixStereo(balance, gains, volume, mode);
}

inline f32 SpeakerBalanceCalculator::makeSpreadSections_(AngleSection* windows, u32 angle, f32 left,
                                                         f32 right) {
    const u32 before = sead::Mathu::max(u32(left * sead::Mathf::cHalfRoundIdx), 1u);
    const u32 after = sead::Mathu::max(u32(right * sead::Mathf::cHalfRoundIdx), 1u);
    const u32 start = angle - before;
    const u32 end = angle + after - 1;
    if (start <= end) {
        windows[0] = {start, end};
    } else {
        // Split at zero, keeping the low part first when accumulating contributions.
        windows[0] = {0, end};
        windows[1] = {start, 0xffffffff};
    }
    return static_cast<f32>(before) + static_cast<f32>(after);
}

// NON_MATCHING: The split window is written directly and the angle-table indices stay in
// registers. The speaker loop still checks for a center per section and wraps the last
// contribution to the first speaker.
void SpeakerBalanceCalculator::calcSpeakerBalanceFromAngleSpread_(
    SpeakerChannelVolume* balance, u32 angle, f32 left, f32 right, f32 volume,
    const Interior& interior, Mode mode, SpeakerBalanceMode balanceMode) {
    f32 gains[cNumSpeakers] = {};
    AngleSection windows[2];
    const f32 step = makeSpreadSections_(windows, angle, left, right);
    const s32 count = interior.hasCenter() ? 5 : 4;
    for (s32 i = 0; i < count; ++i) {
        const AngleSection section = getSpeakerSection_(interior, i);
        const s32 next = i < count - 1 ? i + 1 : 0;
        calcSpread_(&gains[i], &gains[next], section, windows, step, balanceMode);
    }
    if (balanceMode == SpeakerBalanceMode::Disabled) {
        for (s32 i = 0; i < count; ++i)
            gains[i] = sead::Mathf::sqrt(gains[i]);
    }
    mixSurround(balance, gains, volume, interior.mRearSpeakerGain, mode);
}

// NON_MATCHING: The compiler passes the two front gain addresses directly rather than loading
// their indices from the stack. The half-circle order and the two slots used by the square-root
// pass are unchanged.
void SpeakerBalanceCalculator::calcSpeakerBalanceFromAngleSpreadStereo_(
    SpeakerChannelVolume* balance, u32 angle, f32 left, f32 right, f32 volume, Mode mode,
    SpeakerBalanceMode balanceMode) {
    f32 gains[cNumSpeakers] = {};
    AngleSection windows[2];
    const f32 step = makeSpreadSections_(windows, angle, left, right);
    AngleSection section{0, sead::Mathf::cHalfRoundIdx - 1};
    calcSpread_(&gains[cFrontRight], &gains[cFrontLeft], section, windows, step, balanceMode);
    section = {sead::Mathf::cHalfRoundIdx, 0xffffffff};
    calcSpread_(&gains[cFrontLeft], &gains[cFrontRight], section, windows, step, balanceMode);

    if (balanceMode == SpeakerBalanceMode::Disabled) {
        // As in the unifier table, the conversion covers slots 0 and 1, not the left slot (3).
        for (s32 i = 0; i < 2; ++i)
            gains[i] = sead::Mathf::sqrt(gains[i]);
    }
    mixStereo(balance, gains, volume, mode);
}

inline bool SpeakerBalanceCalculator::AngleSection::calcOverlap(const AngleSection& window,
                                                                f32 step, f32* weight,
                                                                f32* ratio) const {
    if (window.start > window.end || start > window.end || end < window.start)
        return false;
    const u32 low = sead::Mathu::max(start, window.start);
    const u32 high = sead::Mathu::min(end, window.end);
    *weight = static_cast<f32>(high - low + 1) / step;

    // The midpoint of the overlap determines the pan between the two speakers. Keep the
    // distances unsigned until after subtraction, including when high is the last angle index.
    const f32 lowOffset = static_cast<f32>(low - start);
    const f32 highOffset = static_cast<f32>(high + 1 - start);
    const f32 remaining = static_cast<f32>(end - high) + static_cast<f32>(end - low + 1);
    *ratio = (lowOffset + highOffset) / (remaining + lowOffset + highOffset);
    return true;
}

// NON_MATCHING: The overlap width and endpoint offsets are converted in a different order. Each
// midpoint denominator still sums both distances to the end before adding the low and high
// offsets, in that order.
void SpeakerBalanceCalculator::calcSpread_(f32* first, f32* second, const AngleSection& section,
                                           const AngleSection* windows, f32 step,
                                           SpeakerBalanceMode balanceMode) {
    for (s32 i = 0; i < 2; ++i) {
        f32 weight, ratio;
        if (!section.calcOverlap(windows[i], step, &weight, &ratio))
            continue;
        if (balanceMode == SpeakerBalanceMode::Disabled) {
            *first += weight * (1.0f - ratio);
            *second += weight * ratio;
        } else {
            f32 sinValue, cosValue;
            sead::Mathf::sinCosIdx(&sinValue, &cosValue,
                                   u32(ratio * sead::Mathf::cQuarterRoundIdx));
            *first += weight * cosValue;
            *second += weight * sinValue;
        }
    }
}

}  // namespace aal
