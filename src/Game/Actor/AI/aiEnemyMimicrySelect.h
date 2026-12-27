#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyMimicrySelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyMimicrySelect, ksys::act::ai::Ai)
public:
    explicit EnemyMimicrySelect(const InitArg& arg);
    ~EnemyMimicrySelect() override;

    bool isChangeable() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    enum class MaterialState : u8 {
        Applied = 0,
        Failed = 1,
        Pending = 0xff,
    };

    void changeToNormal(ksys::act::ai::InlineParamPack* params);
    void syncCharacterControllerTransformToActor();

    // map_unit_param at offset 0x38
    const bool* mIsMimicry_m{};
    // aitree_variable at offset 0x40
    int* mMimicryMaterial_a{};
    // aitree_variable at offset 0x48
    bool* mIsStartResetMimicry_a{};
    MaterialState mMaterialState{MaterialState::Pending};
};
KSYS_CHECK_SIZE_NX150(EnemyMimicrySelect, 0x58);

}  // namespace uking::ai
