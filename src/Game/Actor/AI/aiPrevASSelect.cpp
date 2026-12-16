#include "Game/Actor/AI/aiPrevASSelect.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

PrevASSelect::PrevASSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PrevASSelect::~PrevASSelect() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mASName_s.sead::SafeStringBase<char>::~SafeStringBase();
}

bool PrevASSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PrevASSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool PrevASSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PrevASSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString& current = mActor->getASList()->getCurrentASName(0, 0);
    if (current == mASName_s)
        changeChild("該当", params);
    else
        changeChild("非該当", params);
}

void PrevASSelect::calc_() {}

void PrevASSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PrevASSelect::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::ai
