#include "Game/Actor/Action/actionAssassinBossIronBallAtkWithRot.h"

#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

AssassinBossIronBallAtkWithRot::AssassinBossIronBallAtkWithRot(const InitArg& arg)
    : AssassinBossIronBallAttack(arg), mController(this) {}

AssassinBossIronBallAtkWithRot::~AssassinBossIronBallAtkWithRot() {
    // The explicit member destruction keeps the vtable pointer store that the original destructor
    // performs; the compiler would otherwise elide it as the destructor body is otherwise empty.
    mCentralAnchorName_s.~SafeStringBase<char>();
}

bool AssassinBossIronBallAtkWithRot::init_(sead::Heap* heap) {
    if (!AssassinBossIronBallAttack::init_(heap))
        return false;

    ASController& controller = mController;
    return controller.init(heap);
}

void AssassinBossIronBallAtkWithRot::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinBossIronBallAttack::enter_(params);
    mController.resetFlags();
    ASController& controller = mController;
    controller.enter(params);
    mAddAngleSign = static_cast<s8>(sead::GlobalRandom::instance()->getU32() & 2) - 1;
}

void AssassinBossIronBallAtkWithRot::leave_() {
    AssassinBossIronBallAttack::leave_();
    ASController& controller = mController;
    controller.leave();
}

void AssassinBossIronBallAtkWithRot::loadParams_() {
    AssassinBossIronBallAttack::loadParams_();
    ASController& controller = mController;
    controller.loadParams();
    getStaticParam(&mAddAngle_s, "AddAngle");
    getStaticParam(&mCentralAnchorName_s, "CentralAnchorName");
}

void AssassinBossIronBallAtkWithRot::calc_() {
    AssassinBossIronBallAttack::calc_();

    sead::Vector3f offset = *uking::ai::getEnemyTargetPos(mActor);
    const sead::Vector3f base = mActor->getMtx().getTranslation();
    offset -= base;

    sead::Vector3f angle = *mAddAngle_s;
    angle *= static_cast<f32>(mAddAngleSign);
    sead::Matrix34f mtx;
    mtx.makeR(angle);

    sead::Vector3f rotated;
    rotated.setRotated(mtx, offset);
    mController.mTargetPos = rotated + base;

    ASController& controller = mController;
    controller.calc();
}

// NON_MATCHING: pure instruction-selection difference; the compiler combines the first two float
// copies of this branch into one load/store pair instead of combining the two copies of the
// fallback branch. The position that is written to out is identical.
void AssassinBossIronBallAtkWithRot::calcTargetPos(sead::Vector3f* out) {
    if (auto* obj = ksys::act::findLinkReferenceObj(mActor, mCentralAnchorName_s,
                                                    sead::SafeString::cEmptyString, nullptr)) {
        *out = obj->getTranslate();
    } else {
        *out = mActor->getMtx().getTranslation();
    }
}

void AssassinBossIronBallAtkWithRot::calcAddAngle(sead::Vector3f* out) {
    *out = *mAddAngle_s * static_cast<f32>(mAddAngleSign);
}

}  // namespace uking::action
