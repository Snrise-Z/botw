#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class NeckParamChange : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckParamChange, ksys::act::ai::Behavior)
public:
    explicit NeckParamChange(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x78];
};
KSYS_CHECK_SIZE_NX150(NeckParamChange, 0xa0);

}  // namespace uking::behavior
