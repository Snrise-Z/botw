#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/System/actRearmingAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CommonPickedItem : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CommonPickedItem, ksys::act::ai::Ai)
public:
    explicit CommonPickedItem(const InitArg& arg);
    ~CommonPickedItem() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateAttClients();
    virtual void disableAllAttClients();
    virtual const sead::SafeString& getAttClientNameMaybe();
    virtual void updateNoticeDoAttClient();
    virtual void changeToNormalChild();

    void resetPickedItemLink();
    void changeToMainButtonChild();

    // static_param at offset 0x38
    const bool* mCanGetOnBurning_s{};
    // static_param at offset 0x40
    const bool* mIsControlNoticeDo_s{};
    // static_param at offset 0x48
    sead::SafeString mGetAttKeyName_s{};
    // map_unit_param at offset 0x58
    const bool* mIsPlayerPut_m{};
    // map_unit_param at offset 0x60
    sead::SafeString mDropTable_m{};
    // map_unit_param at offset 0x70
    sead::SafeString mDropActor_m{};
    // aitree_variable at offset 0x80
    int* mGetNumLeft_a{};
    // 0x88
    uking::act::RearmingAttentionBinder mAttentionBinder;
    // 0xc8
    s32 mNumLeft{};
    // 0xd0
    sead::Buffer<sead::FixedSafeString<64>> mGetActorNames{};
    // 0xe0
    s32 mNumRepeat{};
};
KSYS_CHECK_SIZE_NX150(CommonPickedItem, 0xe8);

}  // namespace uking::ai
