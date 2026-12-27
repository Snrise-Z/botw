#pragma once

#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class TerrainCalcCenter : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TerrainCalcCenter, ksys::act::ai::Action)
public:
    explicit TerrainCalcCenter(const InitArg& arg);
    ~TerrainCalcCenter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mlevel_d{};
    // dynamic_param at offset 0x28
    int* mtype_d{};
    // dynamic_param at offset 0x30
    int* mmeshReso_d{};
    // dynamic_param at offset 0x38
    sead::Vector3f* mpos_d{};

    enum class CenterFlag : u32 {
        Enabled = 1 << 0,
        SettingsRestored = 1 << 1,
        FirstCenterUpdate = 1 << 2,
    };
    sead::TypedBitFlag<CenterFlag> mCenterFlags{};
};
KSYS_CHECK_SIZE_NX150(TerrainCalcCenter, 0x48);

}  // namespace uking::action
