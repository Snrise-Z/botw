#include "Game/Actor/Action/actionForkAlwaysTurnUDLimit.h"

namespace uking::action {

ForkAlwaysTurnUDLimit::ForkAlwaysTurnUDLimit(const InitArg& arg) : ForkAlwaysTurn(arg) {}

ForkAlwaysTurnUDLimit::~ForkAlwaysTurnUDLimit() = default;

bool ForkAlwaysTurnUDLimit::init_(sead::Heap* heap) {
    return ForkAlwaysTurn::init_(heap);
}

void ForkAlwaysTurnUDLimit::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAlwaysTurn::enter_(params);
}

void ForkAlwaysTurnUDLimit::leave_() {
    ForkAlwaysTurn::leave_();
}

void ForkAlwaysTurnUDLimit::loadParams_() {
    ForkAlwaysTurn::loadParams_();
    getStaticParam(&mLimitUD_s, "LimitUD");
}

void ForkAlwaysTurnUDLimit::calc_() {
    ForkAlwaysTurn::calc_();
}

void ForkAlwaysTurnUDLimit::limitTurnDir(sead::Vector3f* dir) {
    const float horizontal_len = sead::Mathf::sqrt(dir->x * dir->x + dir->z * dir->z);
    const float angle = sead::Mathf::abs(sead::Mathf::atan2(dir->y, horizontal_len));
    if (angle > *mLimitUD_s) {
        // Clamp the vertical component to the limit angle, keeping the direction's sign.
        dir->y = horizontal_len * sead::Mathf::tan(*mLimitUD_s) * (dir->y > 0.0f ? 1.0f : -1.0f);
        dir->normalize();
    }
}

}  // namespace uking::action
