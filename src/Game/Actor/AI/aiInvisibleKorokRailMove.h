#pragma once

#include "Game/Actor/AI/aiKorokRailMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class InvisibleKorokRailMove : public KorokRailMove {
    SEAD_RTTI_OVERRIDE(InvisibleKorokRailMove, KorokRailMove)
public:
    explicit InvisibleKorokRailMove(const InitArg& arg);
    ~InvisibleKorokRailMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcOffsetFromPos(sead::Vector3f* offset, sead::Vector3f* pos) override;

    // 0xc0
    eft::Effect mSignEffect{};
};
KSYS_CHECK_SIZE_NX150(InvisibleKorokRailMove, 0xe0);

}  // namespace uking::ai
