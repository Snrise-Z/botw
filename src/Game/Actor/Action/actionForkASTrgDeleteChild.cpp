#include "Game/Actor/Action/actionForkASTrgDeleteChild.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

ForkASTrgDeleteChild::ForkASTrgDeleteChild(const InitArg& arg) : ForkASTrgDelete(arg) {}

ForkASTrgDeleteChild::~ForkASTrgDeleteChild() = default;

void ForkASTrgDeleteChild::deleteTarget() {
    auto* child = mActor->getConnectedCalcChild();
    if (!sead::IsDerivedFrom<ksys::act::BaseProc>(child))
        return;

    child->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    mActor->resetConnectedCalcChild(false);
}

}  // namespace uking::action
