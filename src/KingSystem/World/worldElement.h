#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Chemical/chmElement.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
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

/// A small spark emitted by flint and similar sources.
class ElementSpark : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementSpark, chm::Element)
public:
    struct Params {
        f32 mRadius = 1.0f;  // 0x00
        f32 mLife = 15.0f;   // 0x04
    };

    struct InitArg {
        act::Actor* mActor;        // 0x00
        sead::Vector3f mPosition;  // 0x08
        Params mParams;            // 0x14
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x20);

    static ElementSpark* create(const InitArg& arg);
    ElementSpark(const InitArg& arg, sead::Heap* heap);
    ~ElementSpark() override;

private:
    phys::RigidBody* mRigidBody = nullptr;            // 0x48
    eft::Effect mEffect;                              // 0x50
    act::Actor* mActor = nullptr;                     // 0x70
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x78
    Params mParams;                                   // 0x84
};
KSYS_CHECK_SIZE_NX150(ElementSpark, 0x90);

/// An updraft column that lifts actors upwards.
class ElementUpdraft : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementUpdraft, chm::Element)
public:
    struct InitArg {
        phys::RigidBody* mRigidBody;  // 0x00
        f32 _8;                       // 0x08
        f32 _c;                       // 0x0c
        f32 _10;                      // 0x10
        f32 _14;                      // 0x14
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x18);

    ElementUpdraft(const InitArg& arg, sead::Heap* heap);
    ~ElementUpdraft() override;

private:
    u8 _48[8];                              // 0x48
    phys::RigidBody* mRigidBody = nullptr;  // 0x50
    f32 _58 = 0.0f;                         // 0x58
    f32 _5c = 0.0f;                         // 0x5c
    f32 _60 = 0.0f;                         // 0x60
    f32 _64 = 0.0f;                         // 0x64
    bool _68 = false;                       // 0x68
    bool _69 = false;                       // 0x69
    u8 _6a[6];                              // 0x6a
    xlink2::HandleELink mELink;             // 0x70
    xlink2::HandleSLink mSLink;             // 0x80
    aal::Shape* mShape = nullptr;           // 0x90
    f32 _98 = 0.0f;                         // 0x98
};
KSYS_CHECK_SIZE_NX150(ElementUpdraft, 0xa0);

/// A box-shaped wind region that can push actors around.
class ElementWindBox : public chm::Element {
    SEAD_RTTI_OVERRIDE(ElementWindBox, chm::Element)
public:
    ~ElementWindBox() override;
};

/// A pillar of fire used by sensor-expanding actions.
class FirePillar {
public:
    FirePillar();
    virtual ~FirePillar();

private:
    void* _8 = nullptr;                             // 0x08
    phys::RigidBody* mRigidBody = nullptr;          // 0x10
    f32 _18 = 0.0f;                                 // 0x18
    void* _20 = nullptr;                            // 0x20
    sead::Matrix34f mMtx = sead::Matrix34f::ident;  // 0x28
    f32 _58 = 1.0f;                                 // 0x58
    f32 _5c = 1.0f;                                 // 0x5c
    void* _60 = nullptr;                            // 0x60
    f32 _68 = 0.0f;                                 // 0x68
};
KSYS_CHECK_SIZE_NX150(FirePillar, 0x70);

/// A tornado managed by the chemical manager.
class Tornado {
public:
    Tornado();
    virtual ~Tornado();

private:
    void* _8 = nullptr;                     // 0x08
    phys::RigidBody* mRigidBody = nullptr;  // 0x10
    u8 _18[0x0c];                           // 0x18
    f32 _24 = 1.0f;                         // 0x24
    f32 _28 = 1.0f;                         // 0x28
    void* _30 = nullptr;                    // 0x30
    f32 _38 = 0.0f;                         // 0x38
    void* _40 = nullptr;                    // 0x40
    f32 _48 = 0.0f;                         // 0x48
    aal::Shape* mShape = nullptr;           // 0x50
};
KSYS_CHECK_SIZE_NX150(Tornado, 0x58);

/// A cylindrical updraft managed by the chemical manager.
class UpdraftCylinder {
public:
    UpdraftCylinder();
    virtual ~UpdraftCylinder();

private:
    void* _8 = nullptr;                     // 0x08
    phys::RigidBody* mRigidBody = nullptr;  // 0x10
    sead::Vector3f mPosition;               // 0x18
    f32 _24 = 1.0f;                         // 0x24
    f32 _28 = 1.0f;                         // 0x28
};
KSYS_CHECK_SIZE_NX150(UpdraftCylinder, 0x30);

}  // namespace world
}  // namespace ksys
