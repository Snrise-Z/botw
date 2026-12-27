#include "KingSystem/Sound/sndEnvBgmPartNode.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/Sound/sndEnvBgmTimePlayer.h"

namespace {

using ksys::snd::MusicInfo;
using ksys::snd::MusicPartNode;

struct PartMix {
    f32 volume;
    f32 pan;
};

PartMix chooseMix(const MusicInfo::MinMax<f32>& volume, const MusicInfo::MinMax<f32>& pan) {
    PartMix mix{volume.mMin.ref(), pan.mMin.ref()};
    const f32 max_volume = volume.mMax.ref();
    const f32 max_pan = pan.mMax.ref();

    // Constant ranges don't advance the random number generator.
    if (mix.volume < max_volume)
        mix.volume = sead::GlobalRandom::instance()->getF32Range(mix.volume, max_volume);
    if (mix.pan < max_pan)
        mix.pan = sead::GlobalRandom::instance()->getF32Range(mix.pan, max_pan);
    return mix;
}

MusicPartNode::Result countDown(u32& remaining) {
    if (remaining != 0) {
        --remaining;
        return MusicPartNode::Result::Wait;
    }
    return MusicPartNode::Result::Next;
}

}  // namespace

namespace ksys::snd {

EnvBgmFixedDelayPartNode::EnvBgmFixedDelayPartNode(EnvBgmTimePlayer* player,
                                                   const sead::SafeString& name, u8 part,
                                                   const agl::utl::Parameter<u32>* wait_count,
                                                   const MusicInfo::MinMax<f32>* volume,
                                                   const MusicInfo::MinMax<f32>* pan)
    : EnvBgmLinearPartNode(player), mPart(part), mWaitCount(wait_count), mVolume(volume),
      mPan(pan) {
    mName.append(name);
}

// NON_MATCHING: The compiler swaps the volume and pan registers, not the order of the draws.
void EnvBgmFixedDelayPartNode::enter() {
    const auto mix = chooseMix(*mVolume, *mPan);
    mPlayer->schedulePart(mName, mWaitCount->ref(), mix.volume, mix.pan, mPart);
}

void EnvBgmWaitSectionPartNode::enter() {
    mSection = mPlayer->getSection();
}

MusicPartNode::Result EnvBgmWaitSectionPartNode::calc() {
    return mSection != mPlayer->getSection() ? Result::Next : Result::Wait;
}

EnvBgmSectionScaledPartNode::EnvBgmSectionScaledPartNode(EnvBgmTimePlayer* player,
                                                         const sead::SafeString& name,
                                                         const MusicInfo::MinMax<f32>* volume,
                                                         const MusicInfo::MinMax<f32>* pan)
    : EnvBgmLinearPartNode(player), mVolume(volume), mPan(pan) {
    mName.append(name);
}

void EnvBgmSectionScaledPartNode::enter() {
    const auto mix = chooseMix(*mVolume, *mPan);
    const auto schedule = [player = mPlayer, &name = mName, &mix](u32 multiplier) {
        player->schedulePart(name, player->getMasterBeatCount() * multiplier, mix.volume, mix.pan,
                             0);
    };
    switch (mPlayer->getSection()) {
    case 0:
    case 1:
    case 2:
    case 6:
    case 10:
    case 11:
    case 12:
    case 13:
        schedule(1);
        break;
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 14:
        schedule(2);
        break;
    case 15:
        schedule(3);
        break;
    default:
        schedule(1);
        break;
    }
}

EnvBgmCountdownPartNode::EnvBgmCountdownPartNode(EnvBgmTimePlayer* player,
                                                 const sead::SafeString& name, u8 part,
                                                 const agl::utl::Parameter<u32>* wait_count,
                                                 const MusicInfo::MinMax<f32>* volume,
                                                 const MusicInfo::MinMax<f32>* pan)
    : EnvBgmLinearPartNode(player), mPart(part), mWaitCount(wait_count), mVolume(volume),
      mPan(pan) {
    mName.append(name);
}

MusicPartNode::Result EnvBgmCountdownPartNode::calc() {
    return countDown(mRemaining);
}

// NON_MATCHING: Volume and pan use each other's temporary registers after the countdown is set.
void EnvBgmCountdownPartNode::enter() {
    mRemaining = mWaitCount->ref();
    const auto mix = chooseMix(*mVolume, *mPan);
    mPlayer->schedulePart(mName, mRemaining, mix.volume, mix.pan, mPart);
}

EnvBgmRandomCountdownPartNode::EnvBgmRandomCountdownPartNode(
    EnvBgmTimePlayer* player, const sead::SafeString& name, u8 part,
    const agl::utl::Parameter<u32>* wait_count_base, const MusicInfo::MinMax<u32>* wait_count_rate,
    const MusicInfo::MinMax<f32>* volume, const MusicInfo::MinMax<f32>* pan)
    : EnvBgmLinearPartNode(player), mPart(part), mWaitCountBase(wait_count_base),
      mWaitCountRate(wait_count_rate), mVolume(volume), mPan(pan) {
    mName.append(name);
}

MusicPartNode::Result EnvBgmRandomCountdownPartNode::calc() {
    return countDown(mRemaining);
}

// NON_MATCHING: The wait calculation matches; the subsequent volume and pan registers are swapped.
void EnvBgmRandomCountdownPartNode::enter() {
    const u32 min = mWaitCountRate->mMin.ref();
    const u32 max = mWaitCountRate->mMax.ref();
    const u32 rate = sead::GlobalRandom::instance()->getU32(max - min + 1) + min;
    mRemaining = rate * mWaitCountBase->ref();
    const auto mix = chooseMix(*mVolume, *mPan);
    mPlayer->schedulePart(mName, mRemaining, mix.volume, mix.pan, mPart);
}

MusicPartNode* EnvBgmSelectPartNode::getNext() const {
    return mBranches[mPlayer->getSegment()];
}

void EnvBgmSelectPartNode::setNext(MusicPartNode* next, s32 branch) {
    mBranches[branch] = next;
}

}  // namespace ksys::snd
