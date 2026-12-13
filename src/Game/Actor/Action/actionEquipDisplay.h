#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class EquipDisplay : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EquipDisplay, ksys::act::ai::Action)
public:
    explicit EquipDisplay(const InitArg& arg);
    ~EquipDisplay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x20
    ksys::act::BaseProcLink mLink;
    // 0x30
    ksys::act::BaseProcHandle mHandle;
    // 0x40
    bool mIsInitialized = false;
    // static_param at offset 0x48
    sead::SafeString mSwordEquipNode_s{};
    // static_param at offset 0x58
    sead::SafeString mLSwordEquipNode_s{};
    // static_param at offset 0x68
    sead::SafeString mSpearEquipNode_s{};
    // static_param at offset 0x78
    sead::SafeString mBowEquipNode_s{};
    // static_param at offset 0x88
    sead::SafeString mShieldEquipNode_s{};
    // map_unit_param at offset 0x98
    const int* mEquipStandSlot_m{};
    // map_unit_param at offset 0xa0
    sead::SafeString mEquipStandNode_m{};
    // aitree_variable at offset 0xb0
    void* mEquipDisplayChild_a{};
};
KSYS_CHECK_SIZE_NX150(EquipDisplay, 0xb8);

}  // namespace uking::action
