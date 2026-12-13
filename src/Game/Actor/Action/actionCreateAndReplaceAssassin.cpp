#include "Game/Actor/Action/actionCreateAndReplaceAssassin.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

CreateAndReplaceAssassin::CreateAndReplaceAssassin(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CreateAndReplaceAssassin::~CreateAndReplaceAssassin() = default;

bool CreateAndReplaceAssassin::init_(sead::Heap* heap) {
    doInit();
    return true;
}

// NON_MATCHING: only register allocation and instruction scheduling differ; clang also folds the
// final null check into a comparison instead of branching to a shared return value. The logic,
// the parameters and the created actor are identical.
bool CreateAndReplaceAssassin::doInit() {
    sead::SafeString name;
    sead::SafeString weapon;
    if (!uking::act::selectYigaAssassinNameAndWeapon(&name, &weapon, true,
                                                     getActor()->getName().cstr()))
        return false;

    uking::act::ActorInstParams params;
    params->add(weapon, "EquipItem1");
    params->add(true, "IsNearCreate");
    params->addPosition(getActor()->getMtx().getTranslation());
    params->add(6, "@I");

    if (ksys::gdt::getFlag_Electric_Relic_GetBack(false))
        params->add(sead::SafeString("HighRank"), "DropTable");

    mCreatedActor = ksys::act::ActorCreator::instance()->createActor(
        name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true, false);
    if (!mCreatedActor)
        return false;
    return true;
}

void CreateAndReplaceAssassin::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CreateAndReplaceAssassin::leave_() {
    ksys::act::ai::Action::leave_();
}

void CreateAndReplaceAssassin::loadParams_() {
    getDynamicParam(&mOffset_d, "Offset");
}

// NON_MATCHING: only instruction scheduling and register allocation of the matrix-vector
// multiplication differ; the computed position and every call are identical.
void CreateAndReplaceAssassin::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* replacement = mCreatedActor;
    if (!replacement) {
        setFailed();
        return;
    }

    const sead::Vector3f offset = *mOffset_d;
    const sead::Vector3f pos = getActor()->getMtx() * offset;
    sead::Matrix34f mtx = getActor()->getMtx();
    mtx.setTranslation(pos);
    replacement->setProperties(0, mtx, nullptr, nullptr, nullptr, false, 0, -1);

    mReplaced = true;
    getActor()->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                         ksys::act::BaseProc::DeleteReason::Normal, nullptr);
    setFinished();
}

bool CreateAndReplaceAssassin::hasPreDeleteCb() {
    return true;
}

void CreateAndReplaceAssassin::onPreDelete() {
    if (mReplaced)
        return;

    if (mCreatedActor)
        mCreatedActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

}  // namespace uking::action
