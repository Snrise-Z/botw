#include "Game/Actor/Action/actionForkGanonBeastAppearHolyWall.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

ForkGanonBeastAppearHolyWall::ForkGanonBeastAppearHolyWall(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkGanonBeastAppearHolyWall::~ForkGanonBeastAppearHolyWall() = default;

bool ForkGanonBeastAppearHolyWall::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkGanonBeastAppearHolyWall::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkGanonBeastAppearHolyWall::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkGanonBeastAppearHolyWall::loadParams_() {
    getStaticParam(&mShowDist_s, "ShowDist");
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mEffectYOffset_s, "EffectYOffset");
    getStaticParam(&mUiDist_s, "UiDist");
    getStaticParam(&mKeyName_s, "KeyName");
    getStaticParam(&mBasePos_s, "BasePos");
}

// NON_MATCHING: the compiler keeps the base position's height in a different class of register
// and spills the player's height instead, and the original sets up a register before the call to
// ksys::util::makeMtxFromForwardAndUp() that the callee never reads; the arithmetic, the branches
// and the calls are identical.
void ForkGanonBeastAppearHolyWall::calc_() {
    const sead::Vector3f player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f base_pos = *mBasePos_s;

    sead::Vector3f dir = player_pos - base_pos;
    dir.y = 0.0f;
    const f32 dist = sead::Mathf::sqrt(dir.x * dir.x + dir.z * dir.z);

    if (dist > *mUiDist_s)
        uking::ui::showInfoOverlay(46);

    const bool is_valid = mEffect.isValid();
    if (dist > *mShowDist_s) {
        if (!is_valid)
            ksys::xlink::xlinkSearchAndEmit(getActor(), mKeyName_s.cstr(),
                                            ksys::xlink::SearchType::Both, &mEffect);

        dir.normalize();

        sead::Vector3f pos = base_pos + dir * *mAppearDist_s;
        pos.y = player_pos.y + *mEffectYOffset_s;

        sead::Matrix34f mtx;
        ksys::util::makeMtxFromForwardAndUp(&mtx, -dir, sead::Vector3f::ey, pos);
        mEffect.setMtx(mtx);
    } else if (is_valid) {
        mEffect.fadeXLink();
    }
}

}  // namespace uking::action
