#include "Game/Actor/AI/aiRemainsWaterWeakPointRoot.h"

#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

RemainsWaterWeakPointRoot::RemainsWaterWeakPointRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RemainsWaterWeakPointRoot::~RemainsWaterWeakPointRoot() = default;

bool RemainsWaterWeakPointRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsWaterWeakPointRoot::enter_(ksys::act::ai::InlineParamPack*) {
    uking::act::setTgIgnoreObstacle(mActor, true);

    if (ksys::gdt::getFlag_Water_Relic_Step4(false)) {
        changeChild("戦闘終了");
        return;
    }

    if (mActor->checkLinkBasicSig()) {
        changeChild("機能停止");
        return;
    }

    const bool is_battle_time = ksys::gdt::getFlag_Water_Relic_BattleTime(false);
    mActor->emitBasicSigOff();
    if (is_battle_time)
        changeChild("起動中");
    else
        changeChild("待機");
}

// NON_MATCHING: pure codegen difference. The compiler keeps the SafeString vtable address in an
// additional callee-saved register and writes both words of each name temporary with a single
// store instead of recomputing the address and storing the words separately; the order in which
// the temporaries are materialised also differs slightly. Every call, branch and value is
// identical.
void RemainsWaterWeakPointRoot::calc_() {
    if (isCurrentChild("待機") && ksys::gdt::getFlag_Water_Relic_BattleTime(false)) {
        mActor->emitBasicSigOff();
        changeChild("起動中");
        return;
    }

    auto* child = getCurrentChild();

    if (isCurrentChild("格納中") && (child->isFinished() || child->isFailed())) {
        changeChild("機能停止");
        return;
    }

    if (!isCurrentChild("起動中"))
        return;

    if (!child->isChangeable() && !child->isFinished() && !child->isFailed())
        return;

    if (!isAttackedByElectricArrow() || !ksys::gdt::getFlag_Water_Relic_BattleTime(false))
        return;

    // The weak point cannot be retracted while the actor's AI is inhibited.
    if (mActor->getAiInhibitor())
        return;

    // Nor while the placement object is registered for removal.
    if (auto* object = mActor->getMapObject();
        object && object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        return;

    // The remains cannot be retracted while the player is dying or respawning.
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (uking::act::PlayerInfo::getPlayerMaybe(&accessor) &&
            uking::act::PlayerBase::isDyingOrRespawning(accessor))
            return;
    }

    notifyLinkedRemainsWater(this);
    mActor->emitBasicSigOn();
    changeChild("格納中");
}

void RemainsWaterWeakPointRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsWaterWeakPointRoot::loadParams_() {}

// NON_MATCHING: pure codegen difference. The boolean result is carried in a callee-saved register
// and moved to the return register in a shared epilogue instead of being set on each exit path,
// so the destructor of the acquired actor accessor is only emitted once. Every evaluated value
// and branch is identical.
bool RemainsWaterWeakPointRoot::isAttackedByElectricArrow() {
    auto* damage_mgr = static_cast<uking::act::DamageMgr*>(uking::act::getDamageMgrDerived(mActor));
    if (!damage_mgr || !damage_mgr->isCounterState())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(damage_mgr->getAttacker(), &accessor))
        return false;

    return accessor.getName() == "ElectricArrow";
}

}  // namespace uking::ai
