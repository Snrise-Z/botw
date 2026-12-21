#pragma once

#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

class hkpCollidable;
class hkpShape;
struct hkpShapeRayCastInput;
struct hkpShapeRayCastOutput;
struct hkpWorldRayCastInput;
struct hkpWorldRayCastOutput;

namespace ksys::map {
class Object;
}

namespace ksys::phys {

struct ActorInfo;
class StaticCompoundRigidBodyGroup;
class LayerMaskBuilder;
class Phantom;
class RigidBody;
class SystemGroupHandler;

class RayCast {
    SEAD_RTTI_BASE(RayCast)
public:
    enum class NormalCheckingMode {
        /// Only accept hits on the front face of a surface.
        FrontFace = 0,
        /// Only accept hits on the back face of a surface.
        BackFace = 1,
        DoNotCheck = 2,
    };

    using RigidBodyHitCallback = sead::IDelegate1<phys::RigidBody*>;

    RayCast(SystemGroupHandler* group_handler, GroundHit ground_hit);
    virtual ~RayCast();

    virtual void onRigidBodyHit(RigidBody* body) {}

    void reset();
    void resetCastResult();

    void enableLayer(ContactLayer layer);
    void disableLayer(ContactLayer layer);
    void setLayers(const LayerMaskBuilder& builder);
    bool isLayerEnabled(ContactLayer layer) const;

    void setGroundHit(GroundHit ground_hit);
    GroundHit getGroundHit() const;

    void setSystemGroupHandler(SystemGroupHandler* group_handler) { mGroupHandler = group_handler; }

    void setIgnoredGroundHit(GroundHit ground_hit);
    /// Whether collidables that use a ground hit mask should be ignored by the query mask.
    void setIgnoreGroundHitMask(bool value);
    void setNormalCheckingMode(NormalCheckingMode mode) { mNormalCheckingMode = mode; }

    void setStart(const sead::Vector3f& start);
    void setEnd(const sead::Vector3f& end);
    void setStartAndEnd(const sead::Vector3f& start, const sead::Vector3f& end);
    void setStartAndDisplacement(const sead::Vector3f& start, const sead::Vector3f& displacement);
    void setStartAndDisplacementScaled(const sead::Vector3f& start,
                                       const sead::Vector3f& displacement,
                                       float displacement_scale);

    /// @warning Only up to 4 groups can be ignored.
    bool addIgnoredGroup(SystemGroupHandler* group_handler);
    void setRigidBody(RigidBody* body);

    void setCallback(RigidBodyHitCallback* callback) { mRigidBodyHitCallback = callback; }
    RigidBodyHitCallback* getCallback() const { return mRigidBodyHitCallback; }

    bool worldRayCast(ContactLayerType layer_type);
    bool shapeRayCast(RigidBody* rigid_body);
    bool phantomRayCast(Phantom* phantom);

    void getHitPosition(sead::Vector3f* position) const;
    const MaterialMask& getMaterialMask() const { return mMaterialMask; }
    bool getHitTriangleNormal(sead::Vector3f* normal, const hkpShape* hit_shape,
                              u32 shape_key) const;
    const sead::Vector3f& getHitNormal() const { return mHitNormal; }
    void getHitNormal(sead::Vector3f* normal) const;
    // TODO: rename
    // 0x0000007100fc4844
    void getUnkVectors(sead::Vector3f* unk1, sead::Vector3f* unk2, sead::Vector3f* unk3) const;
    bool getHitTriangleNormal(sead::Vector3f* normal) const;

    bool hasHit() const { return mHasHit; }
    /// Returns whether the ray cast hit the rigid body that was specified with setRigidBody.
    bool hasHitSpecifiedRigidBody() const { return mHasHitSpecifiedRigidBody; }
    /// Returns whether the ray cast has been processed and a result is available.
    bool isCasted() const { return mCasted == 1; }

    const sead::Vector3f& getStart() const { return mFrom; }
    const sead::Vector3f& getEnd() const { return mTo; }

protected:
    auto& getLayerMask(ContactLayerType type) { return mLayerMasks[int(type)]; }
    auto& getLayerMask(ContactLayerType type) const { return mLayerMasks[int(type)]; }

    void worldRayCastImpl(hkpWorldRayCastOutput* output, ContactLayerType layer_type);
    void shapeRayCastImpl(hkpWorldRayCastOutput* output, RigidBody* body);
    void phantomRayCastImpl(hkpWorldRayCastOutput* output, Phantom* phantom);

    void updateStaticCompoundObjectInfo(const hkpWorldRayCastOutput& output);

    void fillCastInput(hkpWorldRayCastInput& input, ContactLayerType layer_type);
    void fillCastInput(hkpShapeRayCastInput& input, ContactLayerType layer_type);
    u32 getFilterInfo(ContactLayerType layer_type, u32 layer_mask) const;

    void preCast();
    bool postCast(const hkpWorldRayCastOutput& output);
    void updateHitInformation(const hkpWorldRayCastOutput& output);

    sead::Vector3f mFrom = sead::Vector3f::zero;
    sead::Vector3f mTo = sead::Vector3f::zero;
    SystemGroupHandler* mGroupHandler{};
    GroundHit mGroundHit{};
    /// No decompiled code reads or writes this field; kept to preserve the layout.
    u32 _2c;
    bool mHasHit;
    sead::Vector3f mHitNormal;
    float mHitFraction;
    const hkpCollidable* mHitCollidable;
    u32 mHitShapeKey;
    bool mHasHitSpecifiedRigidBody;
    StaticCompoundRigidBodyGroup* mHitBodyGroup{};
    map::Object* mHitMapObject;
    sead::SafeArray<sead::BitFlag32, NumContactLayerTypes> mLayerMasks{};
    /// 0 while no cast result is available, 1 once a cast has completed.
    sead::Atomic<u32> mCasted;
    NormalCheckingMode mNormalCheckingMode;
    MaterialMask mMaterialMask;
    RigidBody* mRigidBody{};
    /// Set while a cast is being processed so the request manager does not reuse this object.
    sead::Atomic<bool> mCastInProgress;
    /// Whether the body group and map object of the hit static compound should be resolved.
    bool mResolveHitObject{};
    bool mIgnoreGroundHitMask{};
    sead::FixedPtrArray<SystemGroupHandler, 4> mIgnoredGroups;
    RigidBodyHitCallback* mRigidBodyHitCallback{};
    GroundHit mIgnoredGroundHit = GroundHit::Ignore;
};
KSYS_CHECK_SIZE_NX150(RayCast, 0xe0);

/// Enables the contact layers that ground ray casts are expected to hit.
void enableGroundLayersForRayCast(RayCast* cast);

/// Enables the contact layers a ray cast should hit to detect objects, characters and terrain.
void enableGroundAndCharacterLayersForRayCast(RayCast* cast);

/// Sets @a cast up so that it starts slightly behind @a position and travels 200 units in the
/// global direction set up by the game (the origin is pushed back further for larger @a index).
void setRayCastFromPositionAlongGlobalDirection(RayCast* cast, const sead::Vector3f& position,
                                                s32 index);

}  // namespace ksys::phys
