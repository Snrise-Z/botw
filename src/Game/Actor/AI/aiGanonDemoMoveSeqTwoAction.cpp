#include "Game/Actor/AI/aiGanonDemoMoveSeqTwoAction.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GanonDemoMoveSeqTwoAction::GanonDemoMoveSeqTwoAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonDemoMoveSeqTwoAction::~GanonDemoMoveSeqTwoAction() = default;

bool GanonDemoMoveSeqTwoAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonDemoMoveSeqTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f target_pos;
    if (auto* actor = mActor) {
        auto* link = getEnemyTargetLink(actor);
        if (link && link->hasProc() && ksys::act::isPlayerProfile(link))
            target_pos = *getEnemyTargetPos(actor);
        else
            target_pos = uking::act::getPlayerPosition();
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("後行動", &pack);
}

void GanonDemoMoveSeqTwoAction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("先行動")) {
            sead::Vector3f target_pos;
            if (auto* actor = mActor) {
                auto* link = getEnemyTargetLink(actor);
                if (link && link->hasProc() && ksys::act::isPlayerProfile(link))
                    target_pos = *getEnemyTargetPos(actor);
                else
                    target_pos = uking::act::getPlayerPosition();
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("後行動", &pack);
        } else {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        }
    }
}

void GanonDemoMoveSeqTwoAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GanonDemoMoveSeqTwoAction::loadParams_() {}

}  // namespace uking::ai
