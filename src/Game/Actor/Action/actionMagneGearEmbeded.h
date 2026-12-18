#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class HingeCs;
class MagnesisGearEmbedCs;
}  // namespace ksys::phys

namespace xlink2 {
class HandleSLink;
}

namespace uking::action {

class MagneGearEmbeded : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MagneGearEmbeded, ksys::act::ai::Action)
public:
    explicit MagneGearEmbeded(const InitArg& arg);
    ~MagneGearEmbeded() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// The hinge constraint that attaches this gear to the object it drives.
    /* 0x20 */ ksys::phys::HingeCs* mHingeCs{};
    /// The cogwheel constraints that attach this gear to the actors that embed it.
    /* 0x28 */ ksys::phys::MagnesisGearEmbedCs* mGearCs[4]{};
    /// The handle of the "Roll" sound event that is played while the gear is turning.
    /* 0x48 */ xlink2::HandleSLink* mSoundHandle{};
};
KSYS_CHECK_SIZE_NX150(MagneGearEmbeded, 0x50);

}  // namespace uking::action
