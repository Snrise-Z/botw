#include "Game/Actor/actBeam.h"

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

Beam::Beam(const CreateArg& arg) : BeamBase(arg) {}

Beam::~Beam() {
    // The null statement keeps the destructor user-provided, so the compiler emits the update of
    // the object's vtable pointer like the original does.
    ;
}

Beam* Beam::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Beam(arg);
}

bool Beam::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    return BeamBase::prepareInit_(heap, arg);
}

void Beam::onEnterCalcInit() {
    BeamBase::onEnterCalcInit();

    mMainBody = getMainBody();
    mAttackBody = findPhysicsBodyByName("Atk", "AtkBody");
}

void Beam::postCalc() {
    BeamBase::postCalc();
}

// NON_MATCHING: the compiler materialises the end() iterator used by the contact point range
// check instead of folding it into the comparison, and masks the hit flags slightly later; the
// checks performed and the values stored are identical.
void Beam::updateMtxFromPhysics() {
    if (hasAttackInfo(this)) {
        auto* info = getAttackInfo(this, 0);
        const u32 flags = info->mFlags;
        mMainBody->setPosition(info->mPosition, ksys::phys::PropagateToLinkedMotions{true});
        mAttackBody->setPosition(info->mPosition, ksys::phys::PropagateToLinkedMotions{true});

        // Guarded, parried or reflected hits move the beam to the hit position.
        if (flags & 0xb) {
            mMtx = mMainBody->getTransform();
            onMtxUpdated();
            updateTailEffect(info->mPosition, mTailPos);
            setTailPos(info->mPosition);
        }
    } else {
        auto* contact_point_info = mMainBody->getContactPointInfo();
        if (contact_point_info != nullptr && contact_point_info->getNumContactPoints() != 0 &&
            contact_point_info->begin() != contact_point_info->end()) {
            const sead::Vector3f pos = contact_point_info->begin().getPointPosition(
                ksys::phys::ContactPointInfo::Iterator::Point::BodyB);

            sead::Matrix34f mtx = mMainBody->getTransform();
            mtx.setTranslation(pos);
            mMainBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
            mAttackBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
        }
    }

    BeamBase::updateMtxFromPhysics();
}

void Beam::getStartPos(sead::Vector3f* out) {
    mMainBody->getPosition(out);
}

}  // namespace uking::act
