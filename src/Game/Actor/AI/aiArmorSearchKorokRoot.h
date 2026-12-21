#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ArmorSearchKorokRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ArmorSearchKorokRoot, ksys::act::ai::Ai)
public:
    explicit ArmorSearchKorokRoot(const InitArg& arg);
    ~ArmorSearchKorokRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Looks for Korok objects near the actor and sets mFound/mFoundPos accordingly.
    void searchNearbyKorokObjects();

    // static_param at offset 0x38
    const float* mSearchKorokDis_s{};
    // static_param at offset 0x40
    const float* mSearchRefreshFrame_s{};

    /// Whether the last search found a Korok object.
    /* 0x48 */ bool mFound{};
    /// Whether the Korok object that was found is close enough for the effect to be kept alive.
    /* 0x49 */ bool mFoundKorokIsNear{};
    /// Time since the last search, in frames at 30 fps; mSearchRefreshFrame_s is in the same unit.
    /* 0x4c */ f32 mSearchTimer{};
    /// Position of the Korok object that was found.
    /* 0x50 */ sead::Vector3f mFoundPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(ArmorSearchKorokRoot, 0x60);

}  // namespace uking::ai
