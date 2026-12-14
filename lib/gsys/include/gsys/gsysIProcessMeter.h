#pragma once

#include <gfx/seadColor.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>

namespace gsys {

/// Interface used by the game to report per-core process timings to the process meter.
class IProcessMeter {
public:
    virtual void measureProcessBegin(sead::CoreId core_id, const sead::SafeString& name,
                                     const sead::Color4f& color) = 0;
    virtual void measureProcessEnd(sead::CoreId core_id) = 0;
    virtual void measureProcessBeginSystem(const sead::SafeString& name,
                                           const sead::Color4f& color) = 0;
    virtual void measureProcessEndSystem() = 0;
    virtual ~IProcessMeter() = default;
};

}  // namespace gsys
