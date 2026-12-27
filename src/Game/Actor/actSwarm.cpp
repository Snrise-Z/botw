#include "Game/Actor/actSwarm.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <new>
#include <random/seadGlobalRandom.h>
#include <utility>

#include "Game/Actor/Damage/actSwarmDamageStatus.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarmBodyLink.h"
#include "Game/Actor/actSwarmCirclingPlacement.h"
#include "Game/Actor/actSwarmGridPlacement.h"
#include "Game/Actor/actSwarmMainBodyAabbPlacement.h"
#include "Game/Actor/actSwarmPlainUnit.h"
#include "Game/Actor/actSwarmRing8Placement.h"
#include "Game/Actor/actSwarmRingStackPlacement.h"
#include "Game/Actor/actSwarmUnitBird.h"
#include "Game/StasisMgrSecondaryBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asPoseBuffer.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace uking::act {

Swarm::Swarm(const CreateArg& arg) : Enemy(arg) {
    mASLists.fill(nullptr);
}

Swarm::~Swarm() = default;

Swarm* Swarm::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Swarm(arg);
}

// NON_MATCHING: The compiler retests the buffer size before the radius pass even though
// a positive visible count already implies that the buffer is nonempty.
void Swarm::getBoundingSphere(sead::Vector3f* out_center, f32* out_radius) {
    // Preparation fills every member slot. A present model must provide a first ModelInfo,
    // though that entry's ModelUnit can be null.
    const auto* first = mUnits[0];
    if (!first || !first->mModel)
        return;
    const auto* model_unit = first->mModel->getUnits().unsafeAt(0)->mModelUnit;
    if (!model_unit)
        return;

    sead::Vector3f center(0.0f, 0.0f, 0.0f);
    s32 count = 0;
    for (s32 i = 0; i < mUnits.size(); ++i) {
        const auto* unit = mUnits[i];
        if (unit->isReleased() || unit->isHidden())
            continue;
        center += unit->mLocalMtx.getTranslation();
        ++count;
    }

    f32 radius = 0.0f;
    if (count > 0) {
        center *= 1.0f / count;
        // All members use the bound of the first model unit, even if that member is hidden.
        const f32 unit_radius = model_unit->getUnitBound().getRadius();
        for (s32 i = 0; i < mUnits.size(); ++i) {
            const auto* unit = mUnits[i];
            if (unit->isReleased() || unit->isHidden())
                continue;
            const f32 extent = unit_radius + (center - unit->mLocalMtx.getTranslation()).length();
            if (radius < extent)
                radius = extent;
        }
    } else {
        getMtx().getTranslation(center);
    }
    *out_center = center;
    *out_radius = radius * 1.2f;
}

gsys::Model* Swarm::getSubModel(s32 index) {
    const auto* unit = mUnits[index];
    return unit ? unit->mModel : nullptr;
}

static void stopSwarmBodies(sead::Buffer<SwarmBodyLink>& bodies) {
    const s32 count = bodies.size();
    for (s32 i = 0; i < count; ++i)
        stopOrSyncSwarmBody(&bodies[i].mMotion, true);
}

void Swarm::onVelocityControlChanged(bool enabled) {
    if (!enabled)
        return;
    for (auto& slot : mCollisionSlots)
        updateSwarmCollisionSlotBody(&slot, true);
    stopSwarmBodies(mAttackBodies);
    stopSwarmBodies(mTargetBodies);
}

void Swarm::onModelOpacityApplied(f32 opacity) {
    for (s32 i = 0; i < mUnits.size(); ++i) {
        if (auto* unit = mUnits[i])
            unit->applyModelOpacity(opacity);
    }
}

bool Swarm::isCollisionSlotColliding(s32 index) const {
    const auto* body = mCollisionSlots[index].body;
    if (!body)
        return false;
    const auto* info = body->getCollisionInfo();
    return info && info->getCollidingBodies().size() != 0;
}

void Swarm::releaseUnit(SwarmUnitBase* unit) {
    if (unit && unit->mActor == this && !unit->isReleased()) {
        --mNumActiveUnits;
        unit->mFlags.setBit(0);
    }
}

Swarm::InitResult Swarm::init_() {
    const auto result = Enemy::init_();
    if (u32(result) == 0)
        return result;

    // The distance grows with the cube root of the unit count; the actor stores its square.
    if (!isPlayingOneHitObliteratorQuest() || getName() == "Enemy_Bee_Swarm")
        mDeleteDistanceSq = getDeleteDistanceSq() * sead::Mathf::pow(mUnits.size(), 2.0f / 3.0f);
    return InitResult::Ok;
}

// NON_MATCHING: The four -1 slot initializers are combined into wider stores and the
// same value is saved across construction of the message receiver's actor link.
DamageStatus* Swarm::createDamageStatus(sead::Heap* heap) {
    return new (heap, 8) SwarmDamageStatus(this);
}

void Swarm::enterCalcSetup() {
    Enemy::enterCalcSetup();
    for (auto* list : mASLists) {
        if (list)
            list->resetAllSequences();
    }
    for (s32 i = 0; i < mUnits.size(); ++i) {
        auto* unit = mUnits[i];
        if (unit && unit->mModel)
            unit->mModel->setVisible(true, 0);
    }
}

void Swarm::startModelAnimation() {
    for (auto* list : mASLists) {
        if (list)
            list->resetPoseForAnimationStart();
    }
    ksys::act::Actor::startModelAnimation();
}

void Swarm::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    Enemy::preCalcBegin(setter);
    if (getActorFlags2().isAnyOn({ActorFlag2::IsDeleted, ActorFlag2::IsGearMgrTarget}) ||
        !getSpecialJobTypesMaskOverride().isOnBit(s32(ksys::act::JobType::PreCalc)))
        return;
    for (auto* list : mASLists) {
        if (list)
            list->prepareSequenceSetsForCalc();
    }
}

// NON_MATCHING: The compiler hoists the bool-to-s32 conversion for applyAnimationToModel
// out of the AS list loop.
void Swarm::updateAS(bool skip_physics_update, bool update_model) {
    for (auto* list : mASLists) {
        if (!list)
            continue;
        list->processPoseRequests(
            getSpecialJobTypesMaskOverride().isOnBit(s32(ksys::act::JobType::PreCalc)));
        list->updatePoseBlendState();
        list->updateAnmBindTargets(false);
        list->applyAnimationToModel(skip_physics_update, false);
    }
}

// NON_MATCHING: The signed material flag byte is extracted from the ASList flag word
// rather than being loaded directly.
void Swarm::blendPosesIntoModels() {
    for (auto* list : mASLists) {
        if (list) {
            list->mPoseBuffer->blendIntoModel(list->mModel, false);
            list->updateMatrixFromBoneAndResetBone();
        }
    }

    // The first member of each group already has its own skeletal animation.
    for (s32 i = mASLists.size(); i < mUnits.size(); ++i) {
        auto* unit = mUnits[i];
        if (!unit || unit->isReleased())
            continue;
        if (auto* source = mUnits[i % mASLists.size()])
            source->mModel->applyAnimationTo(unit->mModel, 1);
    }

    // Material animation includes the first member. Members use the same ModelList, and
    // each selected index must still refer to a ModelNW in the destination model.
    for (s32 group = 0; group < mASLists.size(); ++group) {
        const auto* list = mASLists[group];
        if (!list || s8(list->mFlags >> 8) <= 0)
            continue;
        for (s32 i = group; i < mUnits.size(); i += mASLists.size()) {
            auto* unit = mUnits[i];
            if (!unit || unit->isReleased())
                continue;
            if (auto* source = mUnits[group])
                source->mModel->applyAnimationTo(unit->mModel, 2);
        }
    }
}

void Swarm::postCalc() {
    if (getActorFlags2().isOff(ActorFlag2::IsGearMgrTarget) &&
        !isSpecialJobType(ksys::act::JobType::PreCalc)) {
        for (s32 i = 0; i < mUnits.size(); ++i) {
            auto* unit = mUnits[i];
            if (!unit)
                continue;
            unit->applyVelocity();
            auto* model = unit->mModel;
            model->setScale(unit->mScale * getScale());
            model->setMtxNoUpdate(unit->mLocalMtx);
            model->updateWorldMatrix();
        }
    }
    Enemy::postCalc();
    mInverseMtx.setInverse(getMtx());
}

bool Swarm::startPreparingForPreDelete_() {
    // Request deletion for every unit, even if other models are still being drawn.
    bool ready = true;
    for (s32 i = 0; i < mUnits.size(); ++i) {
        if (auto* unit = mUnits[i])
            ready &= unit->requestModelDelete();
    }
    if (!ready)
        return false;
    return Enemy::startPreparingForPreDelete_();
}

static void releaseSwarmBodies(sead::Buffer<SwarmBodyLink>& bodies,
                               ksys::phys::InstanceSet* physics) {
    const s32 count = bodies.size();
    for (s32 i = 0; i < count; ++i)
        releaseSwarmUnitRigidBody(&bodies[i], physics);
    bodies.freeBuffer();
}

void Swarm::preDelete2_(const PreDeleteArg& arg) {
    auto* physics = getPhysics();
    releaseSwarmBodies(mAttackBodies, physics);
    releaseSwarmBodies(mTargetBodies, physics);
    for (auto& slot : mCollisionSlots) {
        if (slot.body) {
            physics->destroyExtraRigidBody(slot.body);
            slot.body = nullptr;
        }
        if (slot.collisionInfo) {
            ksys::phys::CollisionInfo::free(slot.collisionInfo);
            slot.collisionInfo = nullptr;
        }
    }

    for (auto& list : mASLists) {
        if (list) {
            delete list;
            list = nullptr;
        }
    }
    for (s32 i = 0; i < mUnits.size(); ++i) {
        if (mUnits[i]) {
            mUnits[i]->finalizeModel();
            delete mUnits[i];
            mUnits[i] = nullptr;
        }
    }
    mUnits.freeBuffer();
    mUnitModelData.freeBuffer();
    delete mPlacement;
    Enemy::preDelete2_(arg);
}

void Swarm::setMtx(const sead::Matrix34f& mtx, bool warp, bool update_cloth) {
    ksys::act::Actor::setMtx(mtx, warp, update_cloth);
    mInverseMtx.setInverse(getMtx());
}

void Swarm::destroyModels() {
    // Keep the buffers until the unit's final cleanup in preDelete2_.
    for (s32 i = 0; i < mUnits.size(); ++i) {
        auto* unit = mUnits[i];
        if (!unit)
            continue;
        if (unit->mModel) {
            const s32 count = unit->mTextureBindings.size();
            for (s32 j = 0; j < count; ++j)
                unit->mTextureBindings[j].finalize();
            gsys::Model::destroy(unit->mModel);
            unit->mModel = nullptr;
        }
        for (s32 j = 0; j < unit->mNumModelResources; ++j)
            unit->mModelResources[j].unloadAndResetUnitDeferredUnload();
    }
}

bool Swarm::handleActorMessage(const ksys::Message* message) {
    constexpr s32 cStasisOn = 0x03000003;
    constexpr s32 cStasisOff = 0x03000004;
    if (message->getType().value == cStasisOn) {
        Enemy::handleActorMessage(message);
        mIsStasised = true;
        if (auto* stasis = ksys::act::ActorSystem::instance()->getStasisMgr())
            stasis->sendMessageToActor(this, cStasisOff, true);
        return true;
    }
    if (message->getType().value == cStasisOff) {
        Enemy::handleActorMessage(message);
        clearFlag(ActorFlag::IsStasisTarget);
        return true;
    }
    return Enemy::handleActorMessage(message);
}

void Swarm::removeTargetBodiesFromWorld(ksys::act::Actor* actor) {
    auto* swarm = sead::DynamicCast<Swarm>(actor);
    if (!swarm)
        return;
    for (s32 i = 0; i < swarm->mTargetBodies.size(); ++i) {
        if (auto* body = swarm->mTargetBodies[i].mMotion.body)
            body->removeFromWorld();
    }
}

void Swarm::addTargetBodiesToWorld(ksys::act::Actor* actor) {
    auto* swarm = sead::DynamicCast<Swarm>(actor);
    if (!swarm)
        return;
    for (s32 i = 0; i < swarm->mTargetBodies.size(); ++i) {
        if (auto* body = swarm->mTargetBodies[i].mMotion.body)
            body->addToWorld();
    }
}

// Empty in the original; the name is inferred from the call site in AddSwarmMove::enter_.
void Swarm::setMaterialAnim(const sead::SafeString& name) {}

SwarmBodyLink::~SwarmBodyLink() = default;
SwarmBodyLink::Motion::~Motion() = default;

SwarmPlainUnit::SwarmPlainUnit() = default;

// Grid and ring formations keep the existing movement settings. Only circling resets them.
void SwarmPlacement::resetMovement(Swarm* swarm) {}

SwarmGridPlacement::SwarmGridPlacement() = default;
SwarmGridPlacement::~SwarmGridPlacement() = default;

s32 SwarmGridPlacement::getAttackBodyCount(s32 num_units) const {
    return sead::Mathi::max(num_units / 9, 1);
}

s32 SwarmGridPlacement::getTargetBodyCount(s32 num_units) const {
    return sead::Mathi::max(num_units / 9, 1);
}

static inline void attachGridBodies(SwarmPlacement::Bodies& bodies,
                                    const SwarmPlacement::Units& units) {
    const s32 num_units = units.size();
    const s32 num_bodies = bodies.size();
    const s32 num_layers = num_units / 9;
    if (num_layers == 0) {
        for (s32 i = 0; i < num_bodies; ++i)
            attachSwarmBodyToUnit(&bodies[i], units[i * num_units / num_bodies]);
        return;
    }

    // Each complete layer is a three-by-three grid. Its central unit carries the body.
    for (s32 i = 0; i < num_bodies; ++i) {
        const s32 layer = i * num_layers / num_bodies;
        if (layer < num_layers)
            attachSwarmBodyToUnit(&bodies[i], units[layer * 9 + 4]);
        else
            detachSwarmBodyFromUnit(&bodies[i]);
    }
}

// NON_MATCHING: The compiler interchanges the layer numerator and unit count registers
// and schedules the body stride increment after the numerator increment.
void SwarmGridPlacement::attachAttackBodies(Bodies& bodies, const Units& units) {
    attachGridBodies(bodies, units);
}

// NON_MATCHING: The compiler interchanges the layer numerator and unit count registers
// and schedules the body stride increment after the numerator increment.
void SwarmGridPlacement::attachTargetBodies(Bodies& bodies, const Units& units) {
    attachGridBodies(bodies, units);
}

// NON_MATCHING: Only the operands of the final addition of layer depth and Z jitter are reversed.
void SwarmGridPlacement::placeUnits(Swarm* swarm, SetUnitPos set_pos) {
    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        const f32 x = (i % 3 - 1) * 2.5f + sead::GlobalRandom::instance()->getF32Range(-0.8f, 0.8f);
        const f32 y =
            (i / 3 % 3 - 1) * 2.0f + sead::GlobalRandom::instance()->getF32Range(-0.8f, 0.8f);
        const f32 z = i / 9 * -1.8f + sead::GlobalRandom::instance()->getF32() * -0.5f;
        const sead::Vector3f pos(x, y, z);
        set_pos(swarm->mUnits[i], pos);
    }
}

// Ring formations put the units on their central axis first. Each body follows one of these.
static inline void attachRingBodies(SwarmPlacement::Bodies& bodies,
                                    const SwarmPlacement::Units& units, s32 num_centers) {
    if (bodies.size() <= 0)
        return;
    const s32 step = num_centers / bodies.size();
    for (s32 i = 0; i < bodies.size(); ++i)
        attachSwarmBodyToUnit(&bodies[i], units[i * step]);
}

static inline sead::Vector3f firstRingCenter() {
    sead::Vector3f pos;
    pos.x = sead::GlobalRandom::instance()->getF32Range(-0.1f, 0.1f);
    pos.y = sead::GlobalRandom::instance()->getF32Range(-0.1f, 0.1f);
    pos.z = 0.0f;
    return pos;
}

static inline sead::Vector3f ringCenter(f32 layer) {
    sead::Vector3f pos;
    pos.x = sead::GlobalRandom::instance()->getF32Range(-0.5f, 0.5f);
    pos.y = sead::GlobalRandom::instance()->getF32Range(-0.5f, 0.5f);
    pos.z = sead::GlobalRandom::instance()->getF32() * -0.5f - layer;
    return pos;
}

static s32 getStackLayerCount(s32 num_units) {
    return num_units * 2 / 13;
}

SwarmRingStackPlacement::SwarmRingStackPlacement() = default;
SwarmRingStackPlacement::~SwarmRingStackPlacement() = default;

// NON_MATCHING: The ring size stays in a register across the random draws rather than
// spilling to the stack. The layer-to-float conversions are scheduled earlier.
void SwarmRingStackPlacement::placeUnits(Swarm* swarm, SetUnitPos set_pos) {
    auto pos = firstRingCenter();
    set_pos(swarm->mUnits[0], pos);
    const s32 num_layers = getStackLayerCount(swarm->mUnits.size());
    s32 layer = 0;
    s32 index = 0;
    for (s32 i = 1; i < swarm->mUnits.size(); ++i) {
        if (i < num_layers) {
            pos = ringCenter(i);
            set_pos(swarm->mUnits[i], pos);
        } else if (layer < num_layers) {
            // Taper the stack by reducing both the number of units and the radius of each ring.
            constexpr s32 front_count = 8;
            constexpr s32 back_count = 3;
            const s32 count = front_count + layer * (back_count - front_count) / num_layers;
            const f32 step = sead::Mathf::pi2() / count;
            const f32 half_step = step * 0.5f;
            const f32 radius =
                (count + 1) * sead::GlobalRandom::instance()->getF32Range(0.8f, 1.8f) / 9.0f;
            const f32 angle =
                index * step + sead::GlobalRandom::instance()->getF32Range(-half_step, half_step);
            const f32 z =
                -static_cast<f32>(layer) - sead::GlobalRandom::instance()->getF32() * 0.5f;
            pos.set(sead::Mathf::cos(angle) * radius, sead::Mathf::sin(angle) * radius, z);
            set_pos(swarm->mUnits[i], pos);
            if (++index >= count) {
                index = 0;
                ++layer;
            }
        } else {
            pos = ringCenter(layer);
            set_pos(swarm->mUnits[i], pos);
            ++layer;
        }
    }
}

// NON_MATCHING: The loop uses a one-based induction variable and subtracts one for
// the body bounds check. The center stride and selected indices are unchanged.
void SwarmRingStackPlacement::attachAttackBodies(Bodies& bodies, const Units& units) {
    attachRingBodies(bodies, units, getStackLayerCount(units.size()));
}

// NON_MATCHING: The loop uses a one-based induction variable and subtracts one for
// the body bounds check. The center stride and selected indices are unchanged.
void SwarmRingStackPlacement::attachTargetBodies(Bodies& bodies, const Units& units) {
    attachRingBodies(bodies, units, getStackLayerCount(units.size()));
}

s32 SwarmRingStackPlacement::getAttackBodyCount(s32 num_units) const {
    return getStackLayerCount(num_units);
}

s32 SwarmRingStackPlacement::getTargetBodyCount(s32 num_units) const {
    return getStackLayerCount(num_units);
}

static s32 getEightUnitRingCount(s32 num_units) {
    return num_units / 9;
}

SwarmRing8Placement::SwarmRing8Placement() = default;
SwarmRing8Placement::~SwarmRing8Placement() = default;

// NON_MATCHING: The depth is converted to float earlier, and both paths share the final
// position stores instead of storing the center and perimeter points separately.
void SwarmRing8Placement::placeUnits(Swarm* swarm, SetUnitPos set_pos) {
    auto pos = firstRingCenter();
    set_pos(swarm->mUnits[0], pos);
    const s32 num_layers = getEightUnitRingCount(swarm->mUnits.size());
    const f32 step = sead::Mathf::pi2() / 8;
    for (s32 i = 1; i < swarm->mUnits.size(); ++i) {
        if (i < num_layers) {
            pos = ringCenter(i);
        } else {
            const s32 index = i - num_layers;
            const f32 depth = index / 8;
            const f32 radius = sead::GlobalRandom::instance()->getF32Range(0.8f, 1.8f);
            const f32 angle = index % 8 * step + sead::GlobalRandom::instance()->getF32Range(
                                                     -step * 0.5f, step * 0.5f);
            const f32 z = sead::GlobalRandom::instance()->getF32() * -0.5f - depth;
            pos.set(radius * sead::Mathf::cos(angle), radius * sead::Mathf::sin(angle), z);
        }
        set_pos(swarm->mUnits[i], pos);
    }
}

// NON_MATCHING: The unit count is sign-extended earlier and the body bounds check uses
// a one-based induction variable minus one. The same ring centers are attached.
void SwarmRing8Placement::attachAttackBodies(Bodies& bodies, const Units& units) {
    attachRingBodies(bodies, units, getEightUnitRingCount(units.size()));
}

// NON_MATCHING: The unit count is sign-extended earlier and the body bounds check uses
// a one-based induction variable minus one. The same ring centers are attached.
void SwarmRing8Placement::attachTargetBodies(Bodies& bodies, const Units& units) {
    attachRingBodies(bodies, units, getEightUnitRingCount(units.size()));
}

s32 SwarmRing8Placement::getAttackBodyCount(s32 num_units) const {
    return getEightUnitRingCount(num_units);
}

s32 SwarmRing8Placement::getTargetBodyCount(s32 num_units) const {
    return getEightUnitRingCount(num_units);
}

SwarmCirclingPlacement::SwarmCirclingPlacement() = default;
SwarmCirclingPlacement::~SwarmCirclingPlacement() = default;

void SwarmCirclingPlacement::resetMovement(Swarm* swarm) {
    swarm->mMoveController.moveMode = 0;
    swarm->mMoveController.rotationMode = 0;
}

static f32 getCircleParam(const ksys::act::ai::RootAi* ai, const char* name, f32 default_value) {
    const f32* value = nullptr;
    if (!ai->getMapUnitParam(&value, name))
        return default_value;
    const f32 param = *value;
    return param >= 0.0f ? param : default_value;
}

// NON_MATCHING: The compiler selects the map parameter defaults with conditional moves
// rather than branches and schedules the independent rotation products differently.
void SwarmCirclingPlacement::placeUnits(Swarm* swarm, SetUnitPos set_pos) {
    const auto* ai = swarm->getRootAi();
    if (!ai)
        return;

    f32 min_radius = getCircleParam(ai, "CreateMinRadius", 30.0f);
    f32 max_radius = getCircleParam(ai, "CreateMaxRadius", 70.0f);
    if (min_radius > max_radius)
        std::swap(min_radius, max_radius);
    const f32 height = getCircleParam(ai, "CreateHeightRange", 25.0f);
    f32 min_round = getCircleParam(ai, "RoundMinRadius", 15.0f);
    f32 max_round = getCircleParam(ai, "RoundMaxRadius", 20.0f);
    if (min_round > max_round)
        std::swap(min_round, max_round);

    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        const f32 angle = sead::GlobalRandom::instance()->getF32() * sead::Mathf::pi2();
        const f32 rate =
            sead::Mathf::sin(sead::GlobalRandom::instance()->getF32() * sead::Mathf::piHalf());
        const f32 radius = min_radius + (max_radius - min_radius) * rate;
        const f32 y = sead::GlobalRandom::instance()->getF32Range(-height, height);
        sead::Matrix33f rotation;
        rotation.makeR({0.0f, angle, 0.0f});
        auto pos = sead::Vector3f::ez;
        pos.mul(rotation);
        const f32 length = pos.length();
        if (length > 0.0f)
            pos *= radius / length;
        pos.y = y;

        if (auto* bird = sead::DynamicCast<SwarmUnitBird>(swarm->mUnits[i])) {
            set_pos(bird, pos);
            bird->mCircleRadius = sead::GlobalRandom::instance()->getF32Range(min_round, max_round);
            bird->randomizeBankAngle();
            bird->randomizePhase();
            bird->mSubAccRate = 0.3f;
        }
    }
}

static inline void attachCirclingBodies(SwarmPlacement::Bodies& bodies,
                                        const SwarmPlacement::Units& units) {
    for (s32 i = 0; i < bodies.size(); ++i)
        attachSwarmBodyToUnit(&bodies[i], units[i]);
}

// NON_MATCHING: The two registers advancing the body and unit buffers are exchanged.
void SwarmCirclingPlacement::attachAttackBodies(Bodies& bodies, const Units& units) {
    attachCirclingBodies(bodies, units);
}

// NON_MATCHING: The two registers advancing the body and unit buffers are exchanged.
void SwarmCirclingPlacement::attachTargetBodies(Bodies& bodies, const Units& units) {
    attachCirclingBodies(bodies, units);
}

s32 SwarmCirclingPlacement::getAttackBodyCount(s32 num_units) const {
    return num_units;
}

s32 SwarmCirclingPlacement::getTargetBodyCount(s32 num_units) const {
    return num_units;
}

SwarmMainBodyAabbPlacement::SwarmMainBodyAabbPlacement() = default;
SwarmMainBodyAabbPlacement::~SwarmMainBodyAabbPlacement() = default;

s32 SwarmMainBodyAabbPlacement::getAttackBodyCount(s32 num_units) const {
    return 1;
}

s32 SwarmMainBodyAabbPlacement::getTargetBodyCount(s32 num_units) const {
    return 1;
}

static inline void attachMainBody(SwarmPlacement::Bodies& bodies) {
    const s32 count = bodies.size();
    if (count < 1)
        return;
    attachSwarmBodyToUnit(&bodies[0], nullptr);
    for (s32 i = 1; i != count; ++i)
        detachSwarmBodyFromUnit(&bodies[i]);
}

void SwarmMainBodyAabbPlacement::attachAttackBodies(Bodies& bodies, const Units& units) {
    attachMainBody(bodies);
}

void SwarmMainBodyAabbPlacement::attachTargetBodies(Bodies& bodies, const Units& units) {
    attachMainBody(bodies);
}

void SwarmMainBodyAabbPlacement::placeUnits(Swarm* swarm, SetUnitPos set_pos) {
    auto* body = getPhysicsMainBodyNullSafe(swarm);
    if (!body)
        return;

    sead::BoundBox3f box;
    body->getAabbInLocal(&box);
    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;

        const auto& min = box.getMin();
        const auto& max = box.getMax();
        const f32 x = sead::GlobalRandom::instance()->getF32Range(min.x, max.x);
        const f32 y = sead::GlobalRandom::instance()->getF32Range(min.y, max.y);
        const f32 z = sead::GlobalRandom::instance()->getF32Range(min.z, max.z);
        set_pos(unit, {x, y, z});
    }
}

}  // namespace uking::act
