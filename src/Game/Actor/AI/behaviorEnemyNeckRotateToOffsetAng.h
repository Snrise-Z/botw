#pragma once

#include "Game/Actor/AI/behaviorEnemyNeckRotate.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class EnemyNeckRotateToOffsetAng : public EnemyNeckRotate {
    SEAD_RTTI_OVERRIDE(EnemyNeckRotateToOffsetAng, EnemyNeckRotate)
public:
    explicit EnemyNeckRotateToOffsetAng(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x38 */ u8 _38[0x8];
};
KSYS_CHECK_SIZE_NX150(EnemyNeckRotateToOffsetAng, 0x40);

}  // namespace uking::behavior
