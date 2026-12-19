#include "Game/Actor/AI/aiPriestBossFormation.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

// The sender is only ever destroyed as a member of this class; defining its destructor here
// keeps it visible to the inliner while still emitting the out-of-line destructor symbol.
MessageSenderPriestBossFormation::~MessageSenderPriestBossFormation() = default;

PriestBossFormation::PriestBossFormation(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mMessageSender(*mActor) {}

PriestBossFormation::~PriestBossFormation() = default;

bool PriestBossFormation::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBossFormation::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    if (auto* unit = getMetaAIUnit()) {
        if (mFormationId != unit->getFormationIdMaybe()) {
            mFormationPhase = 0;
            mFormationId = unit->getFormationIdMaybe();
        }
    } else {
        mFormationPhase = 0;
    }
}

// NON_MATCHING: codegen only. The original keeps the address of the message sender in a
// callee-saved register from before the spin lock until the message is sent; ours recomputes it
// from the AI pointer after the unit's actor has been acquired, which also saves one callee-saved
// register. The slot index, payload and recipient are identical.
void PriestBossFormation::leave_() {
    ksys::act::ai::Ai::leave_();

    if (auto* character_controller = getActor()->getCharacterController())
        character_controller->setContactNone();

    if (!getMetaAIUnit())
        return;

    if (getMetaAIUnit()->findEntryIndexByActor(getActor()) == 2 &&
        mFormationPhase != PhaseFinished) {
        auto* actor = getActor();
        mMessageSender.mPayload.mLock.lock();
        mMessageSender.mPayload.mSlot.mIndex = 5;
        mMessageSender.mPayload.mSlot.mLink.acquire(actor, false);
        mMessageSender.mPayload.mLock.unlock();

        ksys::act::ActorLinkConstDataAccess accessor;
        if (getMetaAIUnit()->acquireActor(&accessor))
            mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
    }
}

void PriestBossFormation::loadParams_() {
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossFormation::isChangeable() const {
    return true;
}

void PriestBossFormation::calc_() {
    auto* unit = getMetaAIUnit();
    if (!unit)
        return;

    auto* child = getCurrentChild();
    updateFormationPhase(unit);
    if (checkFormationStepFinished()) {
        notifyFormationStepFinished(unit);
        if (shouldChangeToWaitAfterStep())
            changeToWait();
    }

    if (isCurrentChild("陣形作成_現れる")) {
        sead::Vector3f appear_pos = sead::Vector3f::zero;
        if (!unit->getFormationPosMaybe(&appear_pos, unit->findEntryIndexByActor(getActor())))
            return;
        child->setDynamicParam(appear_pos, "AppearPosition");
        child->setDynamicParam(uking::act::getPlayerPosition(), "TargetPos");
    } else if (isCurrentChild("攻撃後")) {
        child->setDynamicParam(*uking::ai::getEnemyTargetCenterPos(getActor()), "TargetPos");
    }
}

void PriestBossFormation::setContactNoneOrEnableNPCLayer(bool set_contact_none) {
    auto* character_controller = getActor()->getCharacterController();
    if (!character_controller)
        return;

    if (set_contact_none)
        character_controller->setContactNone();
    else
        character_controller->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
}

void PriestBossFormation::updateFormationPhase(uking::act::PriestBossMetaAIUnit* unit) {
    if (!unit)
        return;

    const s32 phase = unit->getEntrySearchSlotState(unit->findEntryIndexByActor(getActor()));
    if (phase == mFormationPhase)
        return;

    mFormationPhase = phase;
    switch (phase) {
    case PhaseDisappear:
        changeToFormationDisappear();
        break;
    case PhaseAppear:
        changeToFormationAppear();
        break;
    case PhasePreAttack:
        changeToPreAttack();
        break;
    case PhaseAttack:
        changeToAttack();
        break;
    case PhaseCloneErase:
        changeToCloneErase();
        break;
    case PhaseAfterAttack:
        changeToAfterAttack();
        break;
    case PhaseFinished:
        setFinished();
        break;
    default:
        break;
    }
}

// NON_MATCHING: codegen only. The original keeps the address of the message sender in a
// callee-saved register from before the spin lock until the message is sent; ours recomputes it
// from the AI pointer after the unit's actor has been acquired. The slot index, payload and
// recipient are identical.
void PriestBossFormation::notifyFormationStepFinished(uking::act::PriestBossMetaAIUnit* unit) {
    if (!unit)
        return;

    // The original looks the entry index up here even though the result is unused.
    unit->findEntryIndexByActor(getActor());

    // Pre-attack and clone erase do not notify the boss.
    if (mFormationPhase < PhaseDisappear || mFormationPhase > PhaseAfterAttack)
        return;
    if (mFormationPhase == PhasePreAttack || mFormationPhase == PhaseCloneErase)
        return;

    // The slot index reported to the boss for each phase; the unreachable phases have no index.
    static const s32 sSlotIndexByPhase[] = {1, 2, -1, 3, -1, 4};
    const s32 slot_index = sSlotIndexByPhase[mFormationPhase - 1];

    auto* actor = getActor();
    mMessageSender.mPayload.mLock.lock();
    mMessageSender.mPayload.mSlot.mIndex = slot_index;
    mMessageSender.mPayload.mSlot.mLink.acquire(actor, false);
    mMessageSender.mPayload.mLock.unlock();

    ksys::act::ActorLinkConstDataAccess accessor;
    if (unit->acquireActor(&accessor))
        mMessageSender.sendMessage(*accessor.getMessageTransceiverId(), true);
}

bool PriestBossFormation::checkFormationStepFinished() {
    auto* child = getCurrentChild();
    if (!child)
        return false;

    const bool is_clone_erase = isCurrentChild("分身消す");
    const bool is_finished = child->isFinished() || child->isFailed();

    if (is_clone_erase)
        return is_finished || child->isChangeable();

    if (!is_finished)
        return false;

    if (isCurrentChild("攻撃")) {
        if (auto* character_controller = getActor()->getCharacterController())
            character_controller->setContactNone();
    }
    return true;
}

bool PriestBossFormation::shouldChangeToWaitAfterStep() {
    return mFormationPhase != PhaseDisappear;
}

void PriestBossFormation::changeToAttack() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target_pos;
    getFormationTargetPos(&target_pos);
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("攻撃", &pack);
}

void PriestBossFormation::changeToFormationDisappear() {
    changeChild("陣形作成_消える");
}

void PriestBossFormation::changeToFormationAppear() {
    auto* unit = getMetaAIUnit();
    if (!unit)
        return;

    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f appear_pos = sead::Vector3f::zero;
    unit->getFormationPosMaybe(&appear_pos, unit->findEntryIndexByActor(getActor()));
    pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
    pack.addVec3(appear_pos, "AppearPosition", -1);
    changeChild("陣形作成_現れる", &pack);
}

void PriestBossFormation::changeToPreAttack() {}

void PriestBossFormation::changeToWait() {
    changeChild("待機");
}

void PriestBossFormation::changeToCloneErase() {
    changeChild("分身消す");
}

void PriestBossFormation::changeToAfterAttack() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*uking::ai::getEnemyTargetCenterPos(getActor()), "TargetPos", -1);
    changeChild("攻撃後", &pack);
}

void PriestBossFormation::getFormationTargetPos(sead::Vector3f* out) {
    out->set(uking::act::getPlayerPosition());
    *out += sead::Vector3f(sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f), 0.0f,
                           sead::GlobalRandom::instance()->getF32Range(-1.0f, 1.0f));
}

s32 PriestBossFormation::getUnitNumber() {
    auto* unit = getMetaAIUnit();
    if (!unit)
        return -1;

    return unit->getFormationUnitNumber(unit->findEntryIndexByActor(getActor()));
}

}  // namespace uking::ai
