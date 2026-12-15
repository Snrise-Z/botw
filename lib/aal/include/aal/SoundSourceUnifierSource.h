#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Handle.h"
#include "aal/UnifiablePosition.h"

namespace aal {

class SoundSource;
class SoundSourceUnifier;
class SoundSourceUnifierTarget;

/// A single sound source that takes part in sound source unification.
class SoundSourceUnifierSource {
public:
    SoundSourceUnifierSource();
    ~SoundSourceUnifierSource();

    void initialize(SoundSource* soundSource);
    void finalize();
    void updatePosition_();
    Handle getTargetHandle() const;
    void pause(bool pause, f32 fadeOut);

private:
    friend class SoundSourceUnifier;
    friend class SoundSourceUnifierTarget;

    /* 0x00 */ SoundSource* mSoundSource;
    /* 0x08 */ IUnifiable* mUnifiable;
    /* 0x10 */ UnifiablePosition mUnifiablePosition;
    /* 0x48 */ SoundSourceUnifierTarget* mTarget;
    /* 0x50 */ sead::ListNode mTargetListNode;
    /* 0x60 */ sead::ListNode mListNode;
};
KSYS_CHECK_SIZE_NX150(SoundSourceUnifierSource, 0x70);

}  // namespace aal
