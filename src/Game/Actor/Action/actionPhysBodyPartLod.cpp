#include "Game/Actor/Action/actionPhysBodyPartLod.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

PhysBodyPartLod::PhysBodyPartLod(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PhysBodyPartLod::~PhysBodyPartLod() = default;

bool PhysBodyPartLod::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PhysBodyPartLod::enter_(ksys::act::ai::InlineParamPack* params) {
    mBodyPartsAdded = false;
    applyBodyPartsLodLevel();
}

void PhysBodyPartLod::leave_() {
    ksys::act::ai::Action::leave_();
}

void PhysBodyPartLod::loadParams_() {
    getStaticParam(&mLodType_s, "LodType");
    getStaticParam(&mRemoveDistance_s, "RemoveDistance");
    getStaticParam(&mRemoveDistanceOffset_s, "RemoveDistanceOffset");
}

void PhysBodyPartLod::calc_() {
    applyBodyPartsLodLevel();
}

// NON_MATCHING: codegen only; the compiler allocates registers differently and schedules some of
// the actor-position loads/stores and the distance arithmetic in another order, which also makes
// the function a few bytes shorter. The emitted logic is identical.
void PhysBodyPartLod::applyBodyPartsLodLevel() {
    auto* actor = mActor;
    switch (*mLodType_s) {
    case 0: {
        ksys::phys::RigidBodySet* body = actor->getRigidBodyByName("BodyParts_00");
        if (!body)
            return;

        const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
        const bool has_no_rigid_body = body->hasNoRigidBodyWithFlag8(false);
        f32 dist = 0.0f;
        if (uking::act::hasPlayerProc()) {
            const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
            dist = (actor_pos - player_pos).length();
        }

        if (has_no_rigid_body) {
            if (dist <= *mRemoveDistance_s - *mRemoveDistanceOffset_s) {
                actor->getPhysics()->setMtxDirty();
                body->addToWorld();
            }
        } else if (dist >= *mRemoveDistance_s) {
            body->removeFromWorld();
        }
        break;
    }
    case 1: {
        ksys::phys::InstanceSet* physics = actor->getPhysics();
        if (!physics)
            return;

        sead::Vector3f pos = actor->getMtx().getTranslation();
        f32 min_dist = 100000.0f;
        s32 nearest_index = -1;
        const s32 num_sets = physics->getRigidBodySets().size();
        for (s32 i = 0; i < num_sets; ++i) {
            ksys::phys::RigidBodySet* set = physics->getRigidBodySets()[i];
            if (!set || set->getName().findIndex("BodyParts") == -1)
                continue;

            const s32 num_bodies = set->getRigidBodies().size();
            for (s32 j = 0; j < num_bodies; ++j) {
                ksys::phys::RigidBody* rigid_body = set->getRigidBodies()[j];
                if (!rigid_body)
                    continue;

                rigid_body->getPosition(&pos);
                f32 dist = 0.0f;
                if (uking::act::hasPlayerProc()) {
                    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
                    dist = (pos - player_pos).length();
                }
                if (dist < min_dist) {
                    min_dist = dist;
                    nearest_index = i;
                }
            }
        }

        if (min_dist < *mRemoveDistance_s) {
            if (nearest_index >= 0) {
                ksys::phys::RigidBodySet* set = physics->getRigidBodySet(nearest_index);
                if (set->hasNoRigidBodyWithFlag8(false))
                    set->addToWorld();
            }
        } else {
            nearest_index = -1;
        }

        for (s32 i = 0; i < num_sets; ++i) {
            if (i == nearest_index)
                continue;
            ksys::phys::RigidBodySet* set = physics->getRigidBodySets()[i];
            if (!set || set->getName().findIndex("BodyParts") == -1)
                continue;
            if (!set->hasNoRigidBodyWithFlag8(false))
                set->removeFromWorld();
        }
        break;
    }
    case 2: {
        if (mBodyPartsAdded)
            break;

        if (ksys::phys::InstanceSet* physics = actor->getPhysics()) {
            const s32 num_sets = physics->getRigidBodySets().size();
            for (s32 i = 0; i < num_sets; ++i) {
                ksys::phys::RigidBodySet* set = physics->getRigidBodySets()[i];
                if (!set || set->getName().findIndex("BodyParts") == -1)
                    continue;
                set->addToWorld();
            }
        }
        mBodyPartsAdded = true;
        break;
    }
    default:
        break;
    }
}

}  // namespace uking::action
