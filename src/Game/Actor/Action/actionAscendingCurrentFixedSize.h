#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionAscendingCurrent.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AscendingCurrentFixedSize : public AscendingCurrent {
    SEAD_RTTI_OVERRIDE(AscendingCurrentFixedSize, AscendingCurrent)
public:
    explicit AscendingCurrentFixedSize(const InitArg& arg);
    ~AscendingCurrentFixedSize() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getCurrentSize(sead::Vector3f* out) override;
    void getCurrentMtx(sead::Matrix34f* out) override;

    // static_param at offset 0x80
    const bool* mDisableInDemo_s{};
    // static_param at offset 0x88
    const sead::Vector3f* mSize_s{};
};
KSYS_CHECK_SIZE_NX150(AscendingCurrentFixedSize, 0x90);

}  // namespace uking::action
