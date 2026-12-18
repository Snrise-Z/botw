#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DrawnWeaponSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DrawnWeaponSelector, ksys::act::ai::Ai)
public:
    explicit DrawnWeaponSelector(const InitArg& arg);
    ~DrawnWeaponSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isFailed() const override;

protected:
    void calc_() override;

    /// Remembers the types of the weapons the actor currently has drawn in a bitmask; the bit for
    /// weapon type @a t is 1 << t.
    /// The body (0x7100373c14) has not been decompiled yet; only its signature is known.
    void calcDrawnWeaponMask(u32* mask) const;

    /// Equips the child that matches the weapons the actor has drawn.
    void changeChildByDrawnWeapon(ksys::act::ai::InlineParamPack* params);
};

}  // namespace uking::ai
