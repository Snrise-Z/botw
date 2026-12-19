#include "Game/Actor/AI/aiNPCMamonoShopRoot.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Graphics/gfxSkyOcclusion.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

NPCMamonoShopRoot::NPCMamonoShopRoot(const InitArg& arg) : NPCRoot(arg) {}

NPCMamonoShopRoot::~NPCMamonoShopRoot() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool NPCMamonoShopRoot::init_(sead::Heap* heap) {
    return NPCRoot::init_(heap);
}

void NPCMamonoShopRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCRoot::enter_(params);

    if (auto* physics = mActor->getPhysics()) {
        if (auto* cloth_set = physics->getClothSet())
            cloth_set->mFlags |= 0x20000;
    }

    if (mActor->getState() == ksys::act::BaseProc::State::Calc)
        return;

    const auto* schedule = mActor->getSchedule();
    if ((schedule && schedule->mTimelineName == "Action1") || isPlayerNearShop()) {
        // Hide the NPC until the shop the player approached has opened.
        mIsWaitingForShopOpen = true;
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        ksys::act::setEnabledTalkAndLockOn(mActor, false);

        if (auto* cc = mActor->getCharacterController()) {
            cc->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
            cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
            cc->disableContactLayer(ksys::phys::ContactLayer::EntityObject);
            cc->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
            cc->disableContactLayer(ksys::phys::ContactLayer::EntityHitOnlyWater);
        }

        if (auto* body = mActor->findPhysicsBodyByName(uking::act::getStr_Tgt().cstr(), "Body"))
            body->removeFromWorld();

        if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor))
            npc->mFlags |= 0x20000000;
    } else {
        mIsWaitingForShopOpen = false;
        mActor->emitBasicSigOn();
        ksys::gdt::setBoolByKey(true, "MamonoShop_Start", false);
    }
}

void NPCMamonoShopRoot::calc_() {
    NPCRoot::calc_();

    const auto* schedule = mActor->getSchedule();
    if (!schedule)
        return;

    ksys::act::ActorLinkConstDataAccess shop;
    ksys::act::findLinkedActor(&shop, mActor, "TwnObj_MamonoShop_A_01");

    if (!mIsWaitingForShopOpen || schedule->mCurrentNodeName != "Action2")
        return;

    // The shop actor is no longer hidden, so it has opened: show the NPC again.
    // Bit 5 of the actor flags is Actor::ActorFlag2::Invisible.
    if (!shop.hasProc() || shop.checkFlag2(5))
        return;

    mIsWaitingForShopOpen = false;
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
    mActor->updateTalkAndLockOnAttention();

    if (auto* cc = mActor->getCharacterController())
        cc->setContactNone();

    if (auto* body = mActor->findPhysicsBodyByName(uking::act::getStr_Tgt().cstr(), "Body"))
        body->addToWorld();

    if (auto* npc = sead::DynamicCast<uking::act::NPC>(mActor))
        npc->mFlags &= ~0x20000000;

    ksys::act::setEnabledTalkAndLockOn(mActor, true);
    mActor->emitBasicSigOn();
    ksys::gdt::setBoolByKey(true, "MamonoShop_Start", false);
}

void NPCMamonoShopRoot::leave_() {
    NPCRoot::leave_();
}

void NPCMamonoShopRoot::loadParams_() {
    NPCRoot::loadParams_();
    getMapUnitParam(&mMamonoShopPlacement_m, "MamonoShopPlacement");
}

// NON_MATCHING: the compiler materialises the result of the distance comparison with a
// conditional set instead of branching to a block that yields true. The computed values, the
// control flow and the result are identical. Codegen only.
bool NPCMamonoShopRoot::isPlayerNearShop() {
    bool is_near = false;

    ksys::act::ActorLinkConstDataAccess shop;
    ksys::act::findLinkedActor(&shop, mActor, "TwnObj_MamonoShop_A_01");
    if (shop.hasProc()) {
        const sead::Matrix34f& shop_mtx = shop.getActorMtx();
        const f32 shop_x = shop_mtx.m[0][3];
        const f32 shop_z = shop_mtx.m[2][3];
        const f32 max_distance =
            mActor->getState() == ksys::act::BaseProc::State::Calc ? 30.0f : 5.0f;
        const sead::Vector3f& player_pos = uking::act::PlayerInfo::instance()->getPlayerPos();

        const f32 dx = shop_x - player_pos.x;
        const f32 dz = shop_z - player_pos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) < max_distance)
            is_near = true;
    }

    return is_near;
}

void NPCMamonoShopRoot::onPreDelete() {
    if (auto* system = ksys::gfx::System::instance()) {
        if (auto* sky_occlusion = system->getSkyOcclusion())
            sky_occlusion->mFlags |= 0x80000000;
    }

    mActor->emitBasicSigOff();
    ksys::gdt::setBoolByKey(false, "MamonoShop_Start", false);
    ksys::gdt::setBoolByKey(false, "MamonoShop_OpenStop", false);
    ksys::gdt::setBoolByKey(false, "MamonoShop_Forward", false);
}

bool NPCMamonoShopRoot::hasPreDeleteCb() {
    return true;
}

}  // namespace uking::ai
