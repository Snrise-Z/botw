#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

class OcclusionMgr {
public:
    OcclusionMgr() = default;
    virtual ~OcclusionMgr() = default;

    /// 0x7101056868: starts the occlusion update timer and marks the level as active.
    void requestUpdate();

private:
    // 0x8 .. 0x70
    u8 _8[0x68]{};

public:
    // 0x70
    f32 mOcclusionLevel{};
};

}  // namespace ksys::snd
