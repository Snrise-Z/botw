#pragma once

namespace ksys::act {

class BoneControl;

/// Owns the bone control of an actor. This is only a partial definition; only the fields needed
/// by the bone control helpers are modelled so far.
class ActorBoneControl {
public:
    ActorBoneControl();

    BoneControl* getBoneControl() const { return mBoneControl; }

    /// Stops the bone control from rotating the actor's bones.
    /// The body (0x7100d82fb4) has not been decompiled yet; only its signature is known.
    void stop();
    /// Lets the bone control rotate the actor's bones again.
    /// The body (0x7100d82fc4) has not been decompiled yet; only its signature is known.
    void resume();

    // TODO: `init` (0x7100d82b7c) and the rest of the class have not been decompiled yet.

private:
    /* 0x00 */ BoneControl* mBoneControl = nullptr;
};

}  // namespace ksys::act
