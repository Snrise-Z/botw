#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetAttensionASEvent : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetAttensionASEvent, ksys::act::ai::Behavior)
public:
    explicit SetAttensionASEvent(const InitArg& arg);
    ~SetAttensionASEvent() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ sead::SafeString mAttKey;
    /* 0x38 */ bool mEnabled{};
};
KSYS_CHECK_SIZE_NX150(SetAttensionASEvent, 0x40);

}  // namespace uking::behavior
