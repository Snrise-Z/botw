#include "KingSystem/Physics/RigidBody/physRigidBodyRequestMgr.h"
#include <Havok/Physics2012/Dynamics/World/hkpWorld.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/Physics/physMaterialMask.h"

namespace ksys::phys {

static RigidBodyRequestMgr::Config sRigidBodyRequestMgrConfig;
static bool sEnableLinearVelocityChecks;
// External linkage so the load is not constant-folded to true.
KSYS_VISIBILITY_HIDDEN bool sWaterEnabled = true;

RigidBodyRequestMgr::RigidBodyRequestMgr() = default;

RigidBodyRequestMgr::~RigidBodyRequestMgr() {
    for (int i = 0; i < NumRigidBodyBuffers; ++i) {
        mRigidBodies1[i].freeBuffer();
        mOobRigidBodies[i].freeBuffer();
    }

    mConstraints.freeBuffer();
    mActiveConstraints.freeBuffer();
    mImpulseEntries.freeBuffer();
    mWaterFlowEntries.freeBuffer();
    mGravityRestoreEntries.freeBuffer();
    mFreeGravityRestoreEntries.freeBuffer();
    mWaterFlowEntryPool.freeBuffer();
    mGravityRestoreEntryPool.freeBuffer();
    mImpulseEntriesPool.freeBuffer();
    mMotionAccessors.freeBuffer();

    if (mContactPoints) {
        ksys::phys::LayerContactPointInfo::free(mContactPoints);
        mContactPoints = nullptr;
    }
}

void RigidBodyRequestMgr::init(sead::Heap* heap) {
    constexpr int Buffer138Size = 0x800;

    mImpulseEntriesPool.allocBufferAssert(MaxNumImpulseEntries, heap);
    mNumActiveImpulseEntries = 0;

    mWaterFlowEntryPool.allocBufferAssert(0x100, heap);
    mNumAllocatedWaterFlowEntries = 0;

    for (int i = 0; i < NumRigidBodyBuffers; ++i) {
        mRigidBodies1[i].alloc(0x2000, heap);
        mOobRigidBodies[i].alloc(0x100, heap);
    }

    mConstraints.alloc(0x800, heap);
    mActiveConstraints.alloc(0x800, heap);
    mImpulseEntries.alloc(0x100, heap);
    mWaterFlowEntries.alloc(0x100, heap);
    mMotionAccessors.allocBuffer(0x400, heap);
    mGravityRestoreEntryPool.allocBufferAssert(Buffer138Size, heap);
    mGravityRestoreEntries.alloc(0x800, heap);
    mFreeGravityRestoreEntries.alloc(Buffer138Size, heap);

    for (int i = 0; i < Buffer138Size; ++i) {
        mFreeGravityRestoreEntries.push(&mGravityRestoreEntryPool[i]);
    }

    mNumEntitiesInWorld = 0;

    mContactPoints =
        LayerContactPointInfo::make(heap, 0x1000, 11, "RigidBodyRequestMgr::Water", 0, 0, 0);

    mContactPoints->setCallback(&mCallback);
    mContactPoints->setOnlyPenetratingContacts(1);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityObject);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntitySmallObject);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityGroundObject);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityTree);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityRope);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityRagdoll);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityNPC);
    mContactPoints->registerLayerPair(ContactLayer::EntityWater, ContactLayer::EntityPlayer);
    mContactPoints->registerLayerPair(ContactLayer::EntityGround, ContactLayer::EntityPlayer);
    mContactPoints->registerLayerPair(ContactLayer::EntityGround, ContactLayer::EntityObject);
    mContactPoints->registerLayerPair(ContactLayer::EntityGround, ContactLayer::EntitySmallObject);

    mWaterIceSubmatIdx = MaterialMask::getSubMaterialIdx(Material::Water, "Water_Ice");
    mWaterHotSubmatIdx = MaterialMask::getSubMaterialIdx(Material::Water, "Water_Hot");
    mWaterPoisonSubmatIdx = MaterialMask::getSubMaterialIdx(Material::Water, "Water_Poison");
}

void RigidBodyRequestMgr::calc1(ContactLayerType layer_type, bool paused) {
    auto lock = sead::makeScopedLock(mCriticalSections[int(layer_type)]);
    ScopedWorldLock world_lock{layer_type};

    if (!paused && layer_type == ContactLayerType::Entity)
        processImpulseEntries();

    processOobRigidBodyEntries(layer_type);
}

void RigidBodyRequestMgr::processImpulseEntries() {
    while (auto* impulse = mImpulseEntries.pop()) {
        if (auto* tag = impulse->body_a->getUserTag())
            tag->onImpulse(impulse->body_a, impulse->body_b, impulse->impulse_a);
        else
            impulse->body_a->onImpulse(impulse->body_b, impulse->impulse_a);
    }
    mNumActiveImpulseEntries = 0;
}

void RigidBodyRequestMgr::processOobRigidBodyEntries(ContactLayerType layer_type) {
    while (auto* body = mOobRigidBodies[int(layer_type)].pop()) {
        if (auto* tag = body->getUserTag())
            tag->onMaxPositionExceeded(body);
        else
            body->onMaxPositionExceeded();
    }
}

bool RigidBodyRequestMgr::pushRigidBody(ContactLayerType type, RigidBody* body) {
    static_cast<void>(mRigidBodies1[int(type)].getSize());
    return mRigidBodies1[int(type)].push(body);
}

void RigidBodyRequestMgr::addEntityToWorld(ContactLayerType type, hkpEntity* entity) {
    static_cast<void>(System::instance()->isActorSystemIdle());

    auto* world = System::instance()->getHavokWorld(type);
    if (world->addEntity(entity))
        ++mNumEntitiesInWorld;
}

void RigidBodyRequestMgr::removeEntityFromWorld(ContactLayerType type, hkpEntity* entity) {
    static_cast<void>(System::instance()->isActorSystemIdle());

    auto* world = System::instance()->getHavokWorld(type);
    if (world->removeEntity(entity))
        --mNumEntitiesInWorld;
}

bool RigidBodyRequestMgr::pushConstraint(Constraint* constraint) {
    return mConstraints.push(constraint);
}

void RigidBodyRequestMgr::removeConstraint(Constraint* constraint) {
    mConstraints.erase(constraint);
}

// NON_MATCHING: a body index of zero is materialised with a wider move than in the original.
// The logic is identical.
void RigidBodyRequestMgr::removeRigidBody(ContactLayerType type, RigidBody* body) {
    auto lock = sead::makeScopedLock(mCriticalSections[int(type)]);

    mRigidBodies1[int(type)].erase(body);
    mOobRigidBodies[int(type)].erase(body);

    if (type != ContactLayerType::Entity)
        return;

    mWaterFlowEntries.eraseIf([body](WaterFlowEntry* entry) { return entry->body == body; });

    if (body->mFlags.isOn(RigidBody::Flag::GravitySuspended))
        mGravityRestoreEntries.eraseIf(
            [body](GravityRestoreEntry* entry) { return entry->body == body; });

    mImpulseEntries.eraseIf(
        [body](ImpulseEntry* entry) { return entry->body_a == body || entry->body_b == body; });

    if (body->mFlags.isOn(RigidBody::Flag::HasConstraints)) {
        mConstraints.eraseIf([body](Constraint* constraint) {
            if (!constraint->hasBody())
                return false;

            int body_idx;
            if (constraint->getBody(0) == body)
                body_idx = 0;
            else if (constraint->getBody(1) == body)
                body_idx = 1;
            else
                return false;

            constraint->detachBody(body_idx);
            return true;
        });
    }

    body->mFlags.reset(RigidBody::Flag::GravitySuspended);
}

bool RigidBodyRequestMgr::onMaxPositionExceeded(ContactLayerType layer_type, RigidBody* body) {
    return mOobRigidBodies[int(layer_type)].push(body);
}

bool RigidBodyRequestMgr::addImpulse(RigidBody* body_a, RigidBody* body_b, float impulse) {
    int index = mNumActiveImpulseEntries;
    ++mNumActiveImpulseEntries;
    if (mNumActiveImpulseEntries >= MaxNumImpulseEntries)
        return false;

    auto* entry = mImpulseEntriesPool.get(index);
    entry->body_a = body_a;
    entry->body_b = body_b;
    entry->impulse_a = impulse;
    if (!mImpulseEntries.push(entry))
        return false;

    return true;
}

bool RigidBodyRequestMgr::registerMotionAccessor(MotionAccessor* accessor) {
    auto lock = sead::makeScopedLock(mCS);
    bool ok = !mMotionAccessors.isFull();
    mMotionAccessors.pushBack(accessor);
    return ok;
}

bool RigidBodyRequestMgr::deregisterMotionAccessor(MotionAccessor* accessor) {
    auto lock = sead::makeScopedLock(mCS);

    int idx = mMotionAccessors.indexOf(accessor);
    if (idx < 0)
        return false;

    mMotionAccessors.erase(idx);
    return true;
}

// NON_MATCHING: the material extracted for the EntityWater check is spilled to the stack around
// the MaterialMask destructor call in the original, while clang keeps it in a register; the
// resulting code is otherwise identical.
bool RigidBodyRequestMgr::onWaterContact(const LayerContactPointInfo::ContactEvent& event) {
    if (!sWaterEnabled)
        return false;

    if (event.layer_a != ContactLayer::EntityWater) {
        if (MaterialMask(event.material_a.raw).getMaterial() != Material::Water)
            return false;

        if (event.body_b->mFlags.isOn(RigidBody::Flag::HasWaterContact))
            return false;

        event.body_b->mFlags.change(RigidBody::Flag::HasWaterContact, true);
        return true;
    }

    if (event.body_a->getType() != RigidBody::Type::TerrainHeightField) {
        MaterialMask mask(event.material_a.raw);
        if (mask.getFloorCode() == FloorCode::Fall) {
            if (event.body_b->mFlags.isOn(RigidBody::Flag::HasWaterfallContact))
                return false;

            event.body_b->mFlags.change(RigidBody::Flag::HasWaterfallContact, true);
        } else {
            if (event.body_b->mFlags.isOn(RigidBody::Flag::HasWaterVolumeContact))
                return false;

            event.body_b->mFlags.change(RigidBody::Flag::HasWaterVolumeContact, true);
        }

        return true;
    }

    if (event.body_b->mFlags.isOn(RigidBody::Flag::HasWaterTerrainContact))
        return false;

    event.body_b->mFlags.change(RigidBody::Flag::HasWaterTerrainContact, true);
    return true;
}

RigidBodyRequestMgr::Config& RigidBodyRequestMgr::Config::get() {
    return sRigidBodyRequestMgrConfig;
}

bool RigidBodyRequestMgr::Config::isLinearVelocityTooHigh(const sead::Vector3f& velocity) {
    if (!sEnableLinearVelocityChecks)
        return false;

    return velocity.squaredLength() > get().linear_velocity_threshold_sq;
}

void RigidBodyRequestMgr::Config::enableLinearVelocityChecks(bool enable) {
    sEnableLinearVelocityChecks = enable;
}

}  // namespace ksys::phys
