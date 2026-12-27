#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {
class Shape;
}

namespace ksys {

namespace act {
class Actor;
}

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

/// A directional wind or gust element emitted by wind weapons.
class ElementDirectionalWindOrGust : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementDirectionalWindOrGust, chm::Element)
public:
    struct Params {
        f32 mRadius = 1.0f;  // 0x00
        f32 mScale = 0.0f;   // 0x04
        f32 mRange = 10.0f;  // 0x08
        f32 _c = 0.0f;       // 0x0c
        f32 _10 = 30.0f;     // 0x10
        f32 mHeight = 5.0f;  // 0x14
        f32 _18 = 50.0f;     // 0x18
        u8 mFlags = 1;       // 0x1c
    };

    struct InitArg {
        act::Actor* mActor;         // 0x00
        sead::Vector3f mPosition;   // 0x08
        sead::Vector3f mDirection;  // 0x14
        Params mParams;             // 0x20
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x40);

    static ElementDirectionalWindOrGust* create(const InitArg& arg);
    ElementDirectionalWindOrGust(const InitArg& arg, sead::Heap* heap);
    ~ElementDirectionalWindOrGust() override;

    bool isDynamicElement() override;
    bool hasWindInfluence() override;
    u32 getPowerLevel() override;

private:
    void doEmitSLink();
    void updateSLink();

    phys::RigidBody* mRigidBody = nullptr;  // 0x48
    /// Whether the effect link (ELink) should currently be emitted; `mParams` flag bit 3
    /// suppresses it.
    bool mShouldEmitELink = false;  // 0x50
    u8 _51[7];                      // 0x51
    xlink2::HandleELink mELink;     // 0x58
    xlink2::HandleSLink mSLink;     // 0x68
    /// Whether the sound link (SLink) should currently be emitted; `mParams` flag bit 5
    /// suppresses it.
    bool mShouldEmitSLink = false;  // 0x78
    u8 _79[7];                      // 0x79
    aal::Shape* mShape = nullptr;   // 0x80

    /// Whether the sound is positioned on `mShape` instead of the element's own position.
    bool mUseShapeForSound = false;                   // 0x88
    u8 _89[7];                                        // 0x89
    act::Actor* mActor = nullptr;                     // 0x90
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x98
    sead::Vector3f mDirection = sead::Vector3f::ex;   // 0xa4
    Params mParams;                                   // 0xb0
    u8 _d0[0xe] = {};                                 // 0xd0
    u8 _de[2];                                        // 0xde
    sead::Vector3f mBasisX = sead::Vector3f::ex;      // 0xe0
    sead::Vector3f mBasisY = sead::Vector3f::ey;      // 0xec
    sead::Vector3f mPoints[5];                        // 0xf8
    u32 _134;                                         // 0x134
};
KSYS_CHECK_SIZE_NX150(ElementDirectionalWindOrGust, 0x138);

/// Allocates and registers an ElementDirectionalWindOrGust in `world`.
ElementDirectionalWindOrGust*
createElementDirectionalWindOrGust(chm::World* world,
                                   const ElementDirectionalWindOrGust::InitArg& arg);

}  // namespace world
}  // namespace ksys
