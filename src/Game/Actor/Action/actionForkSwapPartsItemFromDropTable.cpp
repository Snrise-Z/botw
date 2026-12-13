#include "Game/Actor/Action/actionForkSwapPartsItemFromDropTable.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"

namespace uking::action {

ForkSwapPartsItemFromDropTable::ForkSwapPartsItemFromDropTable(const InitArg& arg) : Fork(arg) {}

ForkSwapPartsItemFromDropTable::~ForkSwapPartsItemFromDropTable() = default;

bool ForkSwapPartsItemFromDropTable::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

// NON_MATCHING: only register allocation and instruction scheduling differ (the parts-key
// handle, the drop resource and the constructor temporaries are assigned to different
// registers and stack slots, which also makes the frame 0x10 larger). The logic is identical.
void ForkSwapPartsItemFromDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy) {
        setFailed();
        return;
    }

    auto* drop = enemy->getParam()->getRes().mDropTable;
    if (!drop) {
        setFailed();
        return;
    }

    auto* creator = ksys::act::ActorCreator::instance();
    if (!creator) {
        setFailed();
        return;
    }

    const sead::Vector3f pos = enemy->getMtx().getTranslation();

    for (s32 i = 0; i < 5; ++i) {
        if (mPartsKey_s[i].isEmpty())
            continue;

        ksys::act::BaseProcLink& link =
            ksys::act::getActorPartsActor(&enemy->getPartsActorList(), mPartsKey_s[i]);
        const s32 index = uking::act::getPartsActorDropTableIndex(enemy, link);
        if (index < 0)
            continue;

        sead::FixedSafeString<64> actor_name;
        ksys::eco::getEcosystemActorName(&actor_name, drop->getRandomDropFromTable(index), pos);

        uking::act::ActorInstParams inst_params;
        inst_params->addPosition(pos);
        inst_params->add(-1, "Life");

        creator->requestCreateActor(actor_name.cstr(),
                                    ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                                    &mHandles[i], &inst_params, nullptr, 1);
    }
}

void ForkSwapPartsItemFromDropTable::leave_() {
    Fork::leave_();
}

void ForkSwapPartsItemFromDropTable::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mPartsKey_s[0], "PartsKey0");
    getStaticParam(&mPartsKey_s[1], "PartsKey1");
    getStaticParam(&mPartsKey_s[2], "PartsKey2");
    getStaticParam(&mPartsKey_s[3], "PartsKey3");
    getStaticParam(&mPartsKey_s[4], "PartsKey4");
}

void ForkSwapPartsItemFromDropTable::calc_() {
    Fork::calc_();

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy) {
        setFailed();
        return;
    }

    bool finished = true;

    for (s32 i = 0; i < 5; ++i) {
        auto& handle = mHandles[i];
        if (!handle.isAllocatedOrFailed())
            continue;

        if (handle.isProcReady()) {
            auto* proc = handle.releaseAndWakeProc();
            if (sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
                if (mPartsKey_s[i].isEmpty()) {
                    proc->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
                } else {
                    proc->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

                    ksys::act::BaseProcLink& link =
                        ksys::act::getActorPartsActor(&enemy->getPartsActorList(), mPartsKey_s[i]);
                    ksys::act::ActorLinkConstDataAccess accessor;
                    ksys::act::acquireActor(&link, &accessor);
                    accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

                    ksys::act::resetActorPartsActor(&enemy->getPartsActorList(), mPartsKey_s[i]);
                    ksys::act::setActorPartsActor(&enemy->getPartsActorList(), mPartsKey_s[i],
                                                  proc);
                }
            }
            continue;
        }

        if (handle.hasProcCreationFailed())
            handle.deleteProcIfFailed();
        else
            finished = false;
    }

    if (finished)
        Fork::setEndState();
}

}  // namespace uking::action
