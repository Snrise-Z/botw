#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actBeamBase.h"

namespace sead {
class Heap;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

/// Beam actor that is fired from a source actor. Unlike LineBeam, the beam itself is moved with
/// its physics bodies so that it hits whatever the source actor is aiming at.
class Beam : public BeamBase {
    SEAD_RTTI_OVERRIDE(Beam, BeamBase)
public:
    explicit Beam(const CreateArg& arg);
    ~Beam() override;

    static Beam* construct(const CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onEnterCalcInit() override;
    void postCalc() override;
    void updateMtxFromPhysics() override;
    void getStartPos(sead::Vector3f* out) override;

    /// The beam's main physics body, used as its origin.
    /* 0xc88 */ ksys::phys::RigidBody* mMainBody = nullptr;
    /// The beam's "AtkBody" physics body, used to hit targets.
    /* 0xc90 */ ksys::phys::RigidBody* mAttackBody = nullptr;
};
KSYS_CHECK_SIZE_NX150(Beam, 0xc98);

}  // namespace uking::act
