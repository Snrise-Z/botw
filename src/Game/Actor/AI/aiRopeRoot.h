#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class RopeBase;
}

namespace uking::ai {

class RopeRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RopeRoot, ksys::act::ai::Ai)
public:
    explicit RopeRoot(const InitArg& arg);
    ~RopeRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const int* mRopeFlag_m{};
    // map_unit_param at offset 0x40
    const bool* mRopeAlwaysUpdateRigidParam_m{};
    // 0x48
    ksys::act::BaseProcLink mRopeLink;
    // 0x58
    ksys::act::RopeBase* mRopeActor{};
};

KSYS_CHECK_SIZE_NX150(RopeRoot, 0x60);

}  // namespace uking::ai
