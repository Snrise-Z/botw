#pragma once

#include "Game/Actor/AI/behaviorSetChemicalPowerBase.h"

namespace uking::behavior {

class SetEnemyChemicalPower : public SetChemicalPowerBase {
    SEAD_RTTI_OVERRIDE(SetEnemyChemicalPower, SetChemicalPowerBase)
public:
    explicit SetEnemyChemicalPower(const InitArg& arg);
    ~SetEnemyChemicalPower() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

protected:
    void setChemicalPowerEnabled(bool enabled) override;
};
KSYS_CHECK_SIZE_NX150(SetEnemyChemicalPower, 0x38);

}  // namespace uking::behavior
