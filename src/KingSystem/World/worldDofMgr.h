#pragma once

#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::world {

// TODO
class DofMgr : public Job {
    SEAD_RTTI_OVERRIDE(DofMgr, Job)
public:
    DofMgr();
    ~DofMgr() override;

    JobType getType() const override { return JobType::Dof; }

    void reset();
    void calcEntryJob();

protected:
    void init_(sead::Heap* heap) override {}
    void calc_() override {}

private:
    friend class Manager;

    /// Sets up the depth of field parameters.
    void initParams();

    s32 mDefaultDofTimer;   // 0x20
    float mDefaultDofDist;  // 0x24
    float mDefaultDofF;     // 0x28
    float mDefaultDofBlur;  // 0x2c

    agl::utl::Parameter<float> mDefaultDist;  // 0x30
    agl::utl::Parameter<float> mDefaultF;     // 0x50
    agl::utl::Parameter<float> mDefaultBlur;  // 0x70
    agl::utl::Parameter<float> mRemainsDist;  // 0x90
    agl::utl::Parameter<float> mRemainsF;     // 0xb0
    agl::utl::Parameter<float> mRemainsBlur;  // 0xd0
    float mFocusDist;                         // 0xf0
    agl::utl::Parameter<float> mLockOnF;      // 0xf8
    agl::utl::Parameter<float> mLockOnBlur;   // 0x118
    agl::utl::ParameterObj mDofMgrParamObj;   // 0x138

    float mFocusDistLerp;                  // 0x168
    float mFocusDistLerpStep;              // 0x16c
    bool mIsLockOnFocus;                   // 0x170
    float mLockOnBlurFactor;               // 0x174
    float mPrevLockOnBlur;                 // 0x178
    float mRandomOffset;                   // 0x17c
    bool mUseDefaultDof;                   // 0x180
    bool mIndirectEnable;                  // 0x181
    float mDepthNear;                      // 0x184
    float mDepthFar;                       // 0x188
    float mIndirectRotateCoef;             // 0x18c
    float mRandomScaleA;                   // 0x190
    float mRandomScaleB;                   // 0x194
    float mBlurAmplitude;                  // 0x198
    sead::Vector2f mIndirectTextureTrans;  // 0x19c
    sead::Vector2f mIndirectTextureScale;  // 0x1a4
    float mCurrentDist;                    // 0x1ac
    float mCurrentFovy;                    // 0x1b0
    float mCurrentF;                       // 0x1b4
    float mLockOnDepthNear;                // 0x1b8
    float mLockOnBlurDefault;              // 0x1bc
};
KSYS_CHECK_SIZE_NX150(DofMgr, 0x1c0);

}  // namespace ksys::world
