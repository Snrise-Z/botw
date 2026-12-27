#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// PropertyIndex is a selector, not an XLink property ID. Only selector 0 is handled, for ID 27.
class SetXLinkProperty : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetXLinkProperty, ksys::act::ai::Behavior)
public:
    explicit SetXLinkProperty(const InitArg& arg);
    ~SetXLinkProperty() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mPropertyIndex{};
    /* 0x30 */ const f32* mValue{};
    /* 0x38 */ const f32* mResetValue{};
};
KSYS_CHECK_SIZE_NX150(SetXLinkProperty, 0x40);

}  // namespace uking::behavior
