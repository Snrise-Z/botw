#pragma once

#include "Game/Actor/Action/actionForkTrgEmitChmFieldBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkASTrgEmitChmFieldPos : public ForkTrgEmitChmFieldBase {
    SEAD_RTTI_OVERRIDE(ForkASTrgEmitChmFieldPos, ForkTrgEmitChmFieldBase)
public:
    explicit ForkASTrgEmitChmFieldPos(const InitArg& arg);
    ~ForkASTrgEmitChmFieldPos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool getEmitMtx(sead::Matrix34f* mtx) override;

    // static_param at offset 0xa8
    const sead::Vector3f* mOffsetPos_s{};
};

KSYS_CHECK_SIZE_NX150(ForkASTrgEmitChmFieldPos, 0xb0);

}  // namespace uking::action
