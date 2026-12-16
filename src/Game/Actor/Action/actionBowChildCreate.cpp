#include "Game/Actor/Action/actionBowChildCreate.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

BowChildCreate::BowChildCreate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BowChildCreate::~BowChildCreate() = default;

bool BowChildCreate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BowChildCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    bindCreatedChildToModel();
    playAS("InitClose", false, 0, 0, -1.0f);
}

void BowChildCreate::leave_() {
    mActor->clearModelBindInfo(&mModelBindInfo);
}

void BowChildCreate::loadParams_() {
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BowChildCreate::calc_() {
    ksys::act::ai::Action::calc_();
}

void BowChildCreate::bindCreatedChildToModel() {
    // The runtime type of the linked proc is checked twice, like in the original.
    auto* proc = mParentActor_d->getProc(nullptr, nullptr);
    auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
    if (!sead::DynamicCast<ksys::act::Actor>(actor))
        return;

    mModelBindInfo.getLink().acquire(actor, false);
    ksys::act::ActorBind& bind = mModelBindInfo;
    bind.resetKey(&bind.getLink());

    switch (*mID_d) {
    case 0:
        mModelBindInfo.mBoneName = "Unit_A";
        break;
    case 1:
        mModelBindInfo.mBoneName = "Unit_B";
        break;
    case 2:
        mModelBindInfo.mBoneName = "Unit_C";
        break;
    case 3:
        mModelBindInfo.mBoneName = "Unit_D";
        break;
    default:
        mModelBindInfo.mBoneName = "";
        break;
    }

    mModelBindInfo.mKey.getKey().reset();
    mModelBindInfo.mMtx = sead::Matrix34f::ident;
    mModelBindInfo.mBindType = 0;
    mModelBindInfo.mSyncPhysicsMtx = true;
    mActor->setModelBindInfo(&mModelBindInfo);
}

}  // namespace uking::action
