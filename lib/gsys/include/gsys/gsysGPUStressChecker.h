#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
namespace fctr {

/// Monitors the GPU frame time and provides the current measured stress values.
///
/// This class is part of the agl library and is declared here (instead of in lib/agl) because
/// lib/agl is a read-only submodule. Only the fields used by gsys::GPUStressAnalyzer::calc are
/// modelled.
class GPUStressChecker {
public:
    /// Per-view stress tracking data.
    struct View {
        u32 _00;         // 0x00
        f32 mValue;      // 0x04
        void* mRecords;  // 0x08
        s32 mCapacity;   // 0x10
        s32 mIndex;      // 0x14
        s32 mValid;      // 0x18
        u32 _1c;         // 0x1c
    };

    static GPUStressChecker* instance() { return sInstance; }

    u8 _08[0x20];      // 0x08 (singleton disposer and other state)
    View mViews[2];    // 0x28
    u32 _68;           // 0x68
    u32 mViewLimit;    // 0x6c
    s32 mCurrentView;  // 0x70
    u8 _74[0x2c];      // 0x74

private:
    virtual ~GPUStressChecker();

    static GPUStressChecker* sInstance;
};
KSYS_CHECK_SIZE_NX150(GPUStressChecker, 0xa0);

}  // namespace fctr
}  // namespace agl
