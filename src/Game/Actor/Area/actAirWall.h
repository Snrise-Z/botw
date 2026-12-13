#pragma once

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace sead {
class IDelegate;
template <typename A1>
class IDelegate1;
}  // namespace sead

namespace uking::act {

/// An invisible wall that actors (notably the player and NPCs) cannot pass through.
class AirWall : public AreaActor {
    SEAD_RTTI_OVERRIDE(AirWall, AreaActor)
public:
    explicit AirWall(const CreateArg& arg) : AreaActor(arg) {}

    ~AirWall() override;

    void preDelete2_(const PreDeleteArg& arg) override;
    void setUpColBody(ksys::phys::RigidBody* body) override;
    void setUpMaterialMask() override;
    void setUpContactLayers() override;
    ksys::phys::ContactLayer getContactLayer() const override;

    /// The delegate is invoked with the rigid body instead of the default ground hit mask.
    void setColBodySetupOverride(sead::IDelegate1<ksys::phys::RigidBody*>* delegate);
    /// The delegate is invoked instead of applying the default material mask.
    void setMaterialMaskOverride(sead::IDelegate* delegate);

    static AirWall* construct(const CreateArg& arg, sead::Heap* heap);

protected:
    /* 0x890 */ sead::IDelegate1<ksys::phys::RigidBody*>* mColBodySetupOverride = nullptr;
    /* 0x898 */ sead::IDelegate* mMaterialMaskOverride = nullptr;
};
KSYS_CHECK_SIZE_NX150(AirWall, 0x8a0);

}  // namespace uking::act
