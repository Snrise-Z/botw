#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <nn/gfx/gfx_ResTextureData.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace aal {
class Shape;
}

namespace ksys::phys {
class RigidBody;
}

namespace xlink2 {
class Event;
class EventSLink;
}  // namespace xlink2

namespace ksys::world {

/// A capsule-shaped volume used by the wind control actions to apply wind to actors.
class WindCapsule {
public:
    WindCapsule();
    virtual ~WindCapsule();

    /// Removes the capsule from the physics world and fades its effect and sound links.
    void deinit(bool resetLinks);

private:
    void* _8;                           // 0x08
    ksys::phys::RigidBody* mRigidBody;  // 0x10
    u8 mFlags;                          // 0x18
    f32 _1c;                            // 0x1c
    sead::Matrix34f mMatrix;            // 0x20
    f32 _50;                            // 0x50
    f32 _54;                            // 0x54
    xlink2::Event* mEventELink;         // 0x58
    s32 mEventELinkCreateId;            // 0x60
    xlink2::EventSLink* mEventSLink;    // 0x68
    s32 mEventSLinkCreateId;            // 0x70
    aal::Shape* mShape;                 // 0x78
    u8 m_80;                            // 0x80
};
KSYS_CHECK_SIZE_NX150(WindCapsule, 0x88);

/// The state of the automatic wind. It picks a wind direction and speed over time.
class WindState {
public:
    virtual ~WindState() = default;

    bool _8;  // 0x08
    s32 _c;   // 0x0c
    f32 _10;  // 0x10
    f32 _14;  // 0x14
    f32 _18;  // 0x18
    f32 _1c;  // 0x1c
    f32 _20;  // 0x20
};
KSYS_CHECK_SIZE_NX150(WindState, 0x28);

// TODO
class WindMgr : public Job {
    SEAD_RTTI_OVERRIDE(WindMgr, Job)
public:
    WindMgr();
    ~WindMgr() override;

    JobType getType() const override { return JobType::Wind; }

    /// Returns the texture data that should be used for wind effects.
    nn::gfx::ResTextureData* getWindTexture();

private:
    void* mWind;                              // 0x20
    u8 mFlags;                                // 0x28
    f32 _2c;                                  // 0x2c
    f32 _30;                                  // 0x30
    sead::Vector3f _34;                       // 0x34
    sead::Vector3f _40;                       // 0x40
    f32 _4c;                                  // 0x4c
    f32 _50;                                  // 0x50
    f32 _54;                                  // 0x54
    f32 _58;                                  // 0x58
    f32 _5c;                                  // 0x5c
    f32 _60;                                  // 0x60
    s32 _64;                                  // 0x64
    f32 _68;                                  // 0x68
    f32 _6c;                                  // 0x6c
    WindState mWindState;                     // 0x70
    nn::gfx::ResTextureData mDefaultTexture;  // 0x98
};
KSYS_CHECK_SIZE_NX150(WindMgr, 0x138);

}  // namespace ksys::world
