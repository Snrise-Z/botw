#include "Game/Actor/IceMakerMgr.h"

#include <heap/seadHeap.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayer.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/RuneMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Physics/RigidBody/Shape/physBoxShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Physics/System/physShapeCastWithInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/Message.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorInstParams.h"

namespace uking {

// NON_MATCHING: compiler-generated function (SEAD_SINGLETON_DISPOSER_IMPL). The compiler places
// the empty handleAck override in the primary vtable in addition to the secondary one, which
// shifts the secondary vtable pointers, and it schedules the member initialiser stores in a
// different order. Only codegen; all members are initialised to the same values.
SEAD_SINGLETON_DISPOSER_IMPL(IceMakerMgr)

// NON_MATCHING: the compiler-generated vptr stores use the addresses of this build's vtables,
// which are laid out differently because the handleAck override is also present in the primary
// vtable (see above). Logic is identical.
IceMakerMgr::~IceMakerMgr() {
    mIceBlocks.clear();
    ksys::util::safeDelete(mRigidBody);
    if (mContactPointInfo) {
        ksys::phys::QueryContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }
}

// NON_MATCHING: only the scheduling and grouping of the BoxParam member initialiser stores
// differ; every field is set to the same value.
bool IceMakerMgr::init(sead::Heap* heap) {
    ksys::phys::BoxParam param;
    param.name = "IceMakerMgr";
    param.motion_type = ksys::phys::MotionType::Keyframed;
    param.toi = true;
    param.contact_layer = ksys::phys::ContactLayer::EntityGroundObject;
    param.extents = {3.1f, 0.5f, 3.1f};
    param.translate = {0.0f, 0.25f, 0.0f};

    mRigidBody = ksys::phys::BoxRigidBody::make(&param, heap);
    if (!mRigidBody)
        return false;

    mContactPointInfo = ksys::phys::QueryContactPointInfo::make(heap, 0x100, "IceMakerMgr", 0, 0);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityObject);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityGroundObject);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityGround);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityTree);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityNPC);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
    mContactPointInfo->subscribeLayer(ksys::phys::ContactLayer::EntitySmallObject);

    mWaterHotSubMaterial =
        ksys::phys::MaterialMask::getSubMaterialIdx(ksys::phys::Material::Water, "Water_Hot");
    mWaterPoisonSubMaterial =
        ksys::phys::MaterialMask::getSubMaterialIdx(ksys::phys::Material::Water, "Water_Poison");
    mBogPoisonSubMaterial =
        ksys::phys::MaterialMask::getSubMaterialIdx(ksys::phys::Material::Bog, "Bog_Poison");
    return true;
}

f32 IceMakerMgr::getCooldownRate() const {
    f32 rate = mCooldown.value / 50.0f;
    if (rate < 0.0f)
        rate = 0.0f;
    else if (rate > 1.0f)
        rate = 1.0f;
    return rate;
}

bool IceMakerMgr::isCooldownActive() const {
    return mCooldown.value > 0.0f;
}

s32 IceMakerMgr::handleMessage(const ksys::Message& message) {
    return 1;
}

void IceMakerMgr::handleAck(const ksys::MessageAck& ack) {}

void IceMakerMgr::calcPlayerIceMaker(uking::act::Player* player) {
    if (mRemoveAllIceBlocksRequested) {
        mRemoveAllIceBlocksRequested = false;
        removeAllIceBlocks();
    }

    for (s32 i = 0; i < mIceBlocks.size();) {
        auto* link = mIceBlocks[i];
        if (!link->hasProc()) {
            link->reset();
            mIceBlocks.erase(i, 1);
        } else {
            ++i;
        }
    }

    auto* ui_mgr = ui::Manager::instance();
    if (mCooldown.value > 0.0f && static_cast<u32>(ui_mgr->mMenuType - 1) >= 4 &&
        (ui_mgr->mStateFlags & 0x18) == 0 && ui_mgr->mMenuState != 1) {
        mCooldown.update();
    }

    if (!ui::isRuneCurrentItem(2)) {
        mIsAiming = false;
        resetAimMarker();
        return;
    }

    if (mPreviewBlockHandle.isAllocatedOrFailed()) {
        if (!mPreviewBlockHandle.hasProcCreationFailed()) {
            updateAimAndPlace(player);
            return;
        }
        mPreviewBlockHandle.deleteProc();
    }

    ksys::act::ActorCreator::instance()->requestCreateActor(
        "Obj_IceMakerBlock", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mPreviewBlockHandle, nullptr, nullptr, 2);

    updateAimAndPlace(player);
}

void IceMakerMgr::removeAllIceBlocks() {
    mIceBlocks.clear();
    for (s32 i = 0; i < 3; ++i) {
        auto& link = mIceBlockLinks[i];
        if (link.hasProcInCalcState()) {
            const ksys::MesTransceiverId* dest;
            {
                ksys::act::ActorLinkConstDataAccess acc;
                ksys::act::acquireActor(&link, &acc);
                dest = acc.getMessageTransceiverId();
            }
            mTransceiver.sendMessage(*dest, ksys::MessageType(0x8000004), nullptr, true);
        } else {
            ksys::act::ActorLinkConstDataAccess acc;
            if (ksys::act::acquireActor(&link, &acc))
                acc.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
    }
}

// NON_MATCHING: the temporary vectors used for the aim ray are placed at different stack slots,
// so the frame size and a few addressing modes differ. Logic is identical.
void IceMakerMgr::updateAimAndPlace(uking::act::Player* player) {
    if (!player)
        return;

    if (!isRuneAiming(player) && !isRuneUseTriggered(player)) {
        mIsAiming = false;
        resetAimMarker();
        return;
    }

    if ((reinterpret_cast<const u8*>(player->mController)[0x12] & 0x2) != 0)
        mUsePlayerAimOrigin = !mUsePlayerAimOrigin;

    if (!mIsAiming) {
        if (isRuneAiming(player))
            mIsAiming = true;
        else if (!mIsAiming) {
            resetAimMarker();
            return;
        }
    }

    sead::Vector2f scaled;
    sead::Vector3f ray_dir;
    sead::Vector3f origin;
    act::scaleByViewportHalfSize(&scaled, sead::Vector2f(0.0f, 0.0f));
    act::calcScreenPosToWorldRayDir(scaled, &ray_dir);
    cam::getCameraPositionMaybe(&origin);

    if (mUsePlayerAimOrigin) {
        origin = player->getMtx().getTranslation();
        origin.y += 1.8f;
        ray_dir = sead::Vector3f(-1.0f, -1.0f, 0.0f);
    }

    if (isRuneUseTriggered(player)) {
        aimRayCast(60.0f, origin, ray_dir, true);
    } else if (isRuneAiming(player)) {
        aimRayCast(60.0f, origin, ray_dir, false);
        return;
    }

    mIsAiming = false;
    resetAimMarker();
}

// NON_MATCHING: register allocation and the copying of the zero vector differ (a single wide
// store vs three word stores). Logic is identical.
void IceMakerMgr::resetAimMarker() {
    mMarkerEffects[mMarkerEffectIndex].fadeXLink();
    mMarkerState = 0;
    mMarkerActive = false;
    mMarkerPos = sead::Vector3f::zero;

    ksys::act::ActorLinkConstDataAccess acc;
    if (ksys::act::acquireActor(&mPreviewBlockLink, &acc)) {
        mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x80000b7),
                                 nullptr, true);
        mPreviewBlockLink.reset();
    }
}

// NON_MATCHING: the outgoing message type temporary is placed at a different stack slot.
void IceMakerMgr::reset() {
    removeAllIceBlocks();
    mIceBlockLinks[0].reset();
    mIceBlockLinks[1].reset();
    mIceBlockLinks[2].reset();
    mIsAiming = false;
    mBlockRotationIndex = 0;
    resetAimMarker();

    if (mPreviewBlockHandle.isAllocatedOrFailed())
        mPreviewBlockHandle.deleteProc();

    {
        ksys::act::ActorLinkConstDataAccess acc;
        if (ksys::act::acquireActor(&mPreviewBlockLink, &acc)) {
            mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x80000b7),
                                     nullptr, true);
            mPreviewBlockLink.reset();
        }
    }

    mUsePlayerAimOrigin = false;
    mRemoveAllIceBlocksRequested = false;
    mCooldown.value = 0.0f;
    mCooldown.previous_value = 0.0f;
    mCooldown.rate = -1.0f;
}

// NON_MATCHING: the outgoing message type temporary is placed at a different stack slot.
void IceMakerMgr::setTargetIceBlock(ksys::act::ActorLinkConstDataAccess* target) {
    if (target->hasProc(mPreviewBlockLink))
        return;

    {
        ksys::act::ActorLinkConstDataAccess acc;
        if (ksys::act::acquireActor(&mPreviewBlockLink, &acc)) {
            mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x80000b7),
                                     nullptr, true);
            mPreviewBlockLink.reset();
        }
    }

    if (target->linkAcquire(&mPreviewBlockLink)) {
        mTransceiver.sendMessage(*target->getMessageTransceiverId(), ksys::MessageType(0x80000b6),
                                 nullptr, true);
    }
}

// NON_MATCHING: the outgoing message type temporary is placed at a different stack slot.
void IceMakerMgr::recreatePreviewBlock() {
    {
        ksys::act::ActorLinkConstDataAccess acc;
        if (ksys::act::acquireActor(&mPreviewBlockLink, &acc)) {
            mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x80000b7),
                                     nullptr, true);
            mPreviewBlockLink.reset();
        }
    }

    if (mPreviewBlockHandle.isAllocatedOrFailed()) {
        if (!mPreviewBlockHandle.hasProcCreationFailed())
            return;
        mPreviewBlockHandle.deleteProc();
    }
    if (mPreviewBlockHandle.isAllocatedOrFailed()) {
        if (!mPreviewBlockHandle.hasProcCreationFailed())
            return;
        mPreviewBlockHandle.deleteProc();
    }

    ksys::act::ActorCreator::instance()->requestCreateActor(
        "Obj_IceMakerBlock", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mPreviewBlockHandle, nullptr, nullptr, 2);
}

void IceMakerMgr::deleteAllIceBlocks() {
    mIceBlocks.clear();
    for (s32 i = 0; i < 3; ++i) {
        auto& link = mIceBlockLinks[i];
        if (link.hasProcInCalcState()) {
            const ksys::MesTransceiverId* dest;
            {
                ksys::act::ActorLinkConstDataAccess acc;
                ksys::act::acquireActor(&link, &acc);
                dest = acc.getMessageTransceiverId();
            }
            mTransceiver.sendMessage(*dest, ksys::MessageType(0x3000011), nullptr, true);
            {
                ksys::act::ActorLinkConstDataAccess acc;
                ksys::act::acquireActor(&link, &acc);
                dest = acc.getMessageTransceiverId();
            }
            mTransceiver.sendMessage(*dest, ksys::MessageType(0x8000004), nullptr, true);
        } else {
            ksys::act::ActorLinkConstDataAccess acc;
            if (ksys::act::acquireActor(&link, &acc))
                acc.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
    }
}

// NON_MATCHING: the loop is strength-reduced and the live registers are allocated differently,
// so the frame is smaller and the index arithmetic differs. Logic is identical.
void IceMakerMgr::removeIceBlock(const ksys::MesTransceiverId& id, bool request_delete) {
    if (!request_delete) {
        mTransceiver.sendMessage(id, ksys::MessageType(0x8000004), nullptr, true);
        return;
    }

    for (s32 i = 0; i < mIceBlocks.size(); ++i) {
        auto* link = mIceBlocks[i];
        if (!link->hasProc())
            continue;

        const ksys::MesTransceiverId* other;
        {
            ksys::act::ActorLinkConstDataAccess acc;
            ksys::act::acquireActor(link, &acc);
            other = acc.getMessageTransceiverId();
        }
        if (other->queue_id == id.queue_id && other->id == id.id) {
            mIceBlocks[i]->reset();
            mIceBlocks.erase(i, 1);
            break;
        }
    }

    mTransceiver.sendMessage(id, ksys::MessageType(0x8000004), nullptr, true);
    if (mIceBlocks.size() == 0)
        RuneMgr::instance()->setHandled();
}

// NON_MATCHING: sead::PtrArrayImpl::erase is not inlined in this build, so popFront() calls it
// to shift the remaining elements; the original expanded the shift inline. Only the erase call
// and register allocation differ.
ksys::act::BaseProcLink* IceMakerMgr::getFreeIceBlockLink() {
    ksys::act::BaseProcLink* result = nullptr;
    if (mIceBlocks.isFull()) {
        result = mIceBlocks.popFront();
        if (result->hasProc()) {
            ksys::act::ActorLinkConstDataAccess acc;
            ksys::act::acquireActor(result, &acc);
            mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x8000004),
                                     nullptr, true);
        }
        if (result)
            return result;
    }

    if (!mIceBlockLinks[0].hasProc())
        return &mIceBlockLinks[0];
    if (!mIceBlockLinks[1].hasProc())
        return &mIceBlockLinks[1];
    if (!mIceBlockLinks[2].hasProc())
        return &mIceBlockLinks[2];
    return nullptr;
}

// NON_MATCHING: the result components are computed and stored in a different order and the
// original uses FMAX where this build uses FMAXNM; the returned position is identical.
void IceMakerMgr::calcPlacementPos(const sead::Vector3f& start, const sead::Vector3f& dir,
                                   sead::Vector3f* out, f32 distance) {
    namespace phys = ksys::phys;

    auto* handler = act::getSystemGroupHandlerFromProcLink(&act::PlayerInfo::getSomeProcLink(),
                                                           phys::ContactLayerType::Entity);
    phys::RayCastBodyQuery raycast(handler, phys::GroundHit::HitAll);
    raycast.enableLayer(phys::ContactLayer::EntityGroundObject);
    raycast.enableLayer(phys::ContactLayer::EntityObject);
    raycast.enableLayer(phys::ContactLayer::EntitySmallObject);
    raycast.enableLayer(phys::ContactLayer::EntityTree);
    raycast.enableLayer(phys::ContactLayer::EntityNPC);
    raycast.enableLayer(phys::ContactLayer::EntityNPC_NoHitPlayer);
    raycast.enableLayer(phys::ContactLayer::EntityRagdoll);
    raycast.enableLayer(phys::ContactLayer::EntityAirWall);
    raycast.enableLayer(phys::ContactLayer::EntityGround);
    raycast.enableLayer(phys::ContactLayer::EntityGroundSmooth);
    raycast.enableLayer(phys::ContactLayer::EntityGroundRough);
    raycast.enableLayer(phys::ContactLayer::EntityRope);
    raycast.setStartAndDisplacementScaled(start, dir, distance);
    raycast.setNormalCheckingMode(phys::RayCast::NormalCheckingMode::FrontFace);

    if (raycast.worldRayCast(phys::ContactLayerType::Entity)) {
        sead::Vector3f hit;
        raycast.getHitPosition(&hit);

        f32 hit_distance = (start - hit).length();
        if (hit_distance > 0.05f)
            hit_distance = sead::Mathf::max(hit_distance - 0.05f, 0.05f);
        distance = hit_distance;
    }

    *out = start + dir * distance;
}

// NON_MATCHING: the two corner positions are transformed by the block matrix with a different
// instruction schedule and register allocation; the ray casts and the result are identical.
bool IceMakerMgr::checkWaterUnderBlockCorners(const sead::Vector3f& pos,
                                              const sead::Vector3f& normal) {
    namespace phys = ksys::phys;

    auto* handler = act::getSystemGroupHandlerFromProcLink(&act::PlayerInfo::getSomeProcLink(),
                                                           phys::ContactLayerType::Entity);
    phys::RayCastBodyQuery raycast(handler, phys::GroundHit::HitAll);
    raycast.enableLayer(phys::ContactLayer::EntityWater);
    raycast.setGroundHit(phys::GroundHit::Arrow);
    raycast.setNormalCheckingMode(phys::RayCast::NormalCheckingMode::FrontFace);

    sead::Matrix34f mtx;
    calcBlockMtxFromNormal(&mtx, pos, normal, true);

    constexpr f32 cHalfExtent = 1.55f;
    constexpr f32 cHalfHeight = 0.3f;
    for (s32 i = 0; i < 4; ++i) {
        const f32 xoff = (i & 1) ? cHalfExtent : -cHalfExtent;
        const f32 zoff = (i < 2) ? cHalfExtent : -cHalfExtent;

        sead::Vector3f start(xoff, cHalfHeight, zoff);
        start.mul(mtx);
        sead::Vector3f end(xoff, -cHalfHeight, zoff);
        end.mul(mtx);

        raycast.setStartAndEnd(start, end);
        if (!raycast.worldRayCast(phys::ContactLayerType::Entity))
            return false;
        raycast.resetCastResult();
    }

    return true;
}

// NON_MATCHING: the compiler vectorises and schedules the inlined sead quaternion and matrix
// arithmetic differently, so the frame and instruction count differ. The resulting transform is
// identical.
void IceMakerMgr::calcBlockMtxFromNormal(sead::Matrix34f* mtx, const sead::Vector3f& pos,
                                         const sead::Vector3f& normal, bool rotate) {
    if (!mtx)
        return;

    f32 angle;
    if (normal.y == 0.0f)
        angle = sead::Mathf::pi() * 0.5f;
    else
        angle = sead::Mathf::atan2(sead::Mathf::sqrt(normal.x * normal.x + normal.z * normal.z),
                                   normal.y);

    f32 yaw = 0.0f;
    sead::Vector3f look;
    if (cam::getCameraLookVectorMaybe(&look))
        yaw = sead::Mathf::atan2(look.x, look.z);

    sead::Matrix34f base = sead::Matrix34f::ident;
    if (angle >= sead::Mathf::pi() * 0.1f && angle <= sead::Mathf::pi() * 0.9f) {
        ksys::util::makeMtxFromForwardAndUp(&base, sead::Vector3f::ey, normal,
                                            sead::Vector3f::zero);
        yaw = 0.0f;
    } else {
        sead::Quatf quat;
        quat.makeVectorRotation(base.getBase(1), normal);
        base.fromQuat(quat);
    }

    if (rotate)
        yaw += static_cast<f32>(mBlockRotationIndex) * (sead::Mathf::pi() * 0.5f);

    sead::Quatf yaw_quat;
    yaw_quat.setAxisRadian(sead::Vector3f::ey, yaw);

    sead::Matrix34f yaw_mtx;
    yaw_mtx.fromQuat(yaw_quat);

    sead::Matrix34f result;
    result.setMul(base, yaw_mtx);
    result.setTranslation(pos);
    *mtx = result;
}

// NON_MATCHING: the compiler emits an extra vptr store for the ActorInstParams temporary (the
// base InstParamPack constructor's store is not folded into the derived one), so the local
// InstParamPack and matrix end up in different stack slots. Logic is identical.
bool IceMakerMgr::placeIceBlock(const sead::Vector3f& pos, const sead::Vector3f& normal) {
    if (mCooldown.value > 0.0f)
        return false;

    uking::act::ActorInstParams params;

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    calcBlockMtxFromNormal(&mtx, pos, normal, true);

    sead::Vector3f place_pos;
    calcPlacementPos(pos, -normal, &place_pos, 0.5f);
    mtx.setTranslation(place_pos);
    params.getBuffer().add(mtx, "@M");

    ksys::act::Actor* actor = sead::DynamicCast<ksys::act::Actor>(mPreviewBlockHandle.getProc());
    if (!actor)
        return false;

    actor->setMatrix(mtx, nullptr);
    mPreviewBlockHandle.releaseAndWakeProc();

    auto* link = getFreeIceBlockLink();
    link->acquire(actor, false);
    mIceBlocks.pushBack(link);

    mBlockRotationIndex = (mBlockRotationIndex + 1) % 4;
    mCooldown.reset(50.0f);
    resetAimMarker();
    RuneMgr::instance()->setHandled();

    if (mPreviewBlockHandle.isAllocatedOrFailed()) {
        if (!mPreviewBlockHandle.hasProcCreationFailed())
            return true;
        mPreviewBlockHandle.deleteProc();
    }

    ksys::act::ActorCreator::instance()->requestCreateActor(
        "Obj_IceMakerBlock", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mPreviewBlockHandle, nullptr, nullptr, 2);
    return true;
}

// NON_MATCHING: the original duplicates the function epilogue (tail duplication) and lays the
// locals out differently, so the frame size and instruction count differ. Logic is identical.
bool IceMakerMgr::aimRayCast(f32 distance, const sead::Vector3f& origin, const sead::Vector3f& dir,
                             bool use_trigger) {
    namespace phys = ksys::phys;

    auto* handler = act::getSystemGroupHandlerFromProcLink(&act::PlayerInfo::getSomeProcLink(),
                                                           phys::ContactLayerType::Entity);
    phys::RayCastBodyQuery raycast(handler, phys::GroundHit::HitAll);
    raycast.enableLayer(phys::ContactLayer::EntityGroundObject);
    raycast.enableLayer(phys::ContactLayer::EntityObject);
    raycast.enableLayer(phys::ContactLayer::EntitySmallObject);
    raycast.enableLayer(phys::ContactLayer::EntityTree);
    raycast.enableLayer(phys::ContactLayer::EntityRagdoll);
    raycast.enableLayer(phys::ContactLayer::EntityWater);
    raycast.enableLayer(phys::ContactLayer::EntityAirWall);
    raycast.enableLayer(phys::ContactLayer::EntityGround);
    raycast.enableLayer(phys::ContactLayer::EntityGroundSmooth);
    raycast.enableLayer(phys::ContactLayer::EntityGroundRough);
    raycast.enableLayer(phys::ContactLayer::EntityRope);
    raycast.setGroundHit(phys::GroundHit::Arrow);
    raycast.setStartAndDisplacementScaled(origin, dir, distance);
    raycast.setNormalCheckingMode(phys::RayCast::NormalCheckingMode::FrontFace);

    if (!raycast.worldRayCast(phys::ContactLayerType::Entity)) {
        setAimMarkerState(3, origin + dir * distance, sead::Vector3f::ey, nullptr);
        return false;
    }

    sead::Vector3f hit_pos;
    sead::Vector3f hit_normal;
    raycast.getHitPosition(&hit_pos);
    raycast.getHitNormal(&hit_normal);

    if (isPlaceableWaterHit(raycast.getMaterialMask(), raycast.getHitRigidBody(), &raycast)) {
        if (!canPlaceBlockAt(hit_pos, hit_normal)) {
            setAimMarkerState(2, hit_pos, hit_normal, nullptr);
            return false;
        }

        if (!use_trigger) {
            setAimMarkerState(1, hit_pos, hit_normal, nullptr);
            return true;
        }

        placeIceBlock(hit_pos, hit_normal);
        return true;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    if (auto* tag =
            sead::DynamicCast<ksys::act::PhysicsUserTag>(raycast.getHitRigidBody()->getUserTag()))
        tag->acquireActor(&acc);

    if (!acc.hasProc()) {
        setAimMarkerState(3, hit_pos, hit_normal, nullptr);
        return false;
    }

    // Actor tag used to tell ice blocks (and the blocks' own collidables) apart from other actors.
    constexpr u32 cIceMakerBlockTag = 0x6c5267d2;

    bool is_ice_block = acc.getName() == "Obj_IceMakerBlock";
    if (!is_ice_block) {
        if (acc.hasTag(cIceMakerBlockTag)) {
            is_ice_block = false;
        } else {
            // The hit object is not a block; drop a short ray through it to find the ground.
            raycast.resetCastResult();
            raycast.disableLayer(phys::ContactLayer::EntityGroundObject);
            raycast.disableLayer(phys::ContactLayer::EntityObject);
            raycast.disableLayer(phys::ContactLayer::EntitySmallObject);
            raycast.disableLayer(phys::ContactLayer::EntityTree);
            raycast.setGroundHit(phys::GroundHit::HitAll);
            raycast.setStartAndEnd(hit_pos + sead::Vector3f::ey * 0.2f,
                                   hit_pos - sead::Vector3f::ey * 2.0f);

            if (!raycast.worldRayCast(phys::ContactLayerType::Entity)) {
                setAimMarkerState(3, hit_pos, hit_normal, nullptr);
                return false;
            }

            ksys::act::ActorLinkConstDataAccess acc2;
            if (isPlaceableWaterHit(raycast.getMaterialMask(), raycast.getHitRigidBody(),
                                    &raycast)) {
                raycast.getHitPosition(&hit_pos);
                raycast.getHitNormal(&hit_normal);

                if (!canPlaceBlockAt(hit_pos, hit_normal)) {
                    setAimMarkerState(2, hit_pos, hit_normal, nullptr);
                    return false;
                }

                if (!use_trigger) {
                    setAimMarkerState(1, hit_pos, hit_normal, nullptr);
                    return true;
                }

                placeIceBlock(hit_pos, hit_normal);
                return true;
            }

            if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(
                    raycast.getHitRigidBody()->getUserTag()))
                tag->acquireActor(&acc2);

            if (!acc2.hasProc()) {
                setAimMarkerState(3, hit_pos, hit_normal, nullptr);
                return false;
            }

            bool is_ice_block2 = acc2.getName() == "Obj_IceMakerBlock";
            if (!is_ice_block2) {
                if (acc2.hasTag(cIceMakerBlockTag)) {
                    is_ice_block2 = false;
                } else {
                    setAimMarkerState(3, hit_pos, hit_normal, nullptr);
                    return false;
                }
            }

            if (!use_trigger) {
                raycast.getHitPosition(&hit_pos);
                raycast.getHitNormal(&hit_normal);
                setAimMarkerState(4, hit_pos, hit_normal, &acc2);
            } else {
                if (acc2.hasProc(mPreviewBlockLink))
                    mPreviewBlockLink.reset();
                removeIceBlock(*acc2.getMessageTransceiverId(), is_ice_block2);
            }
            return true;
        }
    }

    if (!use_trigger) {
        setAimMarkerState(4, hit_pos, hit_normal, &acc);
        setTargetIceBlock(&acc);
    } else {
        if (acc.hasProc(mPreviewBlockLink))
            mPreviewBlockLink.reset();
        removeIceBlock(*acc.getMessageTransceiverId(), is_ice_block);
    }
    return true;
}

// NON_MATCHING: the compiler tests the water material before the bog material (the original
// tests bog first) and keeps the material value in a register instead of on the stack. Only
// codegen; the accepted materials and sub-materials are identical.
bool IceMakerMgr::isPlaceableWaterHit(const ksys::phys::MaterialMask& mask,
                                      ksys::phys::RigidBody* body, ksys::phys::RayCast* cast) {
    namespace phys = ksys::phys;

    if (mask.getMaterial() == phys::Material::Bog) {
        if (mask.getSubMaterialIdx() == mBogPoisonSubMaterial)
            return false;
    } else if (mask.getMaterial() == phys::Material::Water) {
        if (mask.getSubMaterialIdx() == mWaterHotSubMaterial ||
            mask.getSubMaterialIdx() == mWaterPoisonSubMaterial)
            return false;
    } else {
        return false;
    }

    if (body && body->getContactLayer() != phys::ContactLayer::EntityWater)
        return false;

    ksys::act::ActorLinkConstDataAccess acc;
    if (auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag()))
        tag->acquireActor(&acc);

    if (acc.hasProc() && acc.hasTag(ksys::act::tags::CancelIceMaker))
        return false;

    if (mask.getFloorCode() != phys::FloorCode::Fall)
        return true;

    sead::Vector3f hit_pos;
    sead::Vector3f hit_normal;
    cast->getHitPosition(&hit_pos);
    cast->getHitNormal(&hit_normal);
    return checkWaterUnderBlockCorners(hit_pos, hit_normal);
}

// NON_MATCHING: the compiler copies sead::Matrix34f::ident with a memcpy call instead of
// materialising it inline, duplicates the swim-mode/tag check between the two motion-type
// branches, and allocates the loop result differently. Only codegen; the same bodies reject the
// same actors.
bool IceMakerMgr::canPlaceBlockAt(const sead::Vector3f& pos, const sead::Vector3f& normal) {
    namespace phys = ksys::phys;

    if (!mRigidBody || !mContactPointInfo)
        return false;
    if (!mPreviewBlockHandle.isAllocatedOrFailed())
        return false;
    if (!mPreviewBlockHandle.isProcReady())
        return false;

    phys::ShapeCastWithInfo cast(mRigidBody, mContactPointInfo,
                                 phys::ShapeCast::Mode::StopAtFirstHit);

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    calcBlockMtxFromNormal(&mtx, pos, normal, true);
    cast.setRotation(mtx);
    cast.setStartAndDisplacementScaled(pos, normal, 4.0f);
    cast.setMode(phys::ShapeCast::Mode::AllHits);

    if (!cast.executeQuery(phys::ShapeCast::WeldClosestPoints::Yes))
        return true;

    ksys::act::ActorLinkConstDataAccess acc;
    for (auto it = mContactPointInfo->begin(); it != mContactPointInfo->end(); ++it) {
        auto* body = (*it)->body_b;
        if (!body)
            continue;

        if (body->getMotionType() == phys::MotionType::Dynamic &&
            !body->hasFlag(phys::RigidBody::Flag::Fixed)) {
            auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag());
            if (!tag)
                continue;

            tag->acquireActor(&acc);

            if (!acc.hasProc())
                continue;
            if (acc.isNPCProfile())
                return false;
            if (acc.hasTag(ksys::act::tags::CancelIceMaker))
                return false;
            if (acc.hasTag(ksys::act::tags::CannotTouchIceMakerBlock))
                return false;
            if (acc.hasTag(ksys::act::tags::CancelIceMakerWithSwimMode) && acc.isSwimming())
                return false;
            continue;
        }

        if (body->getMotionType() != phys::MotionType::Keyframed)
            return false;
        if (body->hasFlag(phys::RigidBody::Flag::Fixed))
            return false;

        auto* tag = sead::DynamicCast<ksys::act::PhysicsUserTag>(body->getUserTag());
        if (!tag)
            return false;

        tag->acquireActor(&acc);

        if (!acc.hasTag(ksys::act::tags::IgnoreIceMakerLiftCheck))
            return false;
        if (acc.hasTag(ksys::act::tags::CannotTouchIceMakerBlock))
            return false;
        if (acc.hasTag(ksys::act::tags::CancelIceMaker))
            return false;
        if (acc.hasTag(ksys::act::tags::CancelIceMakerWithSwimMode) && acc.isSwimming())
            return false;
    }

    return true;
}

// NON_MATCHING: the compiler tests new_state == 1 before new_state == 2 (the original tests 2
// first), toggles the effect index with an exclusive-or instead of a compare/set, and stores the
// marker position with three word stores instead of one wide store. Only codegen; the state
// machine and the effects it triggers are identical.
void IceMakerMgr::setAimMarkerState(s32 state, const sead::Vector3f& pos,
                                    const sead::Vector3f& normal,
                                    ksys::act::ActorLinkConstDataAccess* target) {
    if (target) {
        setTargetIceBlock(target);
    } else {
        ksys::act::ActorLinkConstDataAccess acc;
        if (ksys::act::acquireActor(&mPreviewBlockLink, &acc)) {
            mTransceiver.sendMessage(*acc.getMessageTransceiverId(), ksys::MessageType(0x80000b7),
                                     nullptr, true);
            mPreviewBlockLink.reset();
        }
    }

    s32 new_state;
    if (state == 3) {
        new_state = 3;
    } else {
        new_state = (mCooldown.value > 0.0f && state == 1) ? 2 : state;
    }

    if (mMarkerState == new_state) {
        mMarkerState = new_state;
    } else {
        mMarkerEffects[mMarkerEffectIndex].fadeXLink();
        mMarkerEffectIndex = !mMarkerEffectIndex;

        if (new_state == 2)
            playEffectMaybe("IceMaker_Marker_NG", &mMarkerEffects[mMarkerEffectIndex]);
        else if (new_state == 1)
            playEffectMaybe("IceMaker_Marker_OK", &mMarkerEffects[mMarkerEffectIndex]);

        mMarkerState = new_state;
    }

    if (new_state == 1) {
        auto& effect = mMarkerEffects[mMarkerEffectIndex];
        auto* elink = effect.mELink.getEvent();
        auto* slink = effect.mSLink.getEvent();
        if (!elink || elink->getCreateId() != static_cast<u32>(effect.mELink.getCreateId()) ||
            elink->getAliveAssetNum() == 0 || !slink ||
            slink->getCreateId() != static_cast<u32>(effect.mSLink.getCreateId()) ||
            slink->getAliveAssetNum() == 0) {
            effect.fadeXLink();
            mMarkerEffectIndex = !mMarkerEffectIndex;
            playEffectMaybe("IceMaker_Marker_OK", &mMarkerEffects[mMarkerEffectIndex]);
        }
    }

    if (mMarkerEffects[mMarkerEffectIndex].isValid() && (new_state == 1 || new_state == 2)) {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        calcBlockMtxFromNormal(&mtx, pos, normal, false);
        mMarkerEffects[mMarkerEffectIndex].setMtx(mtx);
        if (mMarkerEffects[!mMarkerEffectIndex].isValid())
            mMarkerEffects[!mMarkerEffectIndex].setMtx(mtx);
    }

    mMarkerActive = true;
    mMarkerPos = pos;
}

}  // namespace uking
