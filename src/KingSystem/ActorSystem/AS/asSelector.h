#pragma once

#include "KingSystem/ActorSystem/AS/asSelectorBase.h"

namespace ksys::as {

/// Selector that dispatches on the value returned by select().
class Selector : public SelectorBase {
    SEAD_RTTI_OVERRIDE(Selector, SelectorBase)
public:
    Selector();

    /// Selects a child with select() and starts it.
    bool start(const InitArg& arg, res::ASResource* resource, f32 value) override;
    /// Selects a child with select() and stores the frame on that child's slot.
    void applyFrame(const InitArg& arg, res::ASResource* resource, f32 value) override;
    /// Returns the progress of the child selected with select().
    f32 getFrameProgress() override;
    /// Selects a child with select() and evaluates that child's bone animation.
    bool calcBoneMatrix() override;
    /// Hook called once the selected child is known; the base implementation does nothing.
    virtual void applySelection();
    /// Returns the index of the child element to play, or -1 if none is selected; the base
    /// implementation returns -1.
    virtual s32 select();
};

}  // namespace ksys::as
