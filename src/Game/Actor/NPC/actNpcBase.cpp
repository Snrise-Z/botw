#include "Game/Actor/NPC/actNpcBase.h"

#include <math/seadVector.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"
#include "gsys/gsysModel.h"

namespace uking::act {

NPCBase::NPCBase(const ksys::act::BaseProc::CreateArg& arg) : Actor(arg) {
    mJobPriority = 2;
}

NPCBase::~NPCBase() {
    // The original destructor stores the class's vtable pointers before it releases the members.
    // A destructor whose body is trivial does not get those stores, so the rail mover is
    // destroyed explicitly; the optimiser then drops the rail mover's own vtable store again.
    mRailMover.~RailMover();
}

bool NPCBase::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    return true;
}

void NPCBase::onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) {}

void NPCBase::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {}

void NPCBase::enterCalcSetup() {
    mASList->setBone(sead::SafeString("Root"));

    if (mPhysics) {
        if (auto* body = mPhysics->findRigidBody("Tgt", "Body"))
            body->addToWorld();
        if (auto* body = mPhysics->findRigidBody("Body", "Body"))
            body->addToWorld();
    }
}

// NON_MATCHING: the compiler orders the independent floating point operations and the store of
// the facing direction differently (the store happens one operation earlier and the multiply and
// add operations are scheduled in another order); the instruction count and the behaviour are
// the same as the original.
void NPCBase::onEnterCalcInit() {
    if (mModel) {
        mModel->setScale(mScale);
        mModel->setMtxNoUpdate(mMtx);
        mASList->setBone(sead::SafeString("Root"));
    }

    if (mPhysics)
        mPhysics->setMtxDirty();

    if (auto* cc = getCharacterController()) {
        cc->setMtxForWarp(mMtx);

        // Turn the controller towards the front of the actor, ignoring the pitch.
        sead::Vector3f dir;
        dir.x = mMtx.m[0][2];
        dir.y = 0.0f;
        dir.z = mMtx.m[2][2];
        dir.normalize();

        cc->setRequestedVelocity(dir);
        cc->addToWorld();
    }

    if (auto* nav_mesh = getNavMeshCharacter()) {
        ksys::phys::HavokAI::instance()->unregisterCharacter(nav_mesh);
        nav_mesh->setPosition(mMtx.getTranslation());
        nav_mesh->setSearchDirection(sead::Vector3f(mMtx.m[0][2], mMtx.m[1][2], mMtx.m[2][2]));
    }
}

void NPCBase::preCalc() {}

void NPCBase::postCalc() {}

void NPCBase::reloadPlacementParamsForDebug() {}

void NPCBase::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    if (mActorFlags2.isOn(ActorFlag2::PlayerControl))
        updateModelAnimationFrameRate(this, setter);
}

void NPCBase::setQuestTriggerEventStrings(const char* event_name, const char* entry_point,
                                          const char* type) {
    mQuestTriggerEventName.copy(event_name);
    mQuestTriggerEntryPoint.copy(entry_point);
    mQuestTriggerType.copy(type);
}

}  // namespace uking::act
