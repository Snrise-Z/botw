#include "KingSystem/ActorSystem/actActorReset.h"

#include <xlink2/xlink2SystemELink.h>
#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Framework/frmMCMgr.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLinkTag.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Terrain/terrain.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::act {

sead::SafeArray<sead::FixedSafeString<64>, 8> sResetActorNames;
s32 sResetActorType = 3;
bool sUseResetActorPos = false;
sead::Vector3f sResetActorPos{};

// NON_MATCHING: Codegen-only differences: the compiler schedules the initialization of the token
// iterator and the reset-state globals differently, accesses the reset-state globals through the
// GOT instead of PC-relative addressing, hoists the token count increment, and allocates
// registers differently.
void deleteAllActors(s32 reset_type, const sead::SafeString& actor_names, bool use_reset_pos,
                     const sead::Vector3f& reset_pos, bool clear_gear_mgr_targets) {
    for (auto& name : sResetActorNames)
        name = sead::SafeString::cEmptyString;

    u8 count = 0;
    auto it = actor_names.tokenBegin(",");
    const auto end = actor_names.tokenEnd(",");
    for (; it != end; ++it) {
        sead::FixedSafeString<64> token;
        it.get(&token);
        sResetActorNames[count] = token;
        ++count;
    }

    auto* placement_mgr = map::PlacementMgr::instance();
    if (!placement_mgr)
        return;
    if (!placement_mgr->mPlacementActors)
        return;

    sResetActorType = reset_type;
    sUseResetActorPos = use_reset_pos;
    sResetActorPos = reset_pos;

    BaseProcMgr::instance()->restartInitializerThreads();

    auto* proc_mgr = BaseProcMgr::instance();
    const auto filters = BaseProcMgr::ProcFilter::Sleeping | BaseProcMgr::ProcFilter::Initializing |
                         BaseProcMgr::ProcFilter::SkipAccessCheck;

    auto* cs = proc_mgr->lockProcMap();
    for (auto* proc = proc_mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = proc_mgr->getNextProc(cs, proc, filters)) {
        if (sead::DynamicCast<map::LinkTag>(proc) != nullptr)
            continue;

        auto* actor = sead::DynamicCast<Actor>(proc);
        if (!actor)
            continue;

        if (actor->getName() == "Obj_SupportApp_Wind") {
            actor->sleep(BaseProc::SleepWakeReason::Normal);
            continue;
        }

        if (clear_gear_mgr_targets &&
            actor->getActorFlags2().isOn(Actor::ActorFlag2::IsGearMgrTarget)) {
            actor->getActorFlags2().reset(Actor::ActorFlag2::IsGearMgrTarget);
        }

        if (!actor->shouldResetAtSystemReset())
            continue;

        evt::Manager::instance()->setActorBeingDeletedOnContexts(actor);

        if (actor->getMapObject() == nullptr) {
            actor->deleteLater(BaseProc::DeleteReason::Normal);
        } else {
            actor->becomePreActor(3, BaseProc::DeleteReason::Normal);
            if (actor->isCalc() || actor->isDelete())
                actor->getMapObject()->getFlags0().reset(map::Object::Flag0::LinkRevival);
        }

        actor->setFlag(Actor::ActorFlag::IsQueuedForResetDeletion, true);
        if (actor->getXLink() != nullptr)
            actor->getXLink()->resetELinkEvents();
    }
    proc_mgr->unlockProcMap();

    frm::MCMgr::instance()->processAllBaseProcMgrJobsType3();

    auto* cs2 = proc_mgr->lockProcMap();
    for (auto* proc = proc_mgr->getNextProc(cs2, nullptr, filters); proc != nullptr;
         proc = proc_mgr->getNextProc(cs2, proc, filters)) {
        auto* link_tag = sead::DynamicCast<map::LinkTag>(proc);
        if (!link_tag)
            continue;

        if (link_tag->isObjectGenGroupDone())
            link_tag->deleteAndMarkObjectCreated();
    }
    proc_mgr->unlockProcMap();

    if (reset_type == 0) {
        auto* gdt_mgr = gdt::Manager::instance();
        gdt_mgr->mBitFlags.set(gdt::Manager::BitFlag::RequestResetFlags);
        gdt_mgr->mResetFlags.set(gdt::Manager::ResetFlag::ResetOnStageGeneration);
    } else if (reset_type == 1) {
        auto* gdt_mgr = gdt::Manager::instance();
        gdt_mgr->setBool(false, "StolenBook_Alert_NPC007");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC007_1");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC007_2");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC007_3");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC007_4");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC007_5");
        gdt_mgr->setBool(false, "StolenBook_Destination_NPC007");
        gdt_mgr->setBool(false, "StolenBook_NakinCheck");
        gdt_mgr->setBool(false, "StolenBook_Return_NPC007");
        gdt_mgr->setBool(false, "StolenBook_Alert_NPC008");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC008_1");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC008_2");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC008_3");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC008_4");
        gdt_mgr->setBool(false, "StolenBook_Destination_NPC008");
        gdt_mgr->setBool(false, "StolenBook_Return_NPC008");
        gdt_mgr->setBool(false, "StolenBook_Alert_NPC016");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC016_1");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC016_2");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC016_3");
        gdt_mgr->setBool(false, "StolenBook_SpeechBalloon_NPC016_4");
        gdt_mgr->setBool(false, "StolenBook_Destination_NPC016");
        gdt_mgr->setBool(false, "StolenBook_Return_NPC016");
    }

    if (auto* world_mgr = world::Manager::instance())
        world_mgr->resetChemicalObjects();

    if (reset_type == 0) {
        if (eft::System::instance() != nullptr)
            xlink2::SystemELink::instance()->killAllOneTimeEvent();

        auto* terrain = tera::Terrain::instance();
        if (terrain != nullptr && (terrain->mFlags & 2))
            tera::Terrain::resetFieldData(terrain->getFieldManager());

        for (auto& obj :
             placement_mgr->mTraverseResults[1 - placement_mgr->mTraverseResultIdx].pre_actors) {
            obj.getFlags0().reset(map::Object::Flag0::PendingDelete);
        }
        for (auto& obj :
             placement_mgr->mTraverseResults[1 - placement_mgr->mTraverseResultIdx].actors) {
            obj.getFlags0().reset(map::Object::Flag0::PendingDelete);
        }

        sead::Vector3f pos = sead::Vector3f::zero;
        if (ksys::act::ActorSystem::instance() != nullptr &&
            ksys::act::ActorSystem::instance()->getPlayerIPlayer() != nullptr &&
            ksys::act::ActorSystem::instance()->getPlayerIPlayer()->getPlayer() != nullptr) {
            pos = ksys::act::ActorSystem::instance()
                      ->getPlayerIPlayer()
                      ->getPlayer()
                      ->getMtx()
                      .getTranslation();
        }
        placement_mgr->auto6(1000.0f, pos, true, nullptr);
    }

    if (reset_type == 2) {
        auto* actors = placement_mgr->mPlacementActors;
        auto* lock = &actors->mLock;
        lock->readLock();

        if (actors->getNumGroups() > 0) {
            for (s32 group = 0; group < actors->getNumGroups(); ++group) {
                const s32 num_objs = actors->getNumObjs(group);
                for (s32 i = 0; i < num_objs; ++i) {
                    auto* obj = actors->getObj(group, i);
                    if (obj == nullptr)
                        continue;

                    if (actors->mActorData[obj->getActorDataIdx()].mFlags.isOnBit(
                            map::ActorData::Flag::EnemyOrNpc)) {
                        obj->getFlags0().set(map::Object::Flag0::ResetPending);
                    }
                }
            }
        }

        if (ActorSystem::instance() != nullptr) {
            ActorSystem::instance()->invokeAutoPlacementMgrInvoker3();
            ActorSystem::instance()->invokeRadarMgrInvoker();
        }

        lock->readUnlock();
    }

    if (auto* horse_mgr = uking::act::HorseMgr::instance())
        horse_mgr->sleepHorsesForDeleteAllActors(reset_type);

    map::PlacementMgr::instance()->mReadyFrameCount = 0;

    for (auto& name : sResetActorNames)
        name = sead::SafeString::cEmptyString;

    BaseProcMgr::instance()->unblockInitDeleteTasks();
}

}  // namespace ksys::act
