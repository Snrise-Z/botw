#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Handle.h"
#include "aal/SoundSource.h"
#include "aal/SoundSourceUnifierCondition.h"
#include "aal/SoundSourceUnifierSource.h"

namespace aal {

class AssetInfo;
class SoundSourceUnifier;
class SpeakerBalanceUnifier;

/// A unified sound: all sources matching one condition are played through this target.
class SoundSourceUnifierTarget {
public:
    SoundSourceUnifierTarget();
    ~SoundSourceUnifierTarget();

    void initialize(const SoundSourceUnifierCondition& condition);
    void finalize();
    void calc();
    s32 startSound(const AssetInfo& assetInfo, SoundSource::SetupInfo* setupInfo);
    void stopSound(f32 fadeOut);
    void addSource(SoundSourceUnifierSource* source);
    void removeSource(SoundSourceUnifierSource* source);
    bool isActive() const;
    void setParamsFromSoundSource(SoundSource* soundSource);
    void setParamsFromSoundSourceFirst(SoundSource* soundSource);

private:
    friend class SoundSourceUnifier;
    friend class SoundSourceUnifierSource;

    /* 0x00 */ SpeakerBalanceUnifier* mSpeakerBalanceUnifier;
    /* 0x08 */ Handle mHandle;
    /* 0x18 */ SoundSourceUnifierCondition mCondition;
    /* 0x80 */ sead::OffsetList<SoundSourceUnifierSource> mSourceList;
    /* 0x98 */ sead::ListNode mListNode;
};
KSYS_CHECK_SIZE_NX150(SoundSourceUnifierTarget, 0xa8);

}  // namespace aal
