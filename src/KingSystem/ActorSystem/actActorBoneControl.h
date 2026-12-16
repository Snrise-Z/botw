#pragma once

namespace ksys::act {

class BoneControl;

/// Owns the bone control of an actor. This is only a partial definition; only the fields needed
/// by the bone control helpers are modelled so far.
class ActorBoneControl {
public:
    ActorBoneControl();

    BoneControl* getBoneControl() const { return mBoneControl; }

    // TODO: `init` (0x7100d82b7c) and the rest of the class have not been decompiled yet.

private:
    /* 0x00 */ BoneControl* mBoneControl = nullptr;
};

}  // namespace ksys::act
