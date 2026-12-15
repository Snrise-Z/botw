#include "Game/Actor/AI/aiKorokStartStandRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

KorokStartStandRoot::KorokStartStandRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KorokStartStandRoot::~KorokStartStandRoot() = default;

bool KorokStartStandRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokStartStandRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsStartEffectEmitted = false;
}

void KorokStartStandRoot::calc_() {
    if (mActor->checkBasicSig()) {
        if (!mIsStartEffectEmitted) {
            ksys::xlink::xlinkSearchAndEmit(mActor, "Start", ksys::xlink::SearchType::Both,
                                            &mStartEffect);
            mIsStartEffectEmitted = true;
        }
    } else {
        mIsStartEffectEmitted = false;
    }
}

void KorokStartStandRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokStartStandRoot::loadParams_() {}

}  // namespace uking::ai
