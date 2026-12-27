#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetChemicalPowerBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetChemicalPowerBase, ksys::act::ai::Behavior)
public:
    ~SetChemicalPowerBase() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

protected:
    explicit SetChemicalPowerBase(const InitArg& arg);
    virtual void setChemicalPowerEnabled(bool enabled);

private:
    /* 0x28 */ const bool* mIsSetOn{};
    /* 0x30 */ const bool* mIsOnOffensive{};
};
KSYS_CHECK_SIZE_NX150(SetChemicalPowerBase, 0x38);

}  // namespace uking::behavior
