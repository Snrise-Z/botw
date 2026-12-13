#include "Game/Actor/AI/aiSandwormRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The zero-initialisation stores of the timer's value and
// rate are emitted in the opposite order; the same bytes are written either way.
SandwormRoam::SandwormRoam(const InitArg& arg) : Ai(arg), mTimer(mActor) {
    mTimer.reset(0.0f, 0.0f);
}

SandwormRoam::~SandwormRoam() = default;

bool SandwormRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

KSYS_ALWAYS_INLINE void SandwormRoam::resetJumpTimer() {
    mTimer.reset(*mJumpTimerBase_s + *mJumpTimerRand_s * sead::GlobalRandom::instance()->getF32(),
                 -1.0f);
}

bool SandwormRoam::hasRails() const {
    auto* map_object = getActor()->getMapObject();
    return map_object != nullptr && map_object->getRails_0() != nullptr &&
           *static_cast<ksys::map::Rail**>(map_object->getRails_0()) != nullptr;
}

void SandwormRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    auto& flags2 = getActor()->getActorFlags2();
    flags2.reset(ksys::act::Actor::ActorFlag2::_2000000);
    flags2.reset(ksys::act::Actor::ActorFlag2::_1000000);

    resetJumpTimer();

    if (hasRails())
        changeChild("レール移動");
    else
        changeChild("待ち伏せ");
}

void SandwormRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SandwormRoam::changeToJumpChild() {
    resetJumpTimer();

    sead::Vector3f target_pos;
    target_pos.setMul(getActor()->getMtx(), sead::Vector3f(0.0f, 0.0f, 0.1f));

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addActor(ksys::act::getDummyBaseProcLink(), "TargetActor", -1);
    changeChild("ジャンプ", &pack);
}

// NON_MATCHING: pure codegen difference. The guard around the timer update uses a different
// floating-point condition code, so a NaN timer value is treated as expired here whereas the
// original still updates it. The behaviour is identical for all non-NaN values.
void SandwormRoam::calc_() {
    auto* child = getCurrentChild();

    if (!isCurrentChild("ジャンプ")) {
        if (mTimer.getValue() > sead::Mathf::epsilon())
            mTimer.update();

        if (child->isChangeable() && mTimer.getValue() <= sead::Mathf::epsilon()) {
            const sead::Vector3f& actor_pos = getActor()->getMtx().getTranslation();
            const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
            const f32 dx = actor_pos.x - player_pos.x;
            const f32 dz = actor_pos.z - player_pos.z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mJumpDistanceXZ_s) {
                changeToJumpChild();
                return;
            }
        }

        if (child->isChangeable() && isCurrentChild("待ち伏せ") && hasRails()) {
            changeChild("レール移動");
            return;
        }
    }

    if (!child->isFinished() && !child->isFailed())
        return;

    if (hasRails())
        changeChild("レール移動");
    else
        changeChild("待ち伏せ");
}

void SandwormRoam::loadParams_() {
    getStaticParam(&mJumpTimerBase_s, "JumpTimerBase");
    getStaticParam(&mJumpTimerRand_s, "JumpTimerRand");
    getStaticParam(&mJumpDistanceXZ_s, "JumpDistanceXZ");
}

}  // namespace uking::ai
