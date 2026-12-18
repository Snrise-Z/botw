#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChemicalStayObjectRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ChemicalStayObjectRoot, ksys::act::ai::Ai)
public:
    explicit ChemicalStayObjectRoot(const InitArg& arg);
    ~ChemicalStayObjectRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Returns whether the element of the actor's chemical object asks for the actor to be
    /// forcibly vanished: bit 1 of the chemical's vanish flags is checked while the element
    /// state is 2, and bit 2 of its status flags while the material has attribute bit 15 set.
    /// Only meaningful when the chemical object exists.
    virtual bool shouldForceVanishMaybe();

protected:
    // static_param at offset 0x38
    const bool* mIsCheckDelete_s{};
    /// State of the actor's chemical element as observed by calc_: bit 0 records whether the
    /// element state is 2 (the element is burning) and bit 1 whether the material of the
    /// element has attribute bit 15 set. Updated by calc_ and read by shouldForceVanishMaybe.
    u8 mElementStates{};  // 0x40
};

}  // namespace uking::ai
