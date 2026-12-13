#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetBasicThrownEnemyDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetBasicThrownEnemyDCCallback, ksys::act::ai::Behavior)
public:
    explicit SetBasicThrownEnemyDCCallback(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;

private:
    /* 0x28 */ u8 _28[0x78];
};
KSYS_CHECK_SIZE_NX150(SetBasicThrownEnemyDCCallback, 0xa0);

}  // namespace uking::behavior
