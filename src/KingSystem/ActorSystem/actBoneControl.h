#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBoneControlEyeball.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

/// Controls an actor's spine and eyeball bones (look-at, head tracking, ...).
class BoneControl {
public:
    explicit BoneControl(Actor* actor);

    void setNeckAndEyeRatio(const f32& ratio);
    bool initSpine(const res::BoneControl::Spine& settings, sead::Heap* heap);
    bool initEyeball(const res::BoneControl::EyeBall& settings, sead::Heap* heap);

    /// Clears the look-at flags of both the spine and eyeballs (0x7100d85774).
    void clearLookAt();

    /// Stops moving the actor's spine and eyeballs.
    /// The body (0x7100d85794) has not been decompiled yet; only its signature is known.
    void stop();
    /// Lets the control move the actor's spine and eyeballs again.
    /// The body (0x7100d857b0) has not been decompiled yet; only its signature is known.
    void resume();
    /// Resets both the spine and eyeball control state.
    /// The body (0x7100d85644) has not been decompiled yet; only its signature is known.
    void reset();

    BoneControlSpine& getSpine() { return mSpine; }
    BoneControlEyeball& getEyeball() { return mEyeball; }

private:
    /* 0x00 */ Actor* mActor;
    /// Share of the look-at rotation that is applied to the neck (from the neckAndEyeRatio
    /// parameter); the eyeballs receive the rest. It is 1.0 when only the spine is controlled
    /// and 0.0 when only the eyeballs are.
    /* 0x08 */ f32 mNeckAndEyeRatio = 1.0f;
    /// Copy of mNeckAndEyeRatio; WolfLink restores it into mNeckAndEyeRatio when it clears the
    /// look-at target.
    /* 0x0c */ f32 mSavedNeckAndEyeRatio = 1.0f;
    /* 0x10 */ BoneControlSpine mSpine;
    /* 0xe8 */ BoneControlEyeball mEyeball;
};
KSYS_CHECK_SIZE_NX150(BoneControl, 0x130);

}  // namespace ksys::act
