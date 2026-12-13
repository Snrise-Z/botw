#include "Game/Actor/Action/actionDemoBeastGanonGrudgeDrop.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

DemoBeastGanonGrudgeDrop::DemoBeastGanonGrudgeDrop(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

DemoBeastGanonGrudgeDrop::~DemoBeastGanonGrudgeDrop() = default;

bool DemoBeastGanonGrudgeDrop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoBeastGanonGrudgeDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_d.cstr(), true, 0, 0, -1.0f);
    mTimer = static_cast<f32>(*mTimer_d);

    auto* creator = ksys::act::ActorCreator::instance();
    if (!creator)
        return setFailed();

    ksys::act::InstParamPack pack;
    pack->addPosition(getActor()->getMtx().getTranslation());

    creator->requestCreateActor(mGrudeRainObject_s.cstr(),
                                ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mHandle,
                                &pack, nullptr, 1);
    mState = WaitForCreatedActor;
}

void DemoBeastGanonGrudgeDrop::leave_() {
    ksys::act::ai::Action::leave_();
}

void DemoBeastGanonGrudgeDrop::loadParams_() {
    getStaticParam(&mGrudeRainObject_s, "GrudeRainObject");
    getDynamicParam(&mTimer_d, "Timer");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mFallPoint1_d, "FallPoint1");
}

// NON_MATCHING: only the order of the floating-point additions that build the fall position
// differs; the additions are commutative and the computed result is identical.
void DemoBeastGanonGrudgeDrop::calc_() {
    switch (mState) {
    case WaitForCreatedActor:
        if (mHandle.hasProcCreationFailed()) {
            setFailed();
        } else if (mHandle.isProcReady()) {
            const sead::Vector3f fall = *mFallPoint1_d;
            sead::Matrix34f mtx = getActor()->getMtx();
            const sead::Vector3f pos = mtx * fall;
            mtx.setTranslation(pos);

            auto* proc = mHandle.releaseAndWakeProc();
            if (!sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
                setFailed();
                return;
            }

            auto* actor = static_cast<ksys::act::Actor*>(proc);
            sead::Vector3f scale = sead::Vector3f::ones;
            actor->setMatrix(mtx, &scale);
            actor->linkToActor(getActor());
            mState = Falling;
        }
        break;
    case Falling:
        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer <= 0.0f)
            setFinished();
        break;
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
