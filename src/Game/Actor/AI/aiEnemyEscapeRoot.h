#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyEscapeRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyEscapeRoot, ksys::act::ai::Ai)
public:
    explicit EnemyEscapeRoot(const InitArg& arg);
    ~EnemyEscapeRoot() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    void changeToEscapeTurnChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyEscapeRoot, 0x40);

}  // namespace uking::ai
