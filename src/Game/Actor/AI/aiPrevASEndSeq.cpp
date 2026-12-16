#include "Game/Actor/AI/aiPrevASEndSeq.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

PrevASEndSeq::PrevASEndSeq(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PrevASEndSeq::~PrevASEndSeq() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mPrevASName_s.sead::SafeStringBase<char>::~SafeStringBase();
}

bool PrevASEndSeq::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFailed();
}

bool PrevASEndSeq::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFinished();
}

bool PrevASEndSeq::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PrevASEndSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString& current = mActor->getASList()->getCurrentASName(0, 0);
    if (current == mPrevASName_s)
        changeChild("終了", params);
    else
        changeChild("行動", params);
}

void PrevASEndSeq::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
        child->isChangeable();
        return;
    }

    if (isCurrentChild("終了")) {
        changeChild("行動");
    } else if (child->isFinished()) {
        setFinished();
    } else {
        setFailed();
    }
}

void PrevASEndSeq::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PrevASEndSeq::loadParams_() {
    getStaticParam(&mPrevASName_s, "PrevASName");
}

}  // namespace uking::ai
