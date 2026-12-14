#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Group.h"
#include "aal/SimpleTimedFader.h"
#include "aal/SoundSource.h"

namespace sead {
class Heap;
}

namespace aal {

/// A concrete sound group. It owns the sound sources assigned to it and applies group operations
/// such as stopping or pausing to them and to the pending sources queued in the group limiters of
/// its ancestors.
class SoundGroup : public Group {
    SEAD_RTTI_OVERRIDE(SoundGroup, Group)

public:
    SoundGroup();
    ~SoundGroup() override;

    void stopAllSound(f32 fade_time) override;
    void pauseAllSound(bool paused, f32 fade_time) override;
    void pauseAllSound(sead::BitFlag<u8> flags, bool paused, f32 fade_time) override;
    void allowEmit(bool enabled) override;
    void allowEmit(sead::BitFlag<u8> flags, bool enabled) override;
    void silence(bool silenced, f32 fade_time) override;
    void calcActiveSoundLimit() override;
    void calcNumSounds() override;
    bool isSoundGroup() const override { return true; }
    bool isGroupFolder() const override { return false; }
    s32 getStartWaitSoundNum() const override;
    void initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap) override;
    void finalize() override;
    bool pushFrontChild_(Group*) override { return false; }
    bool pushBackChild_(Group*) override { return false; }
    bool insertBeforeChild_(Group*, Group*) override { return false; }
    bool insertAfterChild_(Group*, Group*) override { return false; }
    void removeChild_(Group*) override {}
    void calcSilence_() override;

    void setReleaseTime(f32 time);
    bool addSound(SoundSource* source);
    void addToPlayingSoundSources(SoundSource* source);
    void removeSound(SoundSource* source);

private:
    friend class SoundSource;

    f32 mReleaseTime;                          // 0x178
    sead::BitFlag<u8> mAllowEmitFlags;         // 0x17c
    SimpleTimedFader* mSilenceFader;           // 0x180
    sead::OffsetList<SoundSource> mSoundList;  // 0x188
    sead::CriticalSection mCriticalSection;    // 0x1a0
};
KSYS_CHECK_SIZE_NX150(SoundGroup, 0x1e0);

}  // namespace aal
