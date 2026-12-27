#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::sdw {

/// The projected shadow texture and its animated texture transform.
class ProjectionShadow : public sead::hostio::Node, public utl::IParameterIO {
public:
    /// The projection shadow's parameter object. It forwards the post-read callback to the
    /// parameter IO that owns it.
    class Parameter : public agl::utl::IParameterObj {
    public:
        explicit Parameter(agl::utl::IParameterIO* param_io) : mParamIO(param_io) {}

    protected:
        void postRead_() override;

    private:
        agl::utl::IParameterIO* mParamIO;  // 0x30
    };

    ProjectionShadow();
    ~ProjectionShadow() override;

    const sead::Matrix34f& resetBiasMatrix();
    const sead::Matrix34f& updateBiasMatrix(f32 step);
    void postRead_() override;

private:
    void updateWrapMode_();
    void updateFilter_(bool trilinear);
    void resetAnimation_();
    void calcBiasMatrix_();

    TextureSampler mTextureSampler;   // 0x1d8
    sead::Matrix34f mBiasMatrix;      // 0x348
    sead::Vector2f mAnimTranslation;  // 0x378
    f32 mAnimRotation;                // 0x380
    sead::Vector2f mSwingOffset;      // 0x384
    sead::Vector2f mSwingPhase;       // 0x38c

public:
    Parameter mParamObj;  // 0x398

private:
    utl::Parameter<sead::Vector2f> mBiasScale;          // 0x3d0
    utl::Parameter<sead::Vector2f> mAnimTransVelocity;  // 0x3f0
    utl::Parameter<s32> mSwingCycleX;                   // 0x410
    utl::Parameter<s32> mSwingCycleY;                   // 0x430
    utl::Parameter<sead::Vector2f> mSwingAmplitude;     // 0x450
    utl::Parameter<sead::Vector2f> mBiasTranslation;    // 0x470
    utl::Parameter<f32> mAnimRotationSpeed;             // 0x490
    utl::Parameter<f32> mBiasRotation;                  // 0x4b0
    utl::Parameter<bool> mRepeat;                       // 0x4d0
    bool mUseTrilinear;                                 // 0x4f0
    f32 mBiasRotationDegrees;                           // 0x4f4
    f32 mAnimRotationSpeedDegrees;                      // 0x4f8
};

KSYS_CHECK_SIZE_NX150(ProjectionShadow, 0x500);

}  // namespace agl::sdw
