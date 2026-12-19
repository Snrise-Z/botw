#include "Game/Actor/AI/aiInsectFairyRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

InsectFairyRoot::InsectFairyRoot(const InitArg& arg) : InsectRoot(arg) {}

// NON_MATCHING: the intermediate base class destructors are defined out-of-line in their own
// translation units, so this compiler cannot inline them and emits a call to
// InsectRoot::~InsectRoot() where the original tail-calls Ai::~Ai(). The destruction performed is
// identical.
InsectFairyRoot::~InsectFairyRoot() = default;

bool InsectFairyRoot::init_(sead::Heap* heap) {
    return InsectRoot::init_(heap);
}

void InsectFairyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    InsectRoot::enter_(params);
}

void InsectFairyRoot::leave_() {
    InsectRoot::leave_();
}

void InsectFairyRoot::calc_() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("解凍後"))
        changeToNormal();
    else
        InsectRoot::calc_();
}

bool InsectFairyRoot::shouldFlee() {
    if (isCurrentChild("解凍後"))
        return false;
    return InsectRoot::shouldFlee();
}

void InsectFairyRoot::changeToThawed() {
    changeToAfterThaw();
    mIsFrozen = false;
}

void InsectFairyRoot::changeToAfterThaw() {
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "TargetPos", -1);
    changeChild("解凍後", &pack);
}

void InsectFairyRoot::loadParams_() {
    InsectRoot::loadParams_();
}

}  // namespace uking::ai
