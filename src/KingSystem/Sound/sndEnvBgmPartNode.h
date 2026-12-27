#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/Sound/sndMusicInfo.h"
#include "KingSystem/Sound/sndMusicPartChain.h"

namespace ksys::snd {

class EnvBgmTimePlayer;

class EnvBgmLinearPartNode : public MusicPartNode {
public:
    Result calc() override { return Result::Next; }
    MusicPartNode* getNext() const override { return mNext; }
    using MusicPartNode::setNext;
    void setNext(MusicPartNode* next) override { mNext = next; }

protected:
    explicit EnvBgmLinearPartNode(EnvBgmTimePlayer* player) : mPlayer(player) {}

    EnvBgmTimePlayer* mPlayer;

private:
    MusicPartNode* mNext = nullptr;
};
KSYS_CHECK_SIZE_NX150(EnvBgmLinearPartNode, 0x20);

/// The delay belongs to the queued request, not to the chain.
class EnvBgmFixedDelayPartNode : public EnvBgmLinearPartNode {
public:
    EnvBgmFixedDelayPartNode(EnvBgmTimePlayer* player, const sead::SafeString& name, u8 part,
                             const agl::utl::Parameter<u32>* wait_count,
                             const MusicInfo::MinMax<f32>* volume,
                             const MusicInfo::MinMax<f32>* pan);
    void enter() override;

private:
    sead::FixedSafeString<128> mName;
    u8 mPart;
    const agl::utl::Parameter<u32>* mWaitCount;
    const MusicInfo::MinMax<f32>* mVolume;
    const MusicInfo::MinMax<f32>* mPan;
};
KSYS_CHECK_SIZE_NX150(EnvBgmFixedDelayPartNode, 0xd8);

class EnvBgmWaitSectionPartNode : public EnvBgmLinearPartNode {
public:
    explicit EnvBgmWaitSectionPartNode(EnvBgmTimePlayer* player) : EnvBgmLinearPartNode(player) {}
    Result calc() override;
    void enter() override;

private:
    s32 mSection = 0;
};
KSYS_CHECK_SIZE_NX150(EnvBgmWaitSectionPartNode, 0x28);

class EnvBgmSectionScaledPartNode : public EnvBgmLinearPartNode {
public:
    EnvBgmSectionScaledPartNode(EnvBgmTimePlayer* player, const sead::SafeString& name,
                                const MusicInfo::MinMax<f32>* volume,
                                const MusicInfo::MinMax<f32>* pan);
    void enter() override;

private:
    sead::FixedSafeString<128> mName;
    const MusicInfo::MinMax<f32>* mVolume;
    const MusicInfo::MinMax<f32>* mPan;
};
KSYS_CHECK_SIZE_NX150(EnvBgmSectionScaledPartNode, 0xc8);

class EnvBgmCountdownPartNode : public EnvBgmLinearPartNode {
public:
    EnvBgmCountdownPartNode(EnvBgmTimePlayer* player, const sead::SafeString& name, u8 part,
                            const agl::utl::Parameter<u32>* wait_count,
                            const MusicInfo::MinMax<f32>* volume,
                            const MusicInfo::MinMax<f32>* pan);
    Result calc() override;
    void enter() override;

private:
    sead::FixedSafeString<128> mName;
    u8 mPart;
    const agl::utl::Parameter<u32>* mWaitCount;
    u32 mRemaining = 0;
    const MusicInfo::MinMax<f32>* mVolume;
    const MusicInfo::MinMax<f32>* mPan;
};
KSYS_CHECK_SIZE_NX150(EnvBgmCountdownPartNode, 0xe0);

class EnvBgmRandomCountdownPartNode : public EnvBgmLinearPartNode {
public:
    EnvBgmRandomCountdownPartNode(EnvBgmTimePlayer* player, const sead::SafeString& name, u8 part,
                                  const agl::utl::Parameter<u32>* wait_count_base,
                                  const MusicInfo::MinMax<u32>* wait_count_rate,
                                  const MusicInfo::MinMax<f32>* volume,
                                  const MusicInfo::MinMax<f32>* pan);
    Result calc() override;
    void enter() override;

private:
    sead::FixedSafeString<128> mName;
    u8 mPart;
    const agl::utl::Parameter<u32>* mWaitCountBase;
    const MusicInfo::MinMax<u32>* mWaitCountRate;
    u32 mRemaining = 0;
    const MusicInfo::MinMax<f32>* mVolume;
    const MusicInfo::MinMax<f32>* mPan;
};
KSYS_CHECK_SIZE_NX150(EnvBgmRandomCountdownPartNode, 0xe8);

class EnvBgmSelectPartNode : public MusicPartNode {
public:
    explicit EnvBgmSelectPartNode(EnvBgmTimePlayer* player) : mPlayer(player) {}
    Result calc() override { return Result::Next; }
    MusicPartNode* getNext() const override;
    void setNext(MusicPartNode*) override {}
    void setNext(MusicPartNode* next, s32 branch) override;
    void enter() override {}

private:
    EnvBgmTimePlayer* mPlayer;
    sead::SafeArray<MusicPartNode*, 3> mBranches;
};
KSYS_CHECK_SIZE_NX150(EnvBgmSelectPartNode, 0x30);

}  // namespace ksys::snd
