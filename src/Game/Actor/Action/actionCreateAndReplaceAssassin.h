#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CreateAndReplaceAssassin : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CreateAndReplaceAssassin, ksys::act::ai::Action)
public:
    explicit CreateAndReplaceAssassin(const InitArg& arg);
    ~CreateAndReplaceAssassin() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool hasPreDeleteCb() override;
    void onPreDelete() override;

protected:
    void calc_() override;

    /// Selects the assassin name and weapon, then creates the replacement actor.
    bool doInit();

    // dynamic_param at offset 0x20
    sead::Vector3f* mOffset_d{};
    // 0x28
    ksys::act::Actor* mCreatedActor{};
    // 0x30
    bool mReplaced{};
};
KSYS_CHECK_SIZE_NX150(CreateAndReplaceAssassin, 0x38);

}  // namespace uking::action
