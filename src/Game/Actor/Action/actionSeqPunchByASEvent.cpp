#include "Game/Actor/Action/actionSeqPunchByASEvent.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

SeqPunchByASEvent::SeqPunchByASEvent(const InitArg& arg)
    : ActionWithAS(arg), mASEvents(getActor()) {}

SeqPunchByASEvent::~SeqPunchByASEvent() = default;

bool SeqPunchByASEvent::init_(sead::Heap* heap) {
    return ActionWithAS::init_(heap);
}

void SeqPunchByASEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionWithAS::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mASEvents.mAttackPower = getAttackPower();
    mASEvents.mAttackAttr = getAttackAttr();
}

void SeqPunchByASEvent::leave_() {
    StopBase::leave_();
    removeAtkBodiesFromASEvents(&mASEvents);
}

// NON_MATCHING: the parameter addresses and the key string are kept in fewer callee-saved registers
// (the compiler recomputes the AttackIntensity address instead of hoisting it), so the stack frame
// is smaller. All calls and constants are identical. Codegen only.
void SeqPunchByASEvent::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mIsHammer_s, "IsHammer");
    getStaticParam(&mASName_s, "ASName");
}

void SeqPunchByASEvent::calc_() {
    ActionWithAS::calc_();
    updateAtkBodiesFromASHoldEvents(&mASEvents);
}

int SeqPunchByASEvent::getAttackAttr() {
    int attr;
    switch (*mAttackIntensity_s) {
    case 0:
        attr = 0;
        break;
    case 1:
        attr = 1;
        break;
    case 2:
        attr = 2;
        break;
    case 3:
        attr = 4;
        break;
    default:
        attr = 0;
        break;
    }

    if (*mIsHammer_s)
        attr |= 0x1000;
    return attr;
}

int SeqPunchByASEvent::getAttackPower() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mImpulse.ref();
}

}  // namespace uking::action
