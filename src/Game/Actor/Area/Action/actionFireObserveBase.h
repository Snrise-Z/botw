#pragma once

#include "Game/Actor/actChemicalElementObserver.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FireObserveBase : public ksys::act::ai::Action, public uking::act::ChemicalElementObserver {
    SEAD_RTTI_OVERRIDE(FireObserveBase, ksys::act::ai::Action)
public:
    explicit FireObserveBase(const InitArg& arg);
    ~FireObserveBase() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(FireObserveBase, 0x50);

}  // namespace uking::action
