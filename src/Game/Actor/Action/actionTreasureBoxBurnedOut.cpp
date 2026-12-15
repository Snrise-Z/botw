#include "Game/Actor/Action/actionTreasureBoxBurnedOut.h"

#include <gsys/gsysModel.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventELink.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSharpWeaponAddParam.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Reaction/actReactionMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

TreasureBoxBurnedOut::TreasureBoxBurnedOut(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TreasureBoxBurnedOut::~TreasureBoxBurnedOut() = default;

bool TreasureBoxBurnedOut::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the compiler colours the two local effects onto the same stack slot and the
// search helper's return-value scratch onto a different one, giving a smaller stack frame, and it
// inlines the ELink matrix setter (folding the caller's matrix scaling into it) instead of calling
// it out of line; the calls made, the values written and the control flow are identical.
void TreasureBoxBurnedOut::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();

    bool revival_enabled = false;
    if (auto* map_object = actor->getMapObject())
        revival_enabled = map_object->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalEnable);

    if (!actor->checkLinkBasicSig() && !(actor->isWaitRevivalForUsed() || revival_enabled) &&
        !*mIsOpenTreasureBox_a) {
        if (auto* model = actor->getModel())
            model->setVisible(false, 0);

        mMtx = actor->getMtx();
        sead::Vector3f pos = actor->getMtx().getTranslation();

        if (auto* body_set = actor->getRigidBodyByName(ksys::act::getStr_Body().cstr())) {
            const s32 num_bodies = body_set->getRigidBodies().size();
            for (s32 i = 0; i < num_bodies; ++i) {
                auto* body = body_set->getRigidBodies()[i];
                if (!body)
                    continue;

                body->setContactLayer(ksys::phys::ContactLayer::EntityNoHit);
                body->changeMotionType(ksys::phys::MotionType::Fixed);
                if (body->getHkBodyName() == sead::SafeString("Body"))
                    body->getCenterOfMassInWorld(&pos);
            }
        }

        if (auto* physics = actor->getPhysics())
            physics->removeFromWorld();

        mMtx.setTranslation(pos);
        spawnDropActor();

        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
        actor->getLodState()->getFlags10().set(0x40);
    } else {
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    if (actor->getChemicalStuff() && actor->getChemicalStuff()->mElementState == 3) {
        eft::Effect effect;
        ksys::xlink::xlinkSearchAndEmit(actor, "Chemical_BurnedOut", ksys::xlink::SearchType::Both,
                                        &effect);
        if (effect.mSLink.getEvent() &&
            effect.mSLink.getEvent()->getCreateId() == u32(effect.mSLink.getCreateId()))
            return;

        auto* chemical_proc = ksys::reaction::ReactionMgr::instance()->getChemicalProc();
        effect.mSLink = ksys::snd::searchAndEmitSLink(chemical_proc, "Chemical_BurnedOut", false);
        if (effect.mSLink.getEvent() &&
            effect.mSLink.getEvent()->getCreateId() == u32(effect.mSLink.getCreateId())) {
            // EventSLink's flag word and position are private in the xlink2 header.
            auto* base = reinterpret_cast<u8*>(effect.mSLink.getEvent()) + sizeof(xlink2::Event);
            auto* bits = reinterpret_cast<u16*>(base);
            bits[0] |= 0x100;
            *reinterpret_cast<sead::Vector3f*>(base + 0x24) = actor->getMtx().getTranslation();
            bits[1] |= 0x100;
        }
    } else {
        eft::Effect effect;
        ksys::xlink::xlinkSearchAndEmit(actor, "Disappear", ksys::xlink::SearchType::Both, &effect);

        auto* event = static_cast<xlink2::EventELink*>(effect.mELink.getEvent());
        if (event && event->getCreateId() == u32(effect.mELink.getCreateId()) &&
            event->getMtxSetType() == 0) {
            sead::Matrix34f mtx = actor->getMtx();
            const sead::Vector3f& scale = actor->getScale();
            mtx.m[0][0] *= scale.x;
            mtx.m[0][1] *= scale.y;
            mtx.m[0][2] *= scale.z;
            mtx.m[1][0] *= scale.x;
            mtx.m[1][1] *= scale.y;
            mtx.m[1][2] *= scale.z;
            mtx.m[2][0] *= scale.x;
            mtx.m[2][1] *= scale.y;
            mtx.m[2][2] *= scale.z;
            effect.setMtxELink(mtx);
        }

        actor->getXLink()->x_3();
    }
}

void TreasureBoxBurnedOut::leave_() {
    mProcHandle.deleteProc();
}

void TreasureBoxBurnedOut::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

// NON_MATCHING: the compiler lays out the weapon-drop path after the generic drop path (instead
// of branching over the generic path as in the original), which also splits the derived-parameter
// cast away from the call that uses it, and allocates the cast result to a different temporary;
// the paths, arguments and control flow are identical.
void TreasureBoxBurnedOut::spawnDropActor() {
    auto* actor = getActor();
    const char* profile;
    bool is_weapon = false;
    if (ksys::act::InfoData::instance()->getActorProfile(&profile, mDropActorName_a->cstr()))
        is_weapon = uking::act::getWeaponTypeId(sead::SafeString(profile)) != -1;

    if (is_weapon) {
        auto* var = *static_cast<uking::AITreeVariableBase**>(mSharpWeaponAddParam_a);
        auto* param = sead::DynamicCast<uking::SharpWeaponAddParam>(var);
        uking::act::requestCreateActorForTreasureChestDrop(
            mDropActorName_a->cstr(), mMtx, 1.0f,
            ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &mProcHandle, -1, false,
            param ? &param->mModifierInfo : nullptr, actor->getMapObject(), 1, 1);
        return;
    }

    ksys::act::InstParamPack params;
    params->addMatrix(mMtx);
    if (auto* map_object = actor->getMapObject())
        ksys::act::ActorCreator::addAITreeParam(
            params, static_cast<u32>(map_object->getRevivalGameDataFlagHash()),
            ksys::act::getStr_AtvKeyActorSaveDataIndex());
    ksys::act::ActorCreator::instance()->requestCreateActor(
        mDropActorName_a->cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mProcHandle, &params, nullptr, 1);
}

// NON_MATCHING: the compiler reloads the actor pointer from the object base instead of reusing
// the pointer it already advanced past the handle member; the value and behaviour are identical.
void TreasureBoxBurnedOut::calc_() {
    if (!mProcHandle.isAllocatedOrFailed()) {
        auto* actor = getActor();
        actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsNoSystemDelete);
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }

    if (mProcHandle.isProcReady()) {
        mProcLink.acquire(sead::DynamicCast<ksys::act::BaseProc>(mProcHandle.releaseAndWakeProc()),
                          false);
        return;
    }

    if (mProcHandle.hasProcCreationFailed()) {
        mProcHandle.deleteProcIfFailed();
        spawnDropActor();
    }
}

}  // namespace uking::action
