#pragma once

#include "KingSystem/ActorSystem/AS/asSelectorBase.h"

namespace ksys::as {

/// Selector that dispatches on the value returned by IntSelector.
class Selector : public SelectorBase {
    SEAD_RTTI_OVERRIDE(Selector, SelectorBase)
public:
    Selector();

    bool start(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void applyFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    f32 getFrameProgress() override;
    bool calcBoneMatrix() override;
    virtual void applySelection();
    virtual s32 select();
};

}  // namespace ksys::as
