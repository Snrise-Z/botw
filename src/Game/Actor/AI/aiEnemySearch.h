#pragma once

#include <container/seadObjList.h>
#include "Game/Actor/AI/aiNavMove.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class EnemySearch : public NavMove {
    SEAD_RTTI_OVERRIDE(EnemySearch, NavMove)
public:
    explicit EnemySearch(const InitArg& arg);
    ~EnemySearch() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Called when no weapon could be found; the base implementation fails the AI.
    virtual void onNoWeaponFound();
    /// Makes the AI look around; the base implementation finishes the AI.
    virtual void changeToLookAround();
    /// Returns whether @a link refers to a weapon the actor is allowed to equip.
    virtual bool canEquipWeapon(const ksys::act::BaseProcLink& link);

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

    /// Collects the weapons the enemy is aware of and can pick up into mWeaponCandidates.
    /// @return whether any candidate was collected.
    /// The body (0x71003b884c) has not been decompiled yet; only its signature is known.
    bool collectWeaponCandidates();

    friend bool collectFilteredWeaponCandidates(EnemySearch* search);

    /// Looks for a weapon to pick up among the weapons the enemy is aware of, and makes the AI
    /// move towards the best one that can be reached.
    /// @return whether the pickup target was updated.
    bool updateWeaponPickupTarget();

    /// Makes @a link the weapon the enemy is going for and registers it on the enemy, which
    /// remembers the weapons it has searched for so it does not search for them again.
    void setSearchedWeapon(const ksys::act::BaseProcLink& link) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            enemy->removeSearchedWeaponLink(mSearchedWeaponLink);
            enemy->addSearchedWeaponLink(link);
        }
        mSearchedWeaponLink = link;
    }

    /// The weapon the enemy is currently going for.
    /* 0x68 */ ksys::act::BaseProcLink mSearchedWeaponLink;
    /// The weapons the enemy can pick up; an empty list means the search found nothing yet.
    /* 0x78 */ WeaponCandidateList mWeaponCandidates;
    /* 0x6a8 */ u8 _6a8[0x10];
    // static_param at offset 0x6b8
    const int* mEquipItemSearchIdx_s{};
    // static_param at offset 0x6c0
    const int* mRepathTime_s{};
    // static_param at offset 0x6c8
    const float* mSearchDist_s{};
    // static_param at offset 0x6d0
    const float* mSearchAng_s{};
    // static_param at offset 0x6d8
    const bool* mIsUseSight_s{};
    // static_param at offset 0x6e0
    const float* mLineReachableWeaponDist_s{};
};
KSYS_CHECK_SIZE_NX150(EnemySearch, 0x6e8);

/// Collects the weapons the enemy is aware of that the search criteria based on the enemy's
/// equipment filters let through into the candidate list of @a search.
/// @return whether any candidate was collected.
/// The body (0x71003b8b64) has not been decompiled yet; only its signature is known.
bool collectFilteredWeaponCandidates(EnemySearch* search);

}  // namespace uking::ai
