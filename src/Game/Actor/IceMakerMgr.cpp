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
#include "KingSystem/Physics/RigidBody/Shape/physBoxShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/Physics/System/physQueryContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/Message.h"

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

// NON_MATCHING: clang emits the clamp as a floating-point minimum plus a conditional select
// instead of the original's compare-and-branch sequence. The result is the same.
f32 IceMakerMgr::getCooldownRate() const {
    const f32 rate = mCooldown.value / 50.0f;
    if (rate < 0.0f)
        return 0.0f;
    if (rate > 1.0f)
        return 1.0f;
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
    if (mCooldown.value > 0.0f && static_cast<u32>(ui_mgr->_64c24 - 1) >= 4 &&
        (ui_mgr->_64c30 & 0x18) == 0 && ui_mgr->_64c2c != 1) {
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
                acc.deleteLater(ksys::act::BaseProc::DeleteReason::_0);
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
                acc.deleteLater(ksys::act::BaseProc::DeleteReason::_0);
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

}  // namespace uking
