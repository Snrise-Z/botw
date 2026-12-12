#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::phys {
class RayCastForRequest;
}

namespace uking::behavior {

class PlayerParasailAltitude : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerParasailAltitude, ksys::act::ai::Behavior)
public:
    explicit PlayerParasailAltitude(const InitArg& arg);
    ~PlayerParasailAltitude() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ ksys::phys::RayCastForRequest* mRayCast{};
    /* 0x30 */ f32 mAltitude{};
    /* 0x34 */ sead::Vector3f mRayStart{};
    /* 0x40 */ s32 mElapsedFrames{};
    /* 0x44 */ bool mUpdateAltitude{};
};
KSYS_CHECK_SIZE_NX150(PlayerParasailAltitude, 0x48);

}  // namespace uking::behavior
