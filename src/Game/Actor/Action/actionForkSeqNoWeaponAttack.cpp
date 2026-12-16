#include "Game/Actor/Action/actionForkSeqNoWeaponAttack.h"

#include <prim/seadFormatPrint.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

ForkSeqNoWeaponAttack::ForkSeqNoWeaponAttack(const InitArg& arg)
    : ForkAttackWithWeaponOrWithout(arg), mASEvents(getActor()) {}

ForkSeqNoWeaponAttack::~ForkSeqNoWeaponAttack() = default;

void ForkSeqNoWeaponAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAttackWithWeaponOrWithout::enter_(params);
}

// NON_MATCHING: the compiler folds the impulse parameter's value offset into its address in the
// original, while ours addresses the parameter and then loads the value; the loaded value, the
// fields written and every call are identical. Codegen only.
bool ForkSeqNoWeaponAttack::init_(sead::Heap* heap) {
    uking::act::initAttack(&mASEvents);
    mASEvents.mAttackAttr = getAttackSensorAttrFlags(this);

    const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
    if (*mIsImpulseLarge_s)
        mASEvents.mAttackPower = attack->mImpulseLarge.ref();
    else
        mASEvents.mAttackPower = attack->mImpulse.ref();

    mASEvents.mNames.pushBack(mExcludeAtkName1_s);
    mASEvents.mNames.pushBack(mExcludeAtkName2_s);
    return true;
}

void ForkSeqNoWeaponAttack::leave_() {
    uking::act::removeAtkBodiesFromASEvents(&mASEvents);
}

// NON_MATCHING: sead's fixed-string formatting helper is inlined in the original, so this build
// emits the formatter operations explicitly; the compiler lays out the temporaries differently
// and keeps a different set of callee-saved registers. The parameter names built and the
// parameters loaded are identical. Codegen only.
void ForkSeqNoWeaponAttack::loadParams_() {
    ForkAttackWithWeaponOrWithout::loadParams_();
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIsImpulseLarge_s, "IsImpulseLarge");

    sead::FixedSafeString<64> name;
    {
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "ExcludeAtkName%d", 1u;
        formatter.flush();
    }
    getStaticParam(&mExcludeAtkName1_s, name);
    {
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "ExcludeAtkName%d", 2u;
        formatter.flush();
    }
    getStaticParam(&mExcludeAtkName2_s, name);
}

void ForkSeqNoWeaponAttack::calc_() {
    uking::act::updateAtkBodiesFromASHoldEvents(&mASEvents);
}

}  // namespace uking::action
