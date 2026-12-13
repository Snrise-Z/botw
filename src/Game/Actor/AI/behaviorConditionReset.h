#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class ConditionReset : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ConditionReset, ksys::act::ai::Behavior)
public:
    explicit ConditionReset(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;
    void onChangeChild() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(ConditionReset, 0x40);

}  // namespace uking::behavior
