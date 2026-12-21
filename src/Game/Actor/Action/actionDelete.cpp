#include "Game/Actor/Action/actionDelete.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"

namespace uking::action {

Delete::Delete(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void Delete::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 delete_type = *mDeleteType_s;
    auto* actor = mActor;
    switch (delete_type) {
    case 0:
        // The actor is marked as dying before it is deleted and its drop is created.
        if (actor->getDieInfo())
            actor->getDieInfo()->mState = 1;
        uking::ai::callDeleteAndCreateDropAndEmit(actor, 0);
        break;
    case 1:
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        break;
    case 4:
        actor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                        ksys::act::BaseProc::DeleteReason::Normal, nullptr);
        break;
    case 5:
        uking::ai::callDeleteAndCreateDropAndEmit(actor, 1);
        break;
    case 2:
    case 3:
        // Type 3 passes delete reason 1, which keeps Actor::deleteAndEmit from emitting the
        // disappear effect; type 2 uses the normal reason.
        actor->deleteAndEmit(delete_type == 3 ? ksys::act::BaseProc::DeleteReason::InitFailed :
                                                ksys::act::BaseProc::DeleteReason::Normal);
        break;
    }
}

void Delete::leave_() {
    ksys::act::ai::Action::leave_();
}

void Delete::loadParams_() {
    getStaticParam(&mDeleteType_s, "DeleteType");
}

void Delete::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
