#pragma once

#include "Game/Actor/System/actActorSteepContactList.h"

namespace uking::act {

class CharacterControllerGroundHitContactList : public ActorSteepContactList {
public:
    ~CharacterControllerGroundHitContactList() override;
    void collect(ksys::act::Actor* actor) override;
};
KSYS_CHECK_SIZE_NX150(CharacterControllerGroundHitContactList, 0x2d0);

}  // namespace uking::act
