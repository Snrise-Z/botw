#pragma once

#include <container/seadBuffer.h>
#include <container/seadOrderedSet.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadEnum.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessDeferredJob.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

class AwarenessInstance;

class Awareness {
    SEAD_SINGLETON_DISPOSER(Awareness)

    Awareness() = default;
    virtual ~Awareness();

public:
    struct InitArg {
        int num_instances_max;
        int num_rigid_body_links_max;
        int num_rigid_body_links_ex_max;
    };

    bool init(const InitArg& arg, sead::Heap* heap);
    bool initBeforeStageGen();
    void setPaused(bool paused);
    void setEventActive(bool active);
    void calc();

private:
    friend class AwarenessInstance;

    /// Bits that control the awareness update state machine. The "started"/"resumed" bits are
    /// set when the corresponding state changes and consumed by the following update.
    SEAD_ENUM(Flag, SourceUpdated, Paused, PauseStarted, SkipUpdate, EventActive, EventStarted,
              Resumed)

    /// Queue of deferred jobs owned by the awareness system.
    struct DeferredJobQueue {
        virtual ~DeferredJobQueue() { finalize(); }
        void finalize();
        void calc();

        AwarenessDeferredJob* mJobHead{};
        AwarenessDeferredJob* mJobTail{};
    };

    struct TerrorFilter {
        bool operator<(const TerrorFilter& rhs) const { return target < rhs.target; }

        u32 flags;
        u32 target;
    };

    struct SensorFilter {
        bool operator<(const SensorFilter& rhs) const { return target < rhs.target; }

        u32 flags;
        u32 target;
    };

    struct SensorFilterBuffer {
        bool operator<(const SensorFilterBuffer& rhs) const { return target < rhs.target; }

        union Params {
            struct {
                int system;
                int sense;
                int sight;
                int worry;
                int hearing;
            };
            sead::SafeArray<int, 5> raw;
        };
        Params params;
        u32 target;
    };

    struct InstanceRef {
        AwarenessInstance* instance{};
    };

    struct Instances {
        ~Instances() { instances.freeBuffer(); }
        bool registerInstance(AwarenessInstance* instance);
        void deregisterInstance(AwarenessInstance* instance);
        void calc();
        void calcForEvent(bool checkEventFlags);
        AwarenessInstance*& get(int i) { return instances[i].instance; }
        AwarenessInstance*& operator[](int i) { return get(i); }

        sead::Buffer<InstanceRef> instances;
        int count = 0;
        int ticks = 0;
        sead::CriticalSection critical_section;
    };

    struct RigidBodyLink {
        BaseProcLink mProcLink;
        phys::RigidBody* mRigidBody{};
    };

    struct RigidBodyLinkEx {
        RigidBodyLinkEx() { mType = 0; }
        BaseProcLink mProcLink;
        u8 mType{};
        u32 mFlags{};
        phys::RigidBody* mRigidBody{};
    };

    struct RigidBodyLinks {
        void calc();

        sead::Buffer<RigidBodyLink> buffer;
        sead::Atomic<int> count;
    };

    struct RigidBodyLinksEx {
        void calc();

        sead::Buffer<RigidBodyLinkEx> buffer;
        sead::Atomic<int> count;
    };

    void finalize();
    bool loadSystemData();

    bool checkFlag(Flag flag) const { return (1u << flag) & mFlags.getDirect(); }
    void setFlag(Flag flag) { mFlags.setBit(flag); }
    void resetFlag(Flag flag) { mFlags.resetBit(flag); }

    Instances mInstances;
    RigidBodyLinks mRigidBodyLinks;
    RigidBodyLinksEx mRigidBodyLinksEx;
    DeferredJobQueue mDeferredJobs;
    sead::OrderedSet<TerrorFilter> mTerrorFilters;
    sead::OrderedSet<SensorFilter> mSensorFilters;
    sead::OrderedSet<SensorFilterBuffer> mSensorFilterBuffers;
    sead::BitFlag8 mFlags;
    sead::Heap* mHeap{};
};
KSYS_CHECK_SIZE_NX150(Awareness, 0x138);

}  // namespace ksys::act
