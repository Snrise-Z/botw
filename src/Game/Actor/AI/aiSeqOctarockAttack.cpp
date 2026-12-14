#include "Game/Actor/AI/aiSeqOctarockAttack.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::ai {

SeqOctarockAttack::SeqOctarockAttack(const InitArg& arg) : SeqThreeAction(arg) {}

SeqOctarockAttack::~SeqOctarockAttack() = default;

bool SeqOctarockAttack::init_(sead::Heap* heap) {
    return SeqThreeAction::init_(heap);
}

void SeqOctarockAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqThreeAction::enter_(params);
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().set(1);
}

void SeqOctarockAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("先行動")) {
            if (isCurrentChild("中行動")) {
                if (auto* lod = getActor()->getLodState())
                    lod->getFlags26().reset(1);
            }
        }
    }

    clearBoneControlLookAt(mActor);
    SeqThreeAction::calc_();
}

void SeqOctarockAttack::leave_() {
    if (auto* lod = getActor()->getLodState())
        lod->getFlags26().reset(1);
    SeqThreeAction::leave_();
}

void SeqOctarockAttack::loadParams_() {
    SeqThreeAction::loadParams_();
}

}  // namespace uking::ai
