#pragma once

#include "Game/Actor/AI/aiAddCarried.h"
#include "Game/Actor/actBeamActorLink.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BeamosCarried : public AddCarried {
    SEAD_RTTI_OVERRIDE(BeamosCarried, AddCarried)
public:
    explicit BeamosCarried(const InitArg& arg);
    ~BeamosCarried() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // aitree_variable at offset 0x160
    void* mBeamActorLink_a{};
    /// The slot the beam actor link was acquired from; the link's reference is released on
    /// destruction.
    // 0x168
    BeamActorLink** mBeamActorLinkSlot{};
};
KSYS_CHECK_SIZE_NX150(BeamosCarried, 0x170);

}  // namespace uking::ai
