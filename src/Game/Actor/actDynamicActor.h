#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

class RagdollHelper;

/// Only the parts of DynamicActor that are needed so far are modelled here.
class DynamicActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(DynamicActor, ksys::act::Actor)
public:
    /* 0x840 */ u8 _840[0x28];
    /* 0x868 */ RagdollHelper* mRagdollHelper{};
};

}  // namespace uking::act
