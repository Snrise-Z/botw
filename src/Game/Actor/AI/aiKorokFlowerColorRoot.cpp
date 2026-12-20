#include "Game/Actor/AI/aiKorokFlowerColorRoot.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

KorokFlowerColorRoot::KorokFlowerColorRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KorokFlowerColorRoot::~KorokFlowerColorRoot() = default;

bool KorokFlowerColorRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void KorokFlowerColorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* as_list = mActor->getASList()) {
        as_list->startAnimationMaybe(-1.0f, -1.0f, "Wait", 0, 0, true);
        if (mActor->checkBasicSig()) {
            mPrevBasicSig = true;
            as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);
        } else {
            mPrevBasicSig = false;
            as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
        }
    }
}

void KorokFlowerColorRoot::calc_() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    if (!mActor->checkBasicSig()) {
        if (mPrevBasicSig) {
            mPrevBasicSig = false;
            ksys::xlink::xlinkSearchAndEmit(mActor, "Change", ksys::xlink::SearchType::Both,
                                            &mEffect);
            ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_Failed",
                                            ksys::xlink::SearchType::Both, &mEffect);
        }

        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
        return;
    }

    if (mPrevBasicSig) {
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);
        return;
    }

    mPrevBasicSig = true;
    ksys::xlink::xlinkSearchAndEmit(mActor, "Change", ksys::xlink::SearchType::Both, &mEffect);

    switch (*mKorokFlowerColorNum_m) {
    case 1:
        ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_00", ksys::xlink::SearchType::Both,
                                        &mEffect);
        break;
    case 2:
        ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_01", ksys::xlink::SearchType::Both,
                                        &mEffect);
        break;
    case 3:
        ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_02", ksys::xlink::SearchType::Both,
                                        &mEffect);
        break;
    case 4:
        ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_03", ksys::xlink::SearchType::Both,
                                        &mEffect);
        break;
    case 5:
        ksys::xlink::xlinkSearchAndEmit(mActor, "ChangeColor_04", ksys::xlink::SearchType::Both,
                                        &mEffect);
        break;
    }

    as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 1.0f);
}

void KorokFlowerColorRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KorokFlowerColorRoot::loadParams_() {
    getMapUnitParam(&mKorokFlowerColorNum_m, "KorokFlowerColorNum");
}

}  // namespace uking::ai
