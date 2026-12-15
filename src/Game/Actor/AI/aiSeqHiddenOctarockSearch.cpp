#include "Game/Actor/AI/aiSeqHiddenOctarockSearch.h"

#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

SeqHiddenOctarockSearch::SeqHiddenOctarockSearch(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqHiddenOctarockSearch::~SeqHiddenOctarockSearch() = default;

bool SeqHiddenOctarockSearch::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqHiddenOctarockSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    mAutoAimEnabled = ksys::act::isAttClientEnabled(mActor, "AutoAim");
    mAutoAimHiddenEnabled = ksys::act::isAttClientEnabled(mActor, "AutoAimHidden");

    ksys::act::disableAttClient(mActor, "AutoAimHidden");
    ksys::act::enableAttClient(mActor, "AutoAim");

    changeChild("サーチ", params);
}

void SeqHiddenOctarockSearch::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("サーチ")) {
            setFinished();
            return;
        }

        if (child->isFinished())
            changeChild("発見");
        else
            changeChild("未発見");
        return;
    }

    child->isChangeable();
}

void SeqHiddenOctarockSearch::leave_() {
    if (mAutoAimEnabled)
        ksys::act::enableAttClient(mActor, "AutoAimHidden");
    if (!mAutoAimHiddenEnabled)
        ksys::act::disableAttClient(mActor, "AutoAim");
}

bool SeqHiddenOctarockSearch::isChangeable() const {
    return false;
}

void SeqHiddenOctarockSearch::loadParams_() {}

}  // namespace uking::ai
