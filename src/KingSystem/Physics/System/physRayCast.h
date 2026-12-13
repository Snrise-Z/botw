#pragma once

#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Physics/physMaterialMask.h"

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
        FrontFace = 0,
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

    void setIgnoredGroundHit(GroundHit ground_hit);
    void setGroundHitTypeMask(bool value);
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
    /// Returns whether the ray cast has been processed and a result is available.
    bool isCasted() const { return mCastStatus == 1; }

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
    /// 0 while the ray cast has not produced a result, 1 once a result is available.
    sead::Atomic<u32> mCastStatus;
    NormalCheckingMode mNormalCheckingMode;
    MaterialMask mMaterialMask;
    RigidBody* mRigidBody{};
    /// Set while a cast is in progress so the request manager does not reuse this instance.
    sead::Atomic<bool> mIsCasting;
    /// Whether the body group and map object should be looked up for static compound hits.
    bool mUpdateStaticCompoundObjectInfo{};
    /// Whether the query collision mask sets the ground hit type mask flag.
    bool mGroundHitTypeMask{};
    sead::FixedPtrArray<SystemGroupHandler, 4> mIgnoredGroups;
    RigidBodyHitCallback* mRigidBodyHitCallback{};
    GroundHit mIgnoredGroundHit = GroundHit::Ignore;
};

}  // namespace ksys::phys
