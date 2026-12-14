#pragma once

#include <basis/seadRawPrint.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/System/physLayerContactPointInfo.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Container/LockFreeQueue.h"
#include "KingSystem/Utils/Types.h"

class hkpEntity;

namespace ksys::phys {

class MotionAccessor;
class RigidBody;

class RigidBodyRequestMgr : public sead::hostio::Node {
    friend class RigidBody;

public:
    struct Config {
        float _0 = 0.6;
        float _4 = 0.7;
        float _8 = 1.25;
        float _c = 1.0;
        float _10 = 0.2;
        float _14 = 0.9;
        float _18 = 0.5;
        float _1c = 1.0;
        float _20 = 4.0;
        // 5000m/s (squared)
        float linear_velocity_threshold_sq = 2.5e7;

        static Config& get();
        static bool isLinearVelocityTooHigh(const sead::Vector3f& velocity);
        static void enableLinearVelocityChecks(bool enable);
    };

    RigidBodyRequestMgr();
    virtual ~RigidBodyRequestMgr();

    void init(sead::Heap* heap);

    // 0x0000007100fa6ac4
    void calc(ContactLayerType layer_type);
    void calc1(ContactLayerType layer_type, bool paused);

    bool pushRigidBody(ContactLayerType type, RigidBody* body);
    bool requestSuspendGravity(RigidBody* body, u8 type);
    void addEntityToWorld(ContactLayerType type, hkpEntity* entity);
    void removeEntityFromWorld(ContactLayerType type, hkpEntity* entity);
    // 0x0000007100fa6ebc
    void removeRigidBody(ContactLayerType type, RigidBody* body);

    bool pushConstraint(Constraint* constraint);
    void removeConstraint(Constraint* constraint);

    bool onMaxPositionExceeded(ContactLayerType layer_type, RigidBody* body);

    bool addImpulse(RigidBody* body_a, RigidBody* body_b, float impulse);

    bool registerMotionAccessor(MotionAccessor* accessor);
    bool deregisterMotionAccessor(MotionAccessor* accessor);

private:
    /// State used to gradually restore a rigid body's gravity factor after it was suspended
    /// with RigidBody::requestSuspendGravity.
    struct GravityRestoreEntry {
        RigidBody* body;      // 0x0
        u8 currentStep;       // 0x8
        u8 totalSteps;        // 0x9
        float gravityFactor;  // 0xc
    };
    KSYS_CHECK_SIZE_NX150(GravityRestoreEntry, 0x10);

    struct ImpulseEntry {
        RigidBody* body_a;
        RigidBody* body_b;
        float impulse_a;
    };
    KSYS_CHECK_SIZE_NX150(ImpulseEntry, 0x18);

    /// A water flow request handed to a rigid body's motion accessor so that the flow can be
    /// applied to it.
    struct WaterFlowEntry {
        sead::Vector3f flowDirection = sead::Vector3f::zero;  // 0x0
        u32 flags = 0x1000000;                                // 0xc
        sead::Vector3f pointPosition = sead::Vector3f::zero;  // 0x10
        RigidBody* body{};                                    // 0x20
        sead::Vector3f normal = sead::Vector3f::ey;           // 0x28
        float radius{};                                       // 0x34
        sead::Vector3f flowVelocity = sead::Vector3f::zero;   // 0x38
        float flowScale{};                                    // 0x44
    };
    KSYS_CHECK_SIZE_NX150(WaterFlowEntry, 0x48);

    struct PointCallback : LayerContactPointInfo::ContactCallback {
        explicit PointCallback(RigidBodyRequestMgr* mgr_) : mgr(mgr_) {}

        bool invoke(const LayerContactPointInfo::ContactEvent& event) override {
            return mgr->onWaterContact(event);
        }

        RigidBodyRequestMgr* mgr;
    };

    bool onWaterContact(const LayerContactPointInfo::ContactEvent& event);
    static void someFunction(void* arg);

    void processImpulseEntries();
    void processOobRigidBodyEntries(ContactLayerType layer_type);

    static constexpr int NumRigidBodyBuffers = 2;
    static constexpr int MaxNumImpulseEntries = 0x100;

    sead::SafeArray<util::LockFreeQueue<RigidBody>, NumRigidBodyBuffers> mRigidBodies1;
    /// Constraints to process. calc() moves them to mActiveConstraints after activating them.
    util::LockFreeQueue<Constraint> mConstraints;
    /// Constraints that were activated during calc(), pending finalisation.
    util::LockFreeQueue<Constraint> mActiveConstraints;
    /// Rigid bodies that are out of bounds.
    sead::SafeArray<util::LockFreeQueue<RigidBody>, NumRigidBodyBuffers> mOobRigidBodies;
    util::LockFreeQueue<ImpulseEntry> mImpulseEntries;
    util::LockFreeQueue<WaterFlowEntry> mWaterFlowEntries;
    util::LockFreeQueue<GravityRestoreEntry> mGravityRestoreEntries;
    /// Free gravity restore entries, backed by mGravityRestoreEntryPool.
    util::LockFreeQueue<GravityRestoreEntry> mFreeGravityRestoreEntries;
    sead::PtrArray<MotionAccessor> mMotionAccessors;
    sead::Buffer<ImpulseEntry> mImpulseEntriesPool;
    sead::Atomic<int> mNumActiveImpulseEntries;
    sead::Buffer<WaterFlowEntry> mWaterFlowEntryPool;
    sead::Atomic<u32> mNumAllocatedWaterFlowEntries;
    sead::Buffer<GravityRestoreEntry> mGravityRestoreEntryPool;
    u32 mNumEntitiesInWorld{};
    LayerContactPointInfo* mContactPoints{};
    sead::SafeArray<sead::CriticalSection, NumRigidBodyBuffers> mCriticalSections;
    sead::CriticalSection mCS;
    float _218 = 1.0;
    float _21c = 1.0 / 30.0;
    float _220 = 1.0 / 30.0;
    float _224 = 1.0 / 30.0;
    float _228 = 1.0 / 30.0;
    sead::Atomic<u32> _22c;
    u32 mWaterIceSubmatIdx{};
    u32 mWaterHotSubmatIdx{};
    u32 mWaterPoisonSubmatIdx{};
    PointCallback mCallback{this};
    sead::Delegate1Func<void*> mContactCallback{&RigidBodyRequestMgr::someFunction};
};
KSYS_CHECK_SIZE_NX150(RigidBodyRequestMgr, 0x260);

}  // namespace ksys::phys
