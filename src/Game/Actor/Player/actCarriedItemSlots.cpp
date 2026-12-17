#include "Game/Actor/Player/actCarriedItemSlots.h"

#include <gsys/gsysModel.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrixCalcCommon.h>
#include <math/seadQuatCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPauseMenuPlayer.h"
#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/OnUiActorMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace uking {

sead::Vector2f sUiCarriedItemBoneOffset{0.0f, 0.0f};

CarriedItemSlots::CarriedItemSlots(ksys::act::BaseProc* proc) : TListNode(this) {
    mBoxActorLink.acquire(proc, false);
}

CarriedItemSlots::~CarriedItemSlots() {
    erase();
    ksys::phys::System::instance()->removeSystemGroupHandler(mSystemGroupHandler2);
}

void CarriedItemSlots::init(sead::Heap* heap, bool is_menu) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    mSystemGroupHandler = ksys::phys::System::instance()->getSystemGroupHandler2(
        ksys::phys::ContactLayerType::Entity, 0);
    mSystemGroupHandler2 = ksys::phys::System::instance()->addSystemGroupHandler(
        ksys::phys::ContactLayerType::Entity, 0);

    for (s32 i = 0; i < 5; ++i) {
        mSlots[i].init(this, i, is_menu, mSystemGroupHandler, heap);
        mFreeSlots.pushBack(&mSlots[i]);
    }

    mFlags.change(Flag::IsMenu, is_menu);
}

// NON_MATCHING: pure codegen difference. The temporary SafeString built for each InstParamPack key
// is assigned a different stack slot than in the original, so the frame-relative operands differ.
// The instruction sequence and calls are identical.
void CarriedItemSlots::requestCreatePlayerPutItemActor(const char* name, sead::Heap* heap) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (mPendingCount > 4)
        return;

    auto& handle = mPendingHandles[mPendingCount];
    if (handle.isAllocatedOrFailed())
        return;

    uking::act::ActorInstParams params;
    params->add(true, "IsPlayerPut");
    params->add(3, "@I");

    if (ksys::act::ActorCreator::instance()->requestCreateActor(name, heap, &handle, &params,
                                                                nullptr, 2)) {
        ++mPendingCount;
    }
}

// NON_MATCHING: pure codegen difference. The inlined RTTI type info used by the actor cast is kept
// in a register and reused, so the address reloads the original performs are omitted, and a few
// registers are allocated differently. The control flow and calls are identical.
bool CarriedItemSlots::updatePendingItemActors() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    bool result = false;
    const bool is_menu = mFlags.isOn(Flag::IsMenu);

    for (s32 i = 0; i < 5; ++i) {
        auto& handle = mPendingHandles[i];
        if (!handle.isAllocatedOrFailed())
            continue;

        if (handle.isProcReady()) {
            auto* slot = mFreeSlots.popBack();
            const s32 index = mUsedSlots.size();
            mUsedSlots.pushBack(slot);

            auto* proc = handle.releaseAndWakeProc();
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            slot->setActor(actor, is_menu, index);

            if (is_menu) {
                sead::Matrix34f mtx = sead::Matrix34f::ident;
                calcItemMtxOnUiActor(&mtx, index);
                actor->setMatrix(mtx, nullptr);
                actor->getModel()->bind(ksys::gfx::System::instance()->getModelSceneAt(1));
                ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(actor->getModel());
                actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::PlayerControl);
            } else {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&mBoxActorLink, &accessor);
                if (actor && accessor.isRegistered())
                    actor->resetPositionAndRotation(nullptr, nullptr);
                sead::Matrix34f mtx = accessor.getActorMtx();
                actor->setMatrix(mtx, nullptr);
            }
        }

        if (handle.hasProcCreationFailed())
            handle.deleteProcIfFailed();
        result = true;
    }

    return result;
}

CarryBoxItemSlot* CarriedItemSlots::attachActorToSlot(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->isActor(actor)) {
            mUsedSlots[i]->attachActor(actor);
            mUsedSlots[i]->getBody()->setSystemGroupHandler(mSystemGroupHandler);
            return mUsedSlots[i];
        }
    }

    return nullptr;
}

void CarriedItemSlots::sleepItemActors() {
    for (auto& slot : mSlots)
        slot.sleepActor();
}

void CarriedItemSlots::wakeItemActors() {
    for (auto& slot : mSlots)
        slot.wakeActor();
}

void CarriedItemSlots::removeItemBodiesFromWorld() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i)
        mUsedSlots[i]->removeBodyFromWorld();
}

// NON_MATCHING: pure codegen difference. Because only bit 1 of the manager's flag word is tested,
// the compiler uses a byte load instead of the original's word load. The test and all other code
// are identical.
void CarriedItemSlots::clearItems(bool delete_actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (auto& handle : mPendingHandles) {
        if (handle.isAllocatedOrFailed())
            handle.deleteProc();
    }

    mPendingCount = 0;

    CarryBoxItemSlot* slot;
    while ((slot = mUsedSlots.popBack()) != nullptr) {
        slot->release(delete_actor);
        mFreeSlots.pushBack(slot);
    }

    auto* mgr = PlayerCarryBoxMgr::instance();
    if ((mgr && mgr->mFlags.isOn(PlayerCarryBoxMgr::Flag::IsReturningItems)) ||
        ksys::evt::Manager::instance()->hasActiveEvent()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mBoxActorLink, &accessor))
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool CarriedItemSlots::deleteBoxActorIfAllSlotsFree() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (!areAllSlotsFree())
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mBoxActorLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);

    return true;
}

bool CarriedItemSlots::areAllSlotsFree() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (auto& slot : mSlots) {
        if (!slot.finalizeBodyAndIsFree())
            return false;
    }

    return true;
}

bool CarriedItemSlots::calcItemMtx(sead::Matrix34f* out, s32 index) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (mgr && mgr->mPlayerLink.hasProc() && mgr->mCarriedItemSlots == this &&
        mgr->isDemoActive()) {
        return calcItemMtxForDemo(out, index);
    }

    if (mFlags.isOn(Flag::IsMenu))
        return calcItemMtxOnUiActor(out, index);

    return calcItemMtxForGame(out, index);
}

bool CarriedItemSlots::isInActiveCarryBoxDemo() const {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (mgr && mgr->mPlayerLink.hasProc() && mgr->mCarriedItemSlots == this)
        return mgr->isDemoActive();

    return false;
}

// NON_MATCHING: pure codegen difference. Register allocation, instruction scheduling and one saved
// floating-point register differ in the matrix and quaternion code, so the stack frame is slightly
// larger; the computations and the calls are identical.
bool CarriedItemSlots::calcItemMtxForDemo(sead::Matrix34f* out, s32 index) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (index >= mUsedSlots.size())
        return false;

    auto* slot = mUsedSlots[index];
    if (!slot)
        return false;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return false;

    const s32 num_items = getNumItems();
    // The original reads the item count a second time here; its value is not used.
    getNumItems();

    s32 demo_index;
    if (!slot->isFairy()) {
        demo_index = slot->getDemoIndex();
        for (s32 i = 0; i < slot->getDemoIndex(); ++i) {
            if (mUsedSlots[i]->isFairy())
                --demo_index;
        }
    } else {
        demo_index = slot->getDemoIndex();
        for (s32 i = 0; i < slot->getDemoIndex(); ++i) {
            if (!mUsedSlots[i]->isFairy())
                --demo_index;
        }
        demo_index = num_items - 1 - demo_index;
    }

    if (demo_index == -1 || !((mgr->mDemoItemFlags >> demo_index) & 1)) {
        slot->getBodyTransform(out);
        return true;
    }

    const sead::Matrix34f& anim_root =
        slot->isFairy() ? mgr->mDemoFairyAnimRootMtx : mgr->mDemoLocAnimRootMtx;
    out->setMul(anim_root, mgr->mItemMtxs[demo_index]);
    out->setMul(mgr->mDemoBaseMtx, *out);

    const sead::Vector3f translation = out->getTranslation();
    const f32 rate = sead::Mathf::sin(mgr->mDemoAngle * 1.5707964f);
    const f32 inv_rate = 1.0f - rate;

    sead::Quatf slerped;
    slerped.slerpTo(slot->getDemoQuat(), sead::Quatf::unit, rate);

    sead::Quatf base_quat;
    out->toQuat(base_quat);

    out->fromQuat(base_quat * slerped);
    out->m[0][3] = translation.x - inv_rate * slot->getDemoOffset().x;
    out->m[1][3] = translation.y - inv_rate * slot->getDemoOffset().y;
    out->m[2][3] = translation.z - inv_rate * slot->getDemoOffset().z;

    return true;
}

// NON_MATCHING: pure codegen difference. The compiler allocated the object pointers, the bone
// validity flags and the matrix temporaries to different registers, kept the whole function in a
// smaller stack frame (it does not spill the extra rotation register the original saved), and
// materialised a couple of address/flag constants with different instructions, so the function is
// a few dozen bytes shorter. The computations, branches, calls and matrices are identical.
bool CarriedItemSlots::calcItemMtxOnUiActor(sead::Matrix34f* out, s32 index) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (index >= mUsedSlots.size())
        return false;

    auto* slot = mUsedSlots[index];
    if (!slot)
        return false;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return false;

    auto* ui_actor_mgr = OnUiActorMgr::instance();
    if (!ui_actor_mgr)
        return false;

    auto* ui_actor = ui_actor_mgr->getPlayer();
    if (!ui_actor)
        return false;

    if (ui_actor->getActorFlags2().isAnyOn(
            {ksys::act::Actor::ActorFlag2::Invisible, ksys::act::Actor::ActorFlag2::IsDeleted}))
        return false;

    auto* model = ui_actor->getModel();
    if (!model)
        return false;

    if (!mBoneAccessKey.isValid())
        mBoneAccessKey.search(model, sead::SafeString("Spine_2"));

    const bool has_bone = mBoneAccessKey.isValid();
    if (has_bone) {
        const gsys::BoneAccessKey& key = mBoneAccessKey.getKey();
        model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(out,
                                                                                key.bone_index);

        // Remap the bone's axes to the axes the item is laid out along.
        sead::Vector3f base0;
        sead::Vector3f base1;
        sead::Vector3f base2;
        out->getBase(base0, 0);
        out->getBase(base1, 1);
        out->getBase(base2, 2);
        out->setBase(0, base2);
        out->setBase(1, base0);
        out->setBase(2, base1);
    } else {
        *out = ui_actor->getMtx();
    }

    sead::Vector3f pos;
    mgr->getItemUiOffset(&pos, sead::Mathi::clamp(getNumItems(), 1, 5), index);

    if (has_bone) {
        pos.y += sUiCarriedItemBoneOffset.x;
        pos.z += sUiCarriedItemBoneOffset.y;
    }

    pos.rotate(*out);

    sead::Matrix34f rot;
    rot.makeR(mgr->getItemPutRotate(index));
    out->setMul(*out, rot);

    out->m[0][3] = pos.x + out->m[0][3];
    out->m[1][3] = pos.y + out->m[1][3];
    out->m[2][3] = pos.z + out->m[2][3];

    return true;
}

s32 CarriedItemSlots::getNumItems() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    return mUsedSlots.size();
}

s32 CarriedItemSlots::getNumFairyItems() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    s32 count = 0;
    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->isFairy())
            ++count;
    }

    return count;
}

// NON_MATCHING: pure codegen difference. The compiler schedules the 8-byte part of the vector copy
// before the 4-byte part; the same bytes are copied in both.
void CarriedItemSlots::getItemPutRotate(sead::Vector3f* out, s32 index) {
    if (!out)
        return;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return;

    const sead::Vector3f rot = mgr->getItemPutRotate(index);
    *out = rot;
}

// NON_MATCHING: pure codegen difference. The compiler assigns `this` and the manager pointer to
// the opposite registers from the original; the instruction sequence and the tail call are
// identical.
void CarriedItemSlots::getItemPutOffset(sead::Vector3f* out, s32 index) {
    if (!out)
        return;

    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return;

    mgr->getItemPutOffset(out, getNumItems(), index);
}

ksys::act::BaseProcLink* CarriedItemSlots::getItemActorLink(s32 index) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    if (index < 0)
        return nullptr;

    if (getNumItems() <= index)
        return nullptr;

    return mUsedSlots[index]->getActorLink();
}

s32 CarriedItemSlots::getItemActorNames(ksys::act::Actor*,
                                        sead::Buffer<sead::FixedSafeString<64>>* names) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    s32 count = 0;
    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (count >= names->size())
            break;

        if (mUsedSlots[i]->getActorName(&(*names)[count]))
            ++count;
    }

    return count;
}

void CarriedItemSlots::startItemsDemo() {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i)
        mUsedSlots[i]->startDemo();
}

f32 CarriedItemSlots::getItemDemoProgress(ksys::act::BaseProc* actor, f32 time) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    f32 progress = 0.0f;
    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (!mUsedSlots[i]->isActor(actor))
            continue;

        const s32 index = mUsedSlots[i]->getIndex();
        {
            const auto lock2 = sead::makeScopedLock(mCriticalSection);

            if (u32(index) < 5) {
                const auto& slot = mSlots[index];
                if (slot.getDemoDuration() <= 0.0f)
                    progress = slot.getDemoStartTime() > time ? 0.0f : 1.0f;
                else
                    progress = sead::Mathf::clamp(
                        (time - slot.getDemoStartTime()) / slot.getDemoDuration(), 0.0f, 1.0f);
            }
        }
        break;
    }

    return progress;
}

// NON_MATCHING: pure codegen difference. The compiler assigns the cached pointer to `mUsedSlots`
// and the boolean parameter to mirrored registers from the original; the instructions, calls and
// lock structure are otherwise identical.
bool CarriedItemSlots::removeItemByLink(ksys::act::BaseProcLink* link, bool delete_immediately) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->isActorLink(*link)) {
            auto* slot = mUsedSlots[i];
            mUsedSlots.erase(i);
            slot->releaseAndDeleteActor(delete_immediately);
            mFreeSlots.pushBack(slot);

            {
                const auto lock2 = sead::makeScopedLock(mCriticalSection);
                for (s32 j = 0, m = mUsedSlots.size(); j < m; ++j)
                    mUsedSlots[j]->setIndex(j);

                if (mUsedSlots.size() < 1) {
                    auto* mgr = PlayerCarryBoxMgr::instance();
                    if (mgr)
                        mgr->handleCarryBoxEventMaybe(6, this);
                }
            }

            --mPendingCount;
            return true;
        }
    }

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->hasSameActorNameAsLink(*link)) {
            auto* slot = mUsedSlots[i];
            mUsedSlots.erase(i);
            slot->releaseAndDeleteActor(delete_immediately);
            mFreeSlots.pushBack(slot);

            {
                const auto lock2 = sead::makeScopedLock(mCriticalSection);
                for (s32 j = 0, m = mUsedSlots.size(); j < m; ++j)
                    mUsedSlots[j]->setIndex(j);

                if (mUsedSlots.size() < 1) {
                    auto* mgr = PlayerCarryBoxMgr::instance();
                    if (mgr)
                        mgr->handleCarryBoxEventMaybe(6, this);
                }
            }

            --mPendingCount;
            return true;
        }
    }

    return false;
}

// NON_MATCHING: pure codegen difference. The compiler keeps the address of `mUsedSlots` in a
// register and loads the size through it, while the original uses the immediate `this` offset; the
// instructions and calls are otherwise identical.
bool CarriedItemSlots::removeItemActor(ksys::act::Actor* actor) {
    const auto lock = sead::makeScopedLock(mCriticalSection);

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->isActor(actor)) {
            auto* slot = mUsedSlots[i];
            mUsedSlots.erase(i);
            mFreeSlots.pushBack(slot);

            {
                const auto lock2 = sead::makeScopedLock(mCriticalSection);
                for (s32 j = 0, m = mUsedSlots.size(); j < m; ++j)
                    mUsedSlots[j]->setIndex(j);

                if (mUsedSlots.size() < 1) {
                    auto* mgr = PlayerCarryBoxMgr::instance();
                    if (mgr)
                        mgr->handleCarryBoxEventMaybe(6, this);
                }
            }

            --mPendingCount;
            return true;
        }
    }

    for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
        if (mUsedSlots[i]->hasSameActorName(actor)) {
            auto* slot = mUsedSlots[i];
            mUsedSlots.erase(i);
            mFreeSlots.pushBack(slot);

            {
                const auto lock2 = sead::makeScopedLock(mCriticalSection);
                for (s32 j = 0, m = mUsedSlots.size(); j < m; ++j)
                    mUsedSlots[j]->setIndex(j);

                if (mUsedSlots.size() < 1) {
                    auto* mgr = PlayerCarryBoxMgr::instance();
                    if (mgr)
                        mgr->handleCarryBoxEventMaybe(6, this);
                }
            }

            --mPendingCount;
            return true;
        }
    }

    return false;
}

// NON_MATCHING: pure codegen difference. The compiler folds the zero vertical component of the
// direction vectors out of their normalisation, fuses two negated products and selects a different
// max form, so the instruction selection, register allocation and stack layout differ slightly; the
// computations, branches and calls are identical.
void CarriedItemSlots::launchItemBodiesTowardTarget(ksys::phys::RigidBody* box_body, bool is_menu) {
    auto* mgr = PlayerCarryBoxMgr::instance();
    if (!mgr)
        return;

    const auto lock = sead::makeScopedLock(mCriticalSection);

    box_body->setLinearDamping(0.0f);

    if (is_menu) {
        sead::Matrix34f box_mtx;
        box_body->getTransform(&box_mtx);

        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        const sead::Matrix34f& player_mtx = accessor.getActorMtx();

        sead::Vector3f pos;
        pos.x = player_mtx.m[0][3];
        pos.y = box_mtx.m[1][3];
        pos.z = player_mtx.m[2][3];
        box_body->setPosition(pos);

        box_body->setLinearVelocity(sead::Vector3f::zero);
        box_body->setAngularVelocity(sead::Vector3f::zero);
        box_body->setGravityFactor(0.1f);

        for (s32 i = 0, n = mUsedSlots.size(); i < n; ++i) {
            auto* item_body = mUsedSlots[i]->getBody();
            sead::Vector3f item_pos;
            item_pos.x = player_mtx.m[0][3];
            item_pos.y = item_body->getPosition().y;
            item_pos.z = player_mtx.m[2][3];
            item_body->setPosition(item_pos);
        }
    } else {
        sead::Matrix34f box_mtx;
        box_body->getTransform(&box_mtx);

        const f32 dx = mLaunchTargetPos.x - box_mtx.m[0][3];
        const f32 dy = mLaunchTargetPos.y - box_mtx.m[1][3];
        const f32 dz = mLaunchTargetPos.z - box_mtx.m[2][3];
        const f32 dy_abs = sead::Mathf::abs(dy);

        sead::Vector3f dir(dx, 0.0f, dz);
        const f32 horiz = dir.normalize();

        const f32 height = mgr->getRandomItemLaunchHeight(nullptr);
        const f32 gravity = mgr->getRandomItemLaunchGravity(nullptr);
        const f32 gravity_factor = gravity * 0.3f;

        f32 t = sead::Mathf::sqrt(sead::Mathf::max(dy_abs + height * 2.0f - 0.05f, 0.0f) /
                                  gravity_factor);
        t = sead::Mathf::max(t, 1.0f);
        const f32 speed = horiz * 4.0f / t;

        sead::Vector3f velocity;
        velocity.x = dir.x * speed;
        velocity.y = 0.0f;
        velocity.z = dir.z * speed;
        velocity += sead::Vector3f::ey * height * (1.0f / t) * 8.0f;

        box_body->setGravityFactor(gravity_factor);
        box_body->setLinearVelocity(velocity);

        const s32 num_items = mUsedSlots.size();
        const f32 angle_step = 2.0f * sead::Mathf::pi() / static_cast<f32>(num_items);

        for (s32 i = 0; i < num_items; ++i) {
            auto* slot = mUsedSlots[i];

            f32 item_x = dx;
            f32 item_z = dz;
            if (num_items != 1) {
                const f32 angle = (static_cast<f32>(i) + 0.5f) * angle_step;
                const f32 sin_angle = sead::Mathf::sin(angle);
                const f32 cos_angle = sead::Mathf::cos(angle);
                const f32 scale_a = mgr->getItemLaunchHorizontalScale(nullptr);
                item_x = dx + scale_a * (dir.z * sin_angle - dir.x * cos_angle);
                const f32 scale_b = mgr->getItemLaunchHorizontalScale(nullptr);
                item_z = dz + scale_b * (dir.z * cos_angle + dir.x * sin_angle);
            }

            sead::Vector3f item_dir(item_x, 0.0f, item_z);
            const f32 item_horiz = item_dir.normalize();

            const f32 item_height = mgr->getRandomItemLaunchHeight(nullptr);
            const f32 item_gravity = mgr->getRandomItemLaunchGravity(nullptr);
            f32 t2 = sead::Mathf::sqrt(sead::Mathf::max(dy_abs + item_height * 2.0f - 0.05f, 0.0f) /
                                       item_gravity);
            t2 = sead::Mathf::max(t2, 1.0f);
            const f32 item_speed = item_horiz * 4.0f / t2;

            slot->resetTimeSinceLaunch();

            static_cast<ksys::phys::SphereRigidBody*>(slot->getBody())->setRadius(0.3f);

            auto* body = slot->getBody();
            if (slot->getActorBody()) {
                body->removeFromWorld();
                body = slot->getActorBody();
                body->setTransform(slot->getMtx());
                body->addToWorld();
                body->setContactPointInfo(slot->getBodyContactPointInfo());
            }

            body->disableContactLayer(ksys::phys::ContactLayer::EntityGround);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityGroundRough);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
            body->setGravityFactor(item_gravity);
            body->setContactLayer(mgr->mFlags.isOn(PlayerCarryBoxMgr::Flag::IsPutMarkerInRange) ?
                                      ksys::phys::ContactLayer::EntitySmallObject :
                                      ksys::phys::ContactLayer::EntityNoHit);
            body->setSystemGroupHandler(mSystemGroupHandler2);
            body->setContactNone();

            sead::Vector3f item_velocity;
            item_velocity.x = item_dir.x * item_speed;
            item_velocity.y = 0.0f;
            item_velocity.z = item_dir.z * item_speed;
            item_velocity += sead::Vector3f::ey * item_height * (1.0f / t2) * 8.0f;
            body->setLinearVelocity(item_velocity);
            body->enableGroundCollision(true);
            body->enableWaterCollision(true);
            body->setLinearDamping(0.0f);
            body->setAngularDamping(0.0f);
            body->addToWorld();

            if (slot->isFairy() || slot->isTypeInsect()) {
                const f32 spin =
                    sead::GlobalRandom::instance()->getF32() * 2.0f * sead::Mathf::pi();

                sead::Matrix34f spin_mtx;
                spin_mtx.makeR(sead::Vector3f::ey * spin);
                sead::Quatf spin_quat;
                spin_mtx.toQuat(spin_quat);

                sead::Quatf body_quat;
                body->getRotation(&body_quat);
                body_quat.inverse();
                body_quat.normalize();

                sead::Quatf delta = spin_quat * body_quat;
                delta.normalize();

                sead::Vector3f axis;
                axis.x = delta.x;
                axis.y = delta.y;
                axis.z = delta.z;
                axis.normalize();
                if (delta.w < 0.0f)
                    axis = -axis;

                const f32 angle = 2.0f * sead::Mathf::acos(sead::Mathf::abs(delta.w));
                body->setAngularVelocity(axis * (angle * 4.0f / t2));
            } else {
                sead::Vector3f angular_velocity;
                angular_velocity.x = sead::GlobalRandom::instance()->getF32() * 4.0f - 2.0f;
                angular_velocity.y = sead::GlobalRandom::instance()->getF32() * 4.0f - 2.0f;
                angular_velocity.z = sead::GlobalRandom::instance()->getF32() * 4.0f - 2.0f;
                body->setAngularVelocity(angular_velocity);
            }

            slot->getBodyContactPointInfo()->subscribeAllLayers();
        }
    }

    mFlags.set(Flag::IsLaunched);
}

}  // namespace uking
