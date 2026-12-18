#pragma once

#include "Game/Actor/Area/Action/actionFireObserveBase.h"

namespace ksys::chm {
class ElementInstance;
}  // namespace ksys::chm

namespace uking::action {

class AreaFireObserve : public FireObserveBase {
    SEAD_RTTI_OVERRIDE(AreaFireObserve, FireObserveBase)
public:
    explicit AreaFireObserve(const InitArg& arg);
    ~AreaFireObserve() override;

    void preObserve() override;
    bool observeElementMaybe(ksys::chm::ElementInstance* instance) override;
    void postObserve() override;

protected:
    /// Set while a fire element is near the area; drives the basic signal emitted by
    /// postObserve.
    // 0x50
    bool mIsObserved = false;
};
KSYS_CHECK_SIZE_NX150(AreaFireObserve, 0x58);

}  // namespace uking::action
