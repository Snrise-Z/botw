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

private:
    /* 0x00 */ Actor* mActor;
    /* 0x08 */ f32 _8 = 1.0f;
    /* 0x0c */ f32 _c = 1.0f;
    /* 0x10 */ BoneControlSpine mSpine;
    /* 0xe8 */ BoneControlEyeball mEyeball;
};
KSYS_CHECK_SIZE_NX150(BoneControl, 0x130);

}  // namespace ksys::act
