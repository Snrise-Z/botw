#pragma once

#include "Game/Actor/Action/actionGanonThrowTornado.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GanonThrowMultiTornado : public GanonThrowTornado {
    SEAD_RTTI_OVERRIDE(GanonThrowMultiTornado, GanonThrowTornado)
public:
    explicit GanonThrowMultiTornado(const InitArg& arg);
    ~GanonThrowMultiTornado() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    ksys::act::BaseProcLink& getTornadoPartsActor(s32 index) const override;
    const sead::Vector3f* getTornadoSpawnOffset(s32 index) const override;

protected:
    void calc_() override;

    // static_param at offset 0x90
    const sead::Vector3f* mAppearOffset1_s{};
    // dynamic_param at offset 0x98
    sead::SafeString mThrowPartsName1_d{};
};
KSYS_CHECK_SIZE_NX150(GanonThrowMultiTornado, 0xa8);

}  // namespace uking::action
