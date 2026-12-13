#pragma once

#include "Game/Actor/Action/actionNavMeshMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class NavMeshFly : public NavMeshMoveBase {
    SEAD_RTTI_OVERRIDE(NavMeshFly, NavMeshMoveBase)
public:
    explicit NavMeshFly(const InitArg& arg);
    ~NavMeshFly() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void playMoveAS() override;

    // static_param at offset 0xa8
    sead::SafeString mASName_s{};
    // 0xb8
    ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(NavMeshFly, 0xc0);

}  // namespace uking::action
