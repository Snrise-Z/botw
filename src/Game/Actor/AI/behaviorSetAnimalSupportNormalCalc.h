#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetAnimalSupportNormalCalc : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetAnimalSupportNormalCalc, ksys::act::ai::Behavior)
public:
    explicit SetAnimalSupportNormalCalc(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x20];
};
KSYS_CHECK_SIZE_NX150(SetAnimalSupportNormalCalc, 0x48);

}  // namespace uking::behavior
