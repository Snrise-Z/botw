#include "Game/Actor/AI/aiNoticePartsRangeSelector.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

NoticePartsRangeSelector::NoticePartsRangeSelector(const InitArg& arg) : NewRangeSelect(arg) {}

NoticePartsRangeSelector::~NoticePartsRangeSelector() = default;

bool NoticePartsRangeSelector::init_(sead::Heap* heap) {
    return NewRangeSelect::init_(heap);
}

void NoticePartsRangeSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    NewRangeSelect::enter_(params);
}

void NoticePartsRangeSelector::leave_() {
    NewRangeSelect::leave_();
}

void NoticePartsRangeSelector::loadParams_() {
    NewRangeSelect::loadParams_();
    getStaticParam(&mPartsName_s, "PartsName");
}

// NON_MATCHING: Clang reloads the failure distance on a failed flag test instead of
// keeping it and a separate result flag across the accessor destructor.
f32 NoticePartsRangeSelector::getDistance() {
    constexpr f32 no_target = 9999.0f;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return no_target;
    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), mPartsName_s);
    if (!link.hasProcInCalcState())
        return no_target;
    ksys::act::ActorLinkConstDataAccess part;
    ksys::act::acquireActor(&link, &part);
    if (part.checkFlag2(25)) {
        const auto pos = part.getActorMtx().getTranslation();
        return (mActor->getMtx().getTranslation() - pos).length();
    }
    return no_target;
}

}  // namespace uking::ai
