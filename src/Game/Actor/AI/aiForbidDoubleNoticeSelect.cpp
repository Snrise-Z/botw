#include "Game/Actor/AI/aiForbidDoubleNoticeSelect.h"

#include "Game/Actor/actEnemy.h"

namespace uking::ai {

ForbidDoubleNoticeSelect::ForbidDoubleNoticeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ForbidDoubleNoticeSelect::~ForbidDoubleNoticeSelect() = default;

bool ForbidDoubleNoticeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ForbidDoubleNoticeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    changeChild(enemy && enemy->mSuspiciousObjectTime > 0.0f ? "禁止" : "解禁", params);
}

void ForbidDoubleNoticeSelect::calc_() {}

void ForbidDoubleNoticeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ForbidDoubleNoticeSelect::loadParams_() {}

}  // namespace uking::ai
