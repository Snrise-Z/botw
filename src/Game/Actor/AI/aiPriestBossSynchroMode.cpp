#include "Game/Actor/AI/aiPriestBossSynchroMode.h"

#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

PriestBossSynchroMode::PriestBossSynchroMode(const InitArg& arg) : PriestBoss(arg) {}

PriestBossSynchroMode::~PriestBossSynchroMode() = default;

bool PriestBossSynchroMode::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

// NON_MATCHING: pure codegen difference. In the attack type 2 branch the compiler emits the two
// independent zero-initialisations of the state and the weapon buffer index in the opposite order.
// Every call, branch and stored value is identical.
void PriestBossSynchroMode::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);

    auto* unit = getPriestBossMetaAIUnit();
    if (!unit) {
        changeChild(4);
        mState = 4;
    } else {
        // Pick the synchro mode state that matches the unit's current synchro attack and the
        // weapon buffer index the boss has to equip for it. Attack type 2 uses no weapon, and the
        // boss unequips its weapon while it has nothing to do (state 4).
        const s32 attack_type = unit->getSynchroAttackTypeMaybe();
        const s32 search_kind = unit->getSearchKind();

        s32 state;
        s32 equip_weapon_buf_index;
        if (attack_type == 2) {
            state = 0;
            equip_weapon_buf_index = 0;
        } else {
            switch (attack_type) {
            case 3:
                state = 2;
                break;
            case 1:
                state = search_kind == 1 ? 1 : 3;
                break;
            default:
                state = 4;
                break;
            }
            equip_weapon_buf_index = state == 4 ? -1 : 1;
        }

        *mEquipWeaponBufIndex_a = equip_weapon_buf_index;
        changeChild(PriestBossSynchroModeState_text(state));
        mState = state;

        const s32 entry_index = unit->findEntryIndexByActor(mActor);
        mActor->getActorFlags2().change(ksys::act::Actor::ActorFlag2::Invisible,
                                        unit->isEntryFlagSet(entry_index));
    }

    *mReturnFromBananaMode_a = false;
}

// NON_MATCHING: pure codegen difference. The compiler swaps the stack slots it uses for the
// temporaries that hold the tested flag index, so the two flag tests read and write different
// frame offsets. Every call, branch and stored value is identical.
void PriestBossSynchroMode::calc_() {
    auto* child = getCurrentChild();
    auto* unit = getPriestBossMetaAIUnit();
    if (!child || !unit)
        return;

    // Bit 11 of the unit's flags is set by
    // PriestBossMetaAIRoot::notifyUnitAndEntriesOnPlayerValueChange when the player value is above
    // epsilon; the boss waits in the meantime and does not pick a new state.
    using Flag = uking::act::PriestBossMetaAIUnit::Flag;
    if (mState != 4 && unit->mFlags.isOnBit(Flag(11))) {
        changeChild(PriestBossSynchroModeState_text(4));
        mState = 4;
    }

    if (child->isFinished() || child->isFailed()) {
        if (unit->mFlags.isOnBit(Flag(11)))
            return;

        const s32 entry_index = unit->findEntryIndexByActor(mActor);
        const s32 search_slot_state = unit->getEntrySearchSlotState(entry_index);
        if (search_slot_state != 0 && search_slot_state != 7) {
            const s32 attack_type = unit->getSynchroAttackTypeMaybe();
            const s32 search_kind = unit->getSearchKind();

            s32 state;
            s32 equip_weapon_buf_index;
            if (attack_type == 2) {
                state = 0;
                equip_weapon_buf_index = 0;
            } else {
                switch (attack_type) {
                case 3:
                    state = 2;
                    break;
                case 1:
                    state = search_kind == 1 ? 1 : 3;
                    break;
                default:
                    state = 4;
                    break;
                }
                equip_weapon_buf_index = state == 4 ? -1 : 1;
            }

            *mEquipWeaponBufIndex_a = equip_weapon_buf_index;
            changeChild(PriestBossSynchroModeState_text(state));
            mState = state;
        }
    }

    PriestBoss::calc_();
}

void PriestBossSynchroMode::leave_() {
    PriestBoss::leave_();
}

void PriestBossSynchroMode::loadParams_() {
    PriestBoss::loadParams_();
    getAITreeVariable(&mEquipWeaponBufIndex_a, "EquipWeaponBufIndex");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

}  // namespace uking::ai
