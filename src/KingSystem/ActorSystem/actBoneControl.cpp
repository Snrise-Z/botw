#include "KingSystem/ActorSystem/actBoneControl.h"

namespace ksys::act {

BoneControl::BoneControl(Actor* actor) : mActor(actor), mSpine(actor), mEyeball(actor) {}

}  // namespace ksys::act
