#pragma once

#include "Game/Actor/AI/aiAddCarriedBase.h"
#include "Game/Actor/actBoneOffsetActorBind.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddNodeNodeCarried : public AddCarriedBase {
    SEAD_RTTI_OVERRIDE(AddNodeNodeCarried, AddCarriedBase)
public:
    explicit AddNodeNodeCarried(const InitArg& arg);
    ~AddNodeNodeCarried() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    act::BoneOffsetActorBind* getModelBindInfo() override;
    void initModelBindInfo() override;
    void setModelBindOffsetMtx(const sead::Matrix34f& mtx) override;
    bool shouldWaitForLiftOffset() const override;

protected:
    /* 0xc0 */ act::BoneOffsetActorBind mModelBindInfo;
    // static_param at offset 0x138
    sead::SafeString mMyNode_s{};
    // static_param at offset 0x148
    const sead::Vector3f* mNodeRotOffset_s{};
};
KSYS_CHECK_SIZE_NX150(AddNodeNodeCarried, 0x150);

}  // namespace uking::ai
