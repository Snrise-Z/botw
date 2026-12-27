#pragma once

#include <container/seadBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSensorParam;

/// Base class of the awareness sensors. Owns the sources the sensor has perceived.
class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)

public:
    virtual ~AwarenessSensor();

    virtual bool getParam(AwarenessSensorParam* param) = 0;
    /// Copies the original parameters without applying the sensor and weather scales.
    virtual bool getUnscaledParam(AwarenessSensorParam* param) = 0;
    virtual bool setParam(const AwarenessSensorParam* param) = 0;

    virtual bool allocJobs(s32 capacity, sead::Heap* heap);
    virtual void freeJobs();
    virtual void initSensor();
    virtual bool hasPendingJobs() const;
    virtual bool cancelPendingJobs();
    virtual void detectSource(AwarenessSource* source, const sead::Vector3f& source_pos,
                              const sead::Matrix34f& sensor_mtx, const sead::Matrix34f& source_mtx,
                              const sead::Vector3f& sight_pos, const sead::Vector3f& target_pos,
                              f32 strength, bool skip_visibility_check) = 0;
    virtual void processJobs();
    virtual f32 getMaxRadius() const = 0;
    virtual s32 calcNoticeDelay(f32 strength, f32 distance) const;
    virtual u8* getAlertFlags();
    /// Unlike clearSources(), this does not discard sources waiting for their notice delay.
    virtual void clearPerceivedSources();

    AwarenessSourcePool& getSourcePool() { return mSourcePool; }
    const AwarenessSourcePool& getSourcePool() const { return mSourcePool; }

    bool isEnabled() const { return mEnabled; }
    void setEnabled(bool enabled) { mEnabled = enabled; }

    /// Destroys all sources and resets the per-sense state.
    void clearSources() {
        mSourcePool.clear();
        mNumPendingSources = 0;
    }

protected:
    explicit AwarenessSensor(s32 sensor_index);
    f32 getEffectiveScale() const;

private:
    struct PendingSource {
        // The allocator constructs the source first, then initializes its tracking matrix to
        // identity and clears the notice level, strength and distance.
        PendingSource();

        AwarenessSource mSource;
        f32 mFramesUntilNotice{sead::Mathf::maxNumber()};
        bool mUpdated{};
    };
    KSYS_CHECK_SIZE_NX150(PendingSource, 0xb8);

    /* 0x08 */ AwarenessSourcePool mSourcePool;
    /* 0x28 */ sead::Buffer<PendingSource> mPendingSources;
    /* 0x38 */ s32 mSensorIndex;
    /* 0x3c */ s32 mNumPendingSources{};
    /* 0x40 */ u8 _40[0x48 - 0x40];

public:
    /// Reset by prey AI when entering the escape state.
    /* 0x48 */ u32 mNoiseLevel{};

private:
    /* 0x4c */ f32 mScale{};
    /* 0x50 */ bool mEnabled{};
};
KSYS_CHECK_SIZE_NX150(AwarenessSensor, 0x58);

}  // namespace ksys::act
