#pragma once

#include "Game/Actor/AI/behaviorSetChemicalPowerBase.h"

namespace uking::behavior {

class SetChemicalOffensive : public SetChemicalPowerBase {
    SEAD_RTTI_OVERRIDE(SetChemicalOffensive, SetChemicalPowerBase)
public:
    explicit SetChemicalOffensive(const InitArg& arg);
    ~SetChemicalOffensive() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;
};
KSYS_CHECK_SIZE_NX150(SetChemicalOffensive, 0x38);

}  // namespace uking::behavior
