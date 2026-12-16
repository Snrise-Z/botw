#include "Game/Actor/AI/aiKorokFlowerRoot.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

KorokFlowerRoot::KorokFlowerRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KorokFlowerRoot::~KorokFlowerRoot() = default;

bool KorokFlowerRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokFlowerRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("コログ花出現");

    if (!*mIsNoAppearEffect_m)
        ksys::xlink::xlinkSearchAndEmit(mActor, "Appear", ksys::xlink::SearchType::Both, &mEffect);

    if (*mIsLastKorokFlower_m) {
        if (auto* as_list = mActor->getASList()) {
            as_list->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
            as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);
        }
    }
}

void KorokFlowerRoot::calc_() {
    if (!isCurrentChild("コログ花消滅") && isChangeable()) {
        if (isCurrentChild("コログ花出現")) {
            changeChild("コログ花待機");
        } else if (isCurrentChild("コログ花待機")) {
            ksys::xlink::xlinkSearchAndEmit(mActor, "Vanish", ksys::xlink::SearchType::Both,
                                            &mEffect);
            changeChild("コログ花消滅");
        }
    }
}

void KorokFlowerRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokFlowerRoot::loadParams_() {
    getMapUnitParam(&mIsNoAppearEffect_m, "IsNoAppearEffect");
    getMapUnitParam(&mIsLastKorokFlower_m, "IsLastKorokFlower");
}

}  // namespace uking::ai
