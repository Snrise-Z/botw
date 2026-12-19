#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class SiteBossAttackRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossAttackRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossAttackRoot(const InitArg& arg);
    ~SiteBossAttackRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Switches to the bow child, or creates the weapon actor for @a equipWeapon in slot
    /// @a slot and waits for it to be created.
    void changeToBowOrCreateWeaponActor(int equipWeapon, int slot);
    /// Equips the weapon actor that was created for @a equipWeapon in slot 0.
    void equipCreatedWeapon(int equipWeapon);
    void changeToBowEquipped();
    void changeToSmallSwordEquipped();
    void changeToBigSwordEquipped();
    void changeToSpearEquipped();

    // static_param at offset 0x38
    const int* mEquipWeapon_s{};
    /// Handles for the weapon actors that are created while the weapon is being equipped.
    // 0x40
    sead::SafeArray<ksys::act::BaseProcHandle, 2> mWeaponHandles;
    /// Links to the created weapon actors.
    // 0x60
    sead::SafeArray<ksys::act::BaseProcLink, 2> mWeaponLinks;
};

KSYS_CHECK_SIZE_NX150(SiteBossAttackRoot, 0x80);

}  // namespace uking::ai
