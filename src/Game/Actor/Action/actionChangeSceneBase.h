#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ChangeSceneBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ChangeSceneBase, ksys::act::ai::Action)
public:
    explicit ChangeSceneBase(const InitArg& arg);
    ~ChangeSceneBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sets up the event flow and the warp destination for the scene change.
    void initWarpEventFlow(const sead::SafeString& map_name, const sead::SafeString& pos_name);

    // dynamic_param at offset 0x20
    int* mStartType_d{};
    // dynamic_param at offset 0x28
    sead::SafeString mEvflName_d{};
    // dynamic_param at offset 0x38
    sead::SafeString mEntryPointName_d{};
    int mStartType{-1};  // 0x48
};
KSYS_CHECK_SIZE_NX150(ChangeSceneBase, 0x50);

}  // namespace uking::action

namespace uking {

/// Registers the event flow that has to be played to change the scene.
void setSceneChangeEventFlow(const sead::SafeString& event_flow_name,
                             const sead::SafeString& entry_point_name, s32 fade_type,
                             s32 start_type, bool is_stage_select);

}  // namespace uking
