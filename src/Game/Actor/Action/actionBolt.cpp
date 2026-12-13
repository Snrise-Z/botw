#include "Game/Actor/Action/actionBolt.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace uking::action {

Bolt::Bolt(const InitArg& arg) : ksys::act::ai::Action(arg) {}

Bolt::~Bolt() = default;

bool Bolt::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void Bolt::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* obj = mActor->getMapObject();
    if (!obj)
        return;

    auto* link_data = obj->getLinkData();
    if (!link_data)
        return;

    auto* link = link_data->findLinkWithType(ksys::map::MapLinkDefType::ModelBind);
    if (!link)
        return;

    auto* actor = link->getObjectActor();
    if (!actor)
        return;

    mBindActor.acquire(actor, false);
}

void Bolt::leave_() {
    ksys::act::ai::Action::leave_();
}

void Bolt::loadParams_() {
    getMapUnitParam(&mIsNoBindAlive_m, "IsNoBindAlive");
}

void Bolt::calc_() {
    if (mRopeCutReceiver.isReceived()) {
        const gsys::MaterialAccessKey key = mActor->getModel()->searchMaterial("Mt_Rope");
        if (key.isValid()) {
            mActor->getModel()->getUnits()[key.model_unit_index]->mModelUnit->setMaterialVisible(
                key.material_index, false);
        }

        mRopeCutReceiver.reset();
    }

    if (!*mIsNoBindAlive_m) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&mBindActor, &accessor) || accessor.isStateSleep())
            mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool Bolt::handleMessage_(const ksys::Message& message) {
    if (mRopeCutReceiver.isReceived())
        return false;

    return mRopeCutReceiver.receive(message);
}

}  // namespace uking::action
