#pragma once

#include <gsys/gsysMaterialAccessKeyEx.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GolemPartsSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GolemPartsSelect, ksys::act::ai::Ai)
public:
    explicit GolemPartsSelect(const InitArg& arg);
    ~GolemPartsSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    inline bool isMaterialVisible(const gsys::MaterialAccessKeyEx& handle) const;
    inline void changeTo(const char* name);

    // static_param at offset 0x38
    sead::SafeString mArmRModelMatrialName_s{};
    // static_param at offset 0x48
    sead::SafeString mArmLModelMatrialName_s{};
    // 0x58
    gsys::MaterialAccessKeyEx mArmLModelAccessKey;
    // 0x90
    gsys::MaterialAccessKeyEx mArmRModelAccessKey;
};
KSYS_CHECK_SIZE_NX150(GolemPartsSelect, 0xc8);

}  // namespace uking::ai
