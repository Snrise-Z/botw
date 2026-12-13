#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SubAS : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SubAS, ksys::act::ai::Behavior)
public:
    explicit SubAS(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x38];
};
KSYS_CHECK_SIZE_NX150(SubAS, 0x60);

}  // namespace uking::behavior
