#pragma once

#include "KingSystem/ActorSystem/AS/asSelectorBase.h"

namespace ksys::as {

/// Selector that dispatches on the value returned by IntSelector.
class Selector : public SelectorBase {
    SEAD_RTTI_OVERRIDE(Selector, SelectorBase)
public:
    Selector();

    bool m9(const InitArg& arg, res::ASResource* resource, f32 value) override;
    void m12(const InitArg& arg, res::ASResource* resource, f32 value) override;
    f32 m18() override;
    bool m32() override;
    virtual void m38();
    virtual s32 m39();
};

}  // namespace ksys::as
