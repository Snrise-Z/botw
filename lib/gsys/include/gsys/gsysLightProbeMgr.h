#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

class LightProbeMgr {
public:
    /// Storage for the spherical harmonics probes of a box probe volume.
    class SHDataBuffer : public agl::utl::IParameterObj {
    public:
        SHDataBuffer();
        ~SHDataBuffer() override;

        agl::utl::Parameter<u32> mType;              // 0x030
        agl::utl::Parameter<u32> mMaxShDataNum;      // 0x050
        agl::utl::Parameter<u32> mUsedDataNum;       // 0x070
        agl::utl::Parameter<u32> mPerProbeFloatNum;  // 0x090
        agl::utl::ParameterBuffer<f32> mDataBuffer;  // 0x0b0
    };
    KSYS_CHECK_SIZE_NX150(SHDataBuffer, 0xd8);

    /// Index storage for the spherical harmonics probes of a box probe volume.
    class SHIndexBuffer : public agl::utl::IParameterObj {
    public:
        SHIndexBuffer();
        ~SHIndexBuffer() override;

        agl::utl::Parameter<u32> mType;               // 0x030
        agl::utl::Parameter<u32> mUsedIndexNum;       // 0x050
        agl::utl::Parameter<u32> mMaxIndexNum;        // 0x070
        agl::utl::ParameterBuffer<u32> mIndexBuffer;  // 0x090
    };
    KSYS_CHECK_SIZE_NX150(SHIndexBuffer, 0xb8);
};

}  // namespace gsys
