#include "Game/Actor/Action/actionForkChemicalChuchuAttack.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2EventELink.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

ForkChemicalChuchuAttack::ForkChemicalChuchuAttack(const InitArg& arg)
    : ForkNoWeaponAttackAllTime(arg) {}

ForkChemicalChuchuAttack::~ForkChemicalChuchuAttack() = default;

bool ForkChemicalChuchuAttack::init_(sead::Heap* heap) {
    if (!ForkNoWeaponAttackAllTime::init_(heap))
        return false;

    auto* body =
        mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName1_s.cstr());
    if (auto* sphere = sead::DynamicCast<ksys::phys::SphereRigidBody>(body)) {
        mBody = sphere;
        mRadius = sphere->getRadius();
    } else {
        mBody = nullptr;
    }

    return true;
}

void ForkChemicalChuchuAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkNoWeaponAttackAllTime::enter_(params);
    mState = State::Start;
    mTimer = 0.0f;
}

void ForkChemicalChuchuAttack::leave_() {
    if (mBody)
        mBody->setRadius(mRadius);

    ForkNoWeaponAttackAllTime::leave_();
}

void ForkChemicalChuchuAttack::loadParams_() {
    ForkNoWeaponAttackAllTime::loadParams_();
    getStaticParam(&mLandAtkTime_s, "LandAtkTime");
    getStaticParam(&mLandAtkRadius_s, "LandAtkRadius");
}

// NON_MATCHING: in the fallback path the effect handle is read by re-forming the effect
// member's address from the object pointer instead of through a temporary that is shared with
// the emit call; only the register allocation differs.
void ForkChemicalChuchuAttack::updateAttackSphereAndEffect() {
    const f32 radius = *mLandAtkRadius_s;
    if (mBody)
        mBody->setRadius(radius);

    ksys::xlink::xlinkSearchAndEmit(getActor(), "ChemicalAttack", ksys::xlink::SearchType::Both,
                                    &mEffect);

    if (mBody) {
        sead::Matrix34f mtx = mBody->getTransform();
        auto* event = static_cast<xlink2::EventELink*>(mEffect.mELink.getEvent());
        if (event == nullptr || event->getCreateId() != u32(mEffect.mELink.getCreateId()))
            return;

        auto& param = *reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(
            reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
        param.matrix34f = mtx;
        param.scale.set(radius, radius, radius);
        param.flag1.setBit(3);
    } else {
        auto* event = static_cast<xlink2::EventELink*>(mEffect.mELink.getEvent());
        if (event == nullptr || event->getCreateId() != u32(mEffect.mELink.getCreateId()))
            return;

        auto& param = *reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(
            reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
        param.matrix34f = getActor()->getMtx();
        param.scale.set(radius, radius, radius);
        param.flag1.setBit(3);
    }
}

// NON_MATCHING: the compiler orders the state comparisons differently and schedules the effect
// matrix/radius writes in a different order; the operations and the emitted results are
// identical.
void ForkChemicalChuchuAttack::calc_() {
    ForkNoWeaponAttackAllTime::calc_();

    if (mState == State::WaitLanding) {
        if (uking::act::isBgGroundHit(getActor(), false)) {
            mState = State::Landing;
            mTimer = static_cast<f32>(*mLandAtkTime_s);
            updateAttackSphereAndEffect();
        }
    } else if (mState == State::Start) {
        mState = State::WaitLanding;
    } else {
        sead::Matrix34f mtx = mBody->getTransform();

        auto* event = static_cast<xlink2::EventELink*>(mEffect.mELink.getEvent());
        if (event != nullptr && event->getCreateId() == u32(mEffect.mELink.getCreateId())) {
            auto& param = *reinterpret_cast<xlink2::EventELink::DelayEmitParam*>(
                reinterpret_cast<u8*>(event) + sizeof(xlink2::Event));
            param.matrix34f = mtx;
            param.scale.set(*mLandAtkRadius_s, *mLandAtkRadius_s, *mLandAtkRadius_s);
            param.flag1.setBit(3);
        }

        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer <= 0.0f) {
            mState = State::Done;
            ForkNoWeaponAttackBase::deactivateAttack();
            setFinished();
        }
    }
}

}  // namespace uking::action
