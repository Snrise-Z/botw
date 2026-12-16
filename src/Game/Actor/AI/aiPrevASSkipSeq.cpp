#include "Game/Actor/AI/aiPrevASSkipSeq.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

PrevASSkipSeq::PrevASSkipSeq(const InitArg& arg) : SeqTwoAction(arg) {}

PrevASSkipSeq::~PrevASSkipSeq() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mPrevASName_s.sead::SafeStringBase<char>::~SafeStringBase();
}

bool PrevASSkipSeq::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void PrevASSkipSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTwoAction::enter_(params);
}

void PrevASSkipSeq::calc_() {
    SeqTwoAction::calc_();
}

void PrevASSkipSeq::leave_() {
    SeqTwoAction::leave_();
}

void PrevASSkipSeq::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mPrevASName_s, "PrevASName");
}

bool PrevASSkipSeq::shouldSkipFirstAction() const {
    const sead::SafeString& current = mActor->getASList()->getCurrentASName(0, 0);
    return current == mPrevASName_s;
}

}  // namespace uking::ai
