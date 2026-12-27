#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include "KingSystem/Sound/sndBgmFadeSLinkUser.h"
#include "KingSystem/Sound/sndMusicInfo.h"

namespace xlink2 {
class PropertyDefinition;
}

namespace ksys::snd {

class MusicPartChain;
class MusicPartNode;

/// Day or night player. Its nodes use only the clock state and the direct scheduling interface.
class EnvBgmTimePlayer : public BgmFadeSLinkUser {
public:
    SEAD_ENUM(Segment, A, B, C)

    EnvBgmTimePlayer();
    ~EnvBgmTimePlayer() override;

    Segment getSegment() const { return mSegment; }
    s32 getSection() const { return mSection; }
    u32 getMasterBeatCount() const { return mMasterBeatCount; }
    void schedulePart(const sead::SafeString& name, u32 wait_count, f32 volume, f32 pan, u8 part);

private:
    struct ScheduledPart {
        sead::FixedSafeString<128> name;
        u32 remaining;
        u32 waitCount;
        f32 volume;
        f32 pan;
        u8 part;
    };
    KSYS_CHECK_SIZE_NX150(ScheduledPart, 0xb0);

    EnvBgmInfo::EnvTimeEnum mTime;
    EnvBgmInfo* mInfo;
    sead::PtrArray<xlink2::PropertyDefinition> mProperties;
    u32 mBpm;
    f32 mSecondsPerBeat;
    f32 mElapsedTime;
    bool mSchedulingEnabled;
    u32 mBeat;
    Segment mSegment;
    u32 mMasterBeatCount;
    s32 mSection;
    sead::Buffer<ScheduledPart> mScheduledParts;
    sead::SafeArray<MusicPartChain*, 4> mChains;
    sead::PtrArray<MusicPartNode> mNodes;
};
KSYS_CHECK_SIZE_NX150(EnvBgmTimePlayer, 0x200);

}  // namespace ksys::snd
