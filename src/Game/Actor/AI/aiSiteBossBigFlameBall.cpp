#include "Game/Actor/AI/aiSiteBossBigFlameBall.h"

namespace uking::ai {

SiteBossBigFlameBall::~SiteBossBigFlameBall() = default;

bool SiteBossBigFlameBall::init_(sead::Heap* heap) {
    return SiteBossFlameBall::init_(heap);
}

void SiteBossBigFlameBall::leave_() {
    SiteBossFlameBall::leave_();
}

void SiteBossBigFlameBall::calc_() {
    SiteBossFlameBall::calc_();
}

}  // namespace uking::ai
