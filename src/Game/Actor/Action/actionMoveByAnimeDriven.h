#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {
class ASList;
}

namespace uking::action {

class MoveByAnimeDriven : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoveByAnimeDriven, ksys::act::ai::Action)
public:
    explicit MoveByAnimeDriven(const InitArg& arg);
    ~MoveByAnimeDriven() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void calc_() override;
    /// Returns the animation key selected by this action (0x71000972a0).
    virtual const char* getASName();
    /// Applies the animation's motion to the character controller (0x71001e9364).
    virtual void applyAnimDrivenMotion();

    // static_param at offset 0x20
    const bool* mIsChangeable_s{};
    // static_param at offset 0x28
    const bool* mIsIgnoreSameAS_s{};
    // static_param at offset 0x30
    sead::SafeString mASKeyName_s{};
    // static_param at offset 0x40
    sead::SafeString mTargetBoneName_s{};

    bool mIsBoneAttached = false;

private:
    bool attachTargetBone_(ksys::as::ASList* as_list);
};
KSYS_CHECK_SIZE_NX150(MoveByAnimeDriven, 0x58);

}  // namespace uking::action
