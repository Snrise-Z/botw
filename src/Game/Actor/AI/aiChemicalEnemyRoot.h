#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ChemicalEnemyRoot : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(ChemicalEnemyRoot, EnemyRoot)
public:
    explicit ChemicalEnemyRoot(const InitArg& arg);
    ~ChemicalEnemyRoot() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Starts or resets the color AS named by ColorASName depending on the state of the actor's
    /// chemical element.
    void updateColorAS();

    /// Whether no color AS may be playing: the actor's chemical element exists, the material of the
    /// element has the attribute bits 3 and 8 set, the element is not ignited and its energy
    /// density has dropped to zero.
    bool isColorASDepleted() const;

    // static_param at offset 0x1d8
    const bool* mIsElementNoHit_s{};
    // static_param at offset 0x1e0
    const bool* mIsElectricWater_s{};
    // static_param at offset 0x1e8
    sead::SafeString mColorASName_s{};
    /// Whether a color AS is configured, i.e. whether ColorASName is not empty. Set by enter_.
    /* 0x1f8 */ bool mHasColorAS{};
    /// Whether the color AS is currently applied. Updated by updateColorAS.
    /* 0x1f9 */ bool mIsColorASPlaying{};
};
KSYS_CHECK_SIZE_NX150(ChemicalEnemyRoot, 0x200);

}  // namespace uking::ai
