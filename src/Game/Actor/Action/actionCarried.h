#pragma once

#include "Game/Actor/actCarriedDataConstraint.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class Carried : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(Carried, ksys::act::ai::Action)
public:
    explicit Carried(const InitArg& arg);
    ~Carried() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool isTooFarFromParent() const;
    virtual bool getParentBoneMtx(sead::Matrix34f* mtx, const sead::SafeString& bone_name) const;
    virtual ksys::act::ModelBindInfo* getModelBindInfo();
    virtual void setupModelBindInfo();
    virtual void setBindMtx(const sead::Matrix34f& mtx);
    virtual bool waitsForLiftOffsetBeforeHold() const;

    // static_param at offset 0x20
    const int* mBindType_s{};
    // static_param at offset 0x28
    const float* mFailDistance_s{};
    // static_param at offset 0x30
    const bool* mIsCreateItem_s{};
    // static_param at offset 0x38
    const bool* mIsRecoverCharCtrlAxis_s{};
    // static_param at offset 0x40
    const bool* mIsUseConstraint_s{};
    // static_param at offset 0x48
    const bool* mIsOnBaseLink_s{};
    // static_param at offset 0x50
    const bool* mIsChangeable_s{};
    // static_param at offset 0x58
    sead::SafeString mHoldOnXLinkKey_s{};

    /* 0x68 */ u32 mCarriedState{};
    /* 0x70 */ ksys::act::ModelBindInfo mModelBindInfo;
    /* 0x110 */ act::CarriedDataConstraint mConstraint;
};
KSYS_CHECK_SIZE_NX150(Carried, 0x168);

}  // namespace uking::action
