#pragma once

#include <container/seadSafeArray.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>
#include "KingSystem/Mii/miiNetfp1.h"
#include "KingSystem/Mii/miiNetfp2.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::mii {

/// Parameters describing the "netfp" Mii face data, used to build corrected face parameters.
class Netfp : public agl::utl::IParameterIO, public sead::hostio::Node {
public:
    Netfp();
    ~Netfp() override;

private:
    /// Object holding a single fixed value. Not registered with the parameter list.
    struct RootObj : agl::utl::IParameterObj {
        agl::utl::Parameter<f32> mValue; // 0x30
    };

    agl::utl::ParameterObj mEyebrow;  // 0x1d8
    agl::utl::ParameterObj mEye;      // 0x208
    agl::utl::ParameterObj mNose;     // 0x238
    agl::utl::ParameterObj mMouth;    // 0x268
    agl::utl::ParameterObj mMustache; // 0x298
    agl::utl::ParameterObj mBody;     // 0x2c8

    Netfp1 mEyebrowAdjust;  // 0x2f8
    Netfp1 mEyeAdjust;      // 0x5a0
    Netfp1 mNoseAdjust;     // 0x848
    Netfp1 mMouthAdjust;    // 0xaf0
    Netfp1 mMustacheAdjust; // 0xd98
    Netfp1 mBodyAdjust;     // 0x1040

    agl::utl::ParameterObj mSclera; // 0x12e8
    agl::utl::ParameterObj mIris;   // 0x1318

    agl::utl::Parameter<f32> mScleraTransYRate; // 0x1348
    agl::utl::Parameter<f32> mScleraTransXRate; // 0x1368
    agl::utl::Parameter<f32> mIrisTransYRate;   // 0x1388
    agl::utl::Parameter<f32> mIrisTransXRate;   // 0x13a8

    agl::utl::ParameterObj mHylia;   // 0x13c8
    agl::utl::ParameterObj mKorogu;  // 0x13f8
    agl::utl::ParameterObj mGoron;   // 0x1428
    agl::utl::ParameterObj mShiekah; // 0x1458
    agl::utl::ParameterObj mGerudo;  // 0x1488
    agl::utl::ParameterObj mZora;    // 0x14b8
    agl::utl::ParameterObj mRito;    // 0x14e8

    sead::SafeArray<Netfp2, 28> mBodyRotate; // 0x1518

    agl::utl::ParameterObj mHair; // 0x6918

    // 132 "Rotate_C" parameters followed by 7 "Rotate_B" ones.
    sead::SafeArray<agl::utl::Parameter<sead::Vector3f>, 139> mHairRotate; // 0x6948

    agl::utl::ParameterObj mHat; // 0x7f00

    agl::utl::Parameter<sead::Vector3f> mHatRotateC[5]; // 0x7f30

    RootObj mRoot; // 0x7ff8
};
KSYS_CHECK_SIZE_NX150(Netfp, 0x8048);

}  // namespace ksys::mii
