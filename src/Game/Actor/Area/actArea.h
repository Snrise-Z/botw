#pragma once

#include "Game/Actor/Area/actAreaActor.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::act {

/// An area that detects actors by using a custom sensor receiver instead of regular collision.
class Area : public AreaActor {
    SEAD_RTTI_OVERRIDE(Area, AreaActor)
public:
    explicit Area(const CreateArg& arg) : AreaActor(arg) {
        mSensorCollisionMask =
            ksys::phys::SensorCollisionMask(ksys::phys::SensorCollisionMask::CustomReceiverTag{});
        ksys::phys::receiverMaskEnableLayer(&mSensorCollisionMask,
                                            ksys::phys::ContactLayer::SensorPlayer);
    }

    ~Area() override;

    bool handleActorMessage(const ksys::Message* message) override;
    void notifyAreaColLinkedActors() override;
    void setUpColBody(ksys::phys::RigidBody* body) override;
    void setUpContactLayers() override;
    ksys::phys::ContactLayer getContactLayer() const override;

    static Area* construct(const CreateArg& arg, sead::Heap* heap);

protected:
    /* 0x890 */ ksys::phys::SensorCollisionMask mSensorCollisionMask;
};
KSYS_CHECK_SIZE_NX150(Area, 0x898);

}  // namespace uking::act
