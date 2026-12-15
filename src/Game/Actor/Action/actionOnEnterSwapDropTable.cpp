#include "Game/Actor/Action/actionOnEnterSwapDropTable.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"

namespace uking::action {

OnEnterSwapDropTable::OnEnterSwapDropTable(const InitArg& arg) : OnEnterSwapActorBase(arg) {}

OnEnterSwapDropTable::~OnEnterSwapDropTable() {
    // Without the barrier the compiler folds the complete-object destructor into a tail call to
    // the base destructor and drops the vtable pointer store.
    asm("");
}

bool OnEnterSwapDropTable::init_(sead::Heap* heap) {
    return OnEnterSwapActorBase::init_(heap);
}

void OnEnterSwapDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    OnEnterSwapActorBase::enter_(params);
}

void OnEnterSwapDropTable::leave_() {
    OnEnterSwapActorBase::leave_();
}

void OnEnterSwapDropTable::loadParams_() {
    OnEnterSwapActorBase::loadParams_();
    getStaticParam(&mTableName_s, "TableName");
}

bool OnEnterSwapDropTable::getSwapActorName(sead::FixedSafeString<64>* name) const {
    auto* drop = mActor->getParam()->getRes().mDropTable;
    if (!drop)
        return false;

    const s32 index = drop->findTableIndex(mTableName_s);
    if (index < 0)
        return false;

    const sead::SafeString& drop_name = drop->getRandomDropFromTable(index);
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    ksys::eco::getEcosystemActorName(name, drop_name, pos);
    return true;
}

void OnEnterSwapDropTable::calc_() {
    OnEnterSwapActorBase::calc_();
}

}  // namespace uking::action
