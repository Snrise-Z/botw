#include "Game/Actor/AI/aiAnimalAttackOtherTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/System/actActorAtk.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

AnimalAttackOtherTarget::AnimalAttackOtherTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AnimalAttackOtherTarget::~AnimalAttackOtherTarget() = default;

bool AnimalAttackOtherTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the NPC flag check result in a
// register and runs the accessor destructor before branching, while the original duplicates the
// destructor along the two outgoing paths; the calls and their order are identical.
void AnimalAttackOtherTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasAttackInfo = false;

    const char* child_name = "戦闘行動";

    if (!getEnemyTargetLinkOrEmpty(mActor)->hasProc()) {
        setFailed();
        child_name = "待機";
    } else {
        auto* link = getEnemyTargetLinkOrEmpty(mActor);
        if (ksys::act::isNPCProfile(link)) {
            bool is_npc_with_flag = false;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                is_npc_with_flag = ksys::act::acquireActor(link, &accessor) &&
                                   uking::act::accIsNpcWithFlagBit2000(accessor);
            }
            if (is_npc_with_flag) {
                setFailed();
                child_name = "待機";
            }
        }
    }

    changeChild(child_name);
}

// NON_MATCHING: pure codegen difference. Same register/destructor placement as enter_().
void AnimalAttackOtherTarget::calc_() {
    if (uking::act::hasAttackInfo(mActor))
        mHasAttackInfo = true;

    if (!getEnemyTargetLinkOrEmpty(mActor)->hasProc()) {
        setFailed();
        return;
    }

    if (isChangeable()) {
        auto* link = getEnemyTargetLinkOrEmpty(mActor);
        if (ksys::act::isNPCProfile(link)) {
            bool is_npc_with_flag;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                is_npc_with_flag = ksys::act::acquireActor(link, &accessor) &&
                                   uking::act::accIsNpcWithFlagBit2000(accessor);
            }
            if (is_npc_with_flag && isCurrentChild("戦闘行動")) {
                if (mHasAttackInfo)
                    changeChild("攻撃後");
                else
                    changeChild("待機");
                return;
            }
        }
    }

    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (!isCurrentChild("攻撃後"))
        setFinished();

    changeChild("待機");
}

void AnimalAttackOtherTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AnimalAttackOtherTarget::loadParams_() {}

}  // namespace uking::ai
