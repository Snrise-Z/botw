#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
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

/// Collects the process timing bars shown by the game's process meter.
class ProcessMeter : public IProcessMeter, public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ProcessMeter)
public:
    /// The kind of bar a measurement belongs to.
    enum class Type : s32;

    ProcessMeter();
    ~ProcessMeter() override;

    void measureProcessBegin(sead::CoreId core_id, const sead::SafeString& name,
                             const sead::Color4f& color) override;
    void measureProcessEnd(sead::CoreId core_id) override;
    void measureProcessBeginSystem(const sead::SafeString& name,
                                   const sead::Color4f& color) override;
    void measureProcessEndSystem() override;

    void calc();
    void measureBegin(const sead::SafeString& name, Type type);
    void measureEnd();
    void measureBeginSystem(const sead::SafeString& name, Type type);
    void measureEndSystem();
};

}  // namespace gsys
