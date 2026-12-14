#include "Game/Actor/AI/aiTargetBeatCheck.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetBeatCheck::TargetBeatCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetBeatCheck::~TargetBeatCheck() = default;

bool TargetBeatCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetBeatCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isTargetBeaten()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("撃破", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
        changeChild("未撃破", &pack);
    }
}

bool TargetBeatCheck::isTargetBeaten() {
    ksys::act::BaseProcLink* link = getEnemyTargetLink(getActor());
    if (!link || !link->hasProc() || isLinkedNpcFlagBit2000Set(link))
        return true;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (accessor.checkFlag2(0x1a))
        return true;
    if (ksys::act::isPlayerProfile(link) && uking::act::isPlayerDead())
        return true;
    return false;
}

// NON_MATCHING: codegen only. The compiler reloads the child's vtable pointer at a different
// point around the isFinished()/isFailed() checks: the original reloads it before branching on
// the first result, while our build reloads it lazily on the fallthrough path.
void TargetBeatCheck::calc_() {
    auto* child = getCurrentChild();
    child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");

    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else if (child->isChangeable()) {
        if (isCurrentChild("未撃破")) {
            if (isTargetBeaten()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
                changeChild("撃破", &pack);
            }
        } else {
            if (!isTargetBeaten()) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
                changeChild("未撃破", &pack);
            }
        }
    }
}

void TargetBeatCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetBeatCheck::loadParams_() {}

}  // namespace uking::ai
