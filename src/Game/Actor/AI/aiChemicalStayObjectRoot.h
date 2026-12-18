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
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const bool* mIsCheckDelete_s{};
    /// Element states of the object's chemical element: bit 0 is set while the element is
    /// burning and bit 1 while an element state of type 3 is active on it. Updated by calc_ and
    /// read by shouldForceVanishMaybe.
    u8 mElementStates{};  // 0x40
};

}  // namespace uking::ai
