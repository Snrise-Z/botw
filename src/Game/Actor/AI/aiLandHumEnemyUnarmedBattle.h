#pragma once

#include <container/seadObjList.h>
#include "Game/Actor/AI/aiNavMove.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class LandHumEnemyUnarmedBattle : public NavMove {
    SEAD_RTTI_OVERRIDE(LandHumEnemyUnarmedBattle, NavMove)
public:
    explicit LandHumEnemyUnarmedBattle(const InitArg& arg);
    ~LandHumEnemyUnarmedBattle() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// A pool of the awareness sources of the weapons the enemy may pick up.
    /// The sources are copies of the sources the enemy is aware of, so the list owns its nodes
    /// in an inline buffer, which is why it extends the list to store the buffer right after it.
    class WeaponCandidateList : public sead::ObjList<ksys::act::AwarenessSource> {
    public:
        /// The maximum number of weapon candidates the enemy tracks at once.
        static constexpr s32 cMaxNumCandidates = 8;

        WeaponCandidateList() { setBuffer(cMaxNumCandidates, mWork); }

    private:
        /// The size of one list node: an awareness source followed by the list node.
        static constexpr s32 cNodeSize =
            sizeof(ksys::act::AwarenessSource) + sizeof(sead::ListNode);
        /// The storage for the list nodes.
        u8 mWork[cMaxNumCandidates * cNodeSize];
    };
    KSYS_CHECK_SIZE_NX150(WeaponCandidateList, 0x630);

    /// Makes @a link the weapon the enemy is going for and registers it on the enemy, which
    /// remembers the weapons it has searched for so it does not search for them again.
    void setSearchedWeapon(const ksys::act::BaseProcLink& link) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            enemy->removeSearchedWeaponLink(mSearchedWeaponLink);
            enemy->addSearchedWeaponLink(link);
        }
        mSearchedWeaponLink = link;
    }

    /// Looks for a weapon to pick up, either among the weapons the enemy is aware of or, if it
    /// is not aware of any, among the pickable weapons near it, and makes the AI move towards
    /// the best one that can be reached.
    /// @return whether the pickup target was updated.
    bool updateWeaponPickupTarget();

    // static_param at offset 0x68
    const int* mEquipItemSearchIdx_s{};
    // static_param at offset 0x70
    const int* mLostTimer_s{};
    // static_param at offset 0x78
    const float* mSearchWeaponDist_s{};
    // static_param at offset 0x80
    const float* mSearchBaseWeaponDist_s{};
    // static_param at offset 0x88
    const float* mSearchObjectDist_s{};
    // static_param at offset 0x90
    const float* mSearchWeaponTargetDist_s{};
    // static_param at offset 0x98
    const float* mSearchBowTargetDist_s{};
    // static_param at offset 0xa0
    const float* mGrabCheckRadius_s{};
    // static_param at offset 0xa8
    const float* mItemChaseableSpd_s{};
    // static_param at offset 0xb0
    const sead::Vector3f* mAttOffset_s{};
    // static_param at offset 0xb8
    const bool* mCanGrabHeavy_s{};
    // static_param at offset 0xc0
    const int* mRepathTime_s{};
    // static_param at offset 0xc8
    const float* mExplosivesAvoidDist_s{};
    // static_param at offset 0xd0
    const float* mExplosivesAvoidSpeed_s{};
    // static_param at offset 0xd8
    const float* mExplosivesAvoidAng_s{};
    // static_param at offset 0xe0
    const float* mLostVMin_s{};
    // static_param at offset 0xe8
    const float* mLostVMax_s{};
    // static_param at offset 0xf0
    const float* mLostRange_s{};
    // static_param at offset 0xf8
    const float* mOnCoHitAllowGrabAngle_s{};
    // dynamic_param at offset 0x100
    sead::Vector3f* mTargetPos_d{};
    /// The weapon the enemy is currently going for.
    /* 0x108 */ ksys::act::BaseProcLink mSearchedWeaponLink;
    /* 0x118 */ u8 _118[0x38];
    /// The weapons the enemy can pick up; an empty list means the search found nothing yet.
    /* 0x150 */ WeaponCandidateList mWeaponCandidates;
    /* 0x780 */ u8 _780[0x20];
};
KSYS_CHECK_SIZE_NX150(LandHumEnemyUnarmedBattle, 0x7a0);

/// Collects the pickable weapons the enemy is aware of into the candidate list of @a battle.
/// @return whether any candidate was collected.
/// The body (0x7100471414) has not been decompiled yet; only its signature is known.
bool collectPickableWeaponsFromAwareness(LandHumEnemyUnarmedBattle* battle);

/// Collects the pickable weapons near the enemy into the candidate list of @a battle.
/// @return whether any candidate was collected.
/// The body (0x71004717fc) has not been decompiled yet; only its signature is known.
bool collectNearbyPickableWeapons(LandHumEnemyUnarmedBattle* battle);

}  // namespace uking::ai
