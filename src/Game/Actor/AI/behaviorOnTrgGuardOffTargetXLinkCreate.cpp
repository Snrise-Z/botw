#include "Game/Actor/AI/behaviorOnTrgGuardOffTargetXLinkCreate.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::behavior {

OnTrgGuardOffTargetXLinkCreate::OnTrgGuardOffTargetXLinkCreate(const InitArg& arg)
    : OnTrgGuardOffTargetXLinkCreateBase(arg) {}

OnTrgGuardOffTargetXLinkCreate::~OnTrgGuardOffTargetXLinkCreate() = default;

bool OnTrgGuardOffTargetXLinkCreate::init_(sead::Heap* heap) {
    return OnTrgGuardOffTargetXLinkCreateBase::init_(heap);
}

void OnTrgGuardOffTargetXLinkCreate::enter() {
    OnTrgGuardOffTargetXLinkCreateBase::enter();
}

void OnTrgGuardOffTargetXLinkCreate::calc() {
    OnTrgGuardOffTargetXLinkCreateBase::calc();
}

void OnTrgGuardOffTargetXLinkCreate::leave() {
    OnTrgGuardOffTargetXLinkCreateBase::leave();
}

void OnTrgGuardOffTargetXLinkCreate::loadParams() {
    OnTrgGuardOffTargetXLinkCreateBase::loadParams();
}

// NON_MATCHING: The original passes an extra zero to makeMtxFromForwardAndUp. The callee never
// reads it, and the project's four-argument declaration produces the same transform.
void OnTrgGuardOffTargetXLinkCreate::setXLinkMtx(eft::Effect* effect) {
    sead::Matrix34f mtx;
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f forward = *uking::ai::getEnemyTargetPos(mActor);
    forward -= pos;
    forward.y = 0.0f;
    forward.normalize();

    ksys::util::makeMtxFromForwardAndUp(&mtx, forward, sead::Vector3f::ey, pos);
    effect->setMtxELink(mtx);
}

}  // namespace uking::behavior
