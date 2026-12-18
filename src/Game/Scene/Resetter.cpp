#include "Game/Scene/Resetter.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actWolfLinkMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "Game/Event/eventEventPlayerFlowchart.h"
#include "Game/PauseCtrl.h"
#include "Game/Scene/SceneMgr.h"
#include "Game/Scene/gameScene.h"
#include "Game/StasisMgr.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorReset.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Graphics/gfxMassRenderer.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Terrain/terrain.h"

namespace uking {

namespace {

/// "ネタリセット[<phase>]": the phase is appended to the reset name for debugging.
const char* const sPhaseNames[] = {
    "",
    "リセット開始",
    "アクタ生成停止中",
    "アクタ生成停止待ち",
    "全アクター削除",
    "全アクター削除待ち",
    "プレイヤーワープ",
    "特別処理",
    "アクタ生成開始",
    "リソースロード",
    "リセット処理",
    "処理完了待ち",
    "フェードイン前の準備",
    "システムリセット終了処理",
};

}  // namespace

// NON_MATCHING: ...
SEAD_SINGLETON_DISPOSER_IMPL(Resetter)

void Resetter::init() {}

bool Resetter::finishedReset() {
    return mPhase == Phase::Idle;
}

// NON_MATCHING: the original emits a redundant reset-type check at the end and therefore stores
// mPhase and mResetType separately; the compiler folds the check away here and merges the two
// member stores into a pair store. The logic is identical.
bool Resetter::startReset(s32 reset_type, s32 reset_option, const sead::SafeString& actor_names,
                          bool reset_camera, bool clear_gear_mgr_targets) {
    mActorNames.copy(actor_names);

    if (mPhase != Phase::Idle)
        return false;
    if (hasLoadingScreenStarted())
        return false;

    mPhase = Phase::ResetStart;
    mResetOption = reset_option;
    mResetCamera = reset_camera;
    mClearGearMgrTargets = clear_gear_mgr_targets;
    mResetType = reset_type;
    return true;
}

// NON_MATCHING: only the inlined startReset tail differs (see startReset above): the redundant
// reset-type check is folded away and the phase/reset-type stores are merged into one pair store.
bool Resetter::requestWarpResetToPos(s32 reset_type, s32 reset_option,
                                     const sead::Vector3f& translate, const sead::Vector3f& rotate,
                                     const sead::Vector3f& scale,
                                     const sead::SafeString& actor_names, bool reset_camera) {
    mWarpPlayer = true;
    mResetTransform.makeSRT(scale, sead::Vector3f(0.0f, sead::Mathf::deg2rad(rotate.y), 0.0f),
                            translate);
    return startReset(reset_type, reset_option, actor_names, reset_camera, false);
}

// NON_MATCHING: only codegen. The reset transform temporary is laid out differently and the
// surrounding register allocation plus the larger frame differ, and the inlined startReset tail
// differs (see startReset above).
bool Resetter::requestWarpResetToMapPosition(s32 reset_type, s32 reset_option,
                                             const sead::SafeString& pos_name,
                                             const sead::SafeString& actor_names,
                                             bool reset_camera) {
    mWarpPlayer = true;

    sead::Vector3f map_pos[2];
    sead::Matrix34f transform;
    if (SceneMgr::instance()->getMapPosition(pos_name, map_pos,
                                             SceneMgr::instance()->getStageName(), nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        if (accessor.hasProc()) {
            const f32 scale = act::getActorScale(&accessor).x;
            transform.makeSRT(sead::Vector3f(scale, scale, scale),
                              sead::Vector3f(0.0f, sead::Mathf::deg2rad(map_pos[1].y), 0.0f),
                              map_pos[0]);
        }
    }
    mResetTransform = transform;

    return startReset(reset_type, reset_option, actor_names, reset_camera, false);
}

// NON_MATCHING: codegen only. The stack frame is 0x10 bytes larger because the compiler keeps one
// more floating-point value live across the helper calls, register allocation and instruction
// scheduling differ throughout, and the air-octa flag reset clears its six flags with separate
// atomics instead of one combined mask. The state machine and all of its side effects are
// identical.
void Resetter::calc() {
    mPhaseName.format("ネタリセット[%s]", sPhaseNames[static_cast<u32>(mPhase)]);

    switch (mPhase) {
    case Phase::Idle:
        break;

    case Phase::ResetStart: {
        ksys::ui::showLoadSaveIcon(true);

        if (!ksys::VFR::instance()->hasIntervalOverride())
            ksys::VFR::instance()->setIntervalOverride(2);

        if (auto* actor_system = ksys::act::ActorSystem::instance()) {
            actor_system->invokeAutoPlacementMgrInvoker3();
            actor_system->invokeRadarMgrInvoker();
        }

        if (auto* placement_mgr = ksys::map::PlacementMgr::instance())
            placement_mgr->mFlags.set(ksys::map::PlacementMgr::MgrFlag::StageResetInProgress);

        ksys::evt::Manager::instance()->setIsResetting(true);

        if (auto* wolf_link_mgr = WolfLinkMgr::instance())
            wolf_link_mgr->storeWolfLink();

        if (auto* placement_mgr = ksys::map::PlacementMgr::instance()) {
            if (auto* mass_renderer = placement_mgr->mMassRenderer)
                mass_renderer->clearFading();
        }

        ksys::act::ActorSystem::instance()->setMassRendererEnabled(false);

        if (mResetCamera) {
            if (auto* holder = act::CameraActorHolder::getInstance()) {
                if (auto* camera = holder->getCameraActor())
                    camera->resetLookAtToPlayer();
            }
        }

        mPhase = Phase::StoppingActorGeneration;
        break;
    }

    case Phase::StoppingActorGeneration:
        if (ksys::act::ActorSystem::instance() != nullptr &&
            !ksys::act::ActorSystem::instance()->__auto1()) {
            break;
        }

        ksys::act::BaseProcMgr::instance()->setActorGenerationEnabled(false);
        ksys::act::BaseProcMgr::instance()->cancelInitializerTasks();
        ksys::act::BaseProcMgr::instance()->incrementWorldResetCount();
        mPhase = Phase::WaitingForActorGenerationStop;
        break;

    case Phase::WaitingForActorGenerationStop: {
        bool waiting = false;
        if (ksys::act::ActorSystem::instance() != nullptr)
            waiting = !ksys::act::ActorSystem::instance()->a();
        if (ksys::map::PlacementMgr::instance() != nullptr)
            waiting |= ksys::map::PlacementMgr::instance()->auto1();
        if (waiting)
            break;

        PauseCtrl::instance()->setFlag(4, true);
        mPhase = Phase::DeletingActors;
        break;
    }

    case Phase::DeletingActors: {
        if (mResetOption == 1) {
            mPhase = Phase::WarpingPlayer;
            break;
        }

        sead::Vector3f reset_pos = sead::Vector3f::zero;
        if (mWarpPlayer) {
            reset_pos = mResetTransform.getTranslation();
        } else if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
            reset_pos = player->getMtx().getTranslation();
        }

        ksys::act::deleteAllActors(mResetType == 1, mActorNames, mResetOption == 2, reset_pos,
                                   mClearGearMgrTargets);
        mPhase = Phase::WaitingForActorsDeleted;
        break;
    }

    case Phase::WaitingForActorsDeleted:
        if (mResetOption != 1) {
            if (!ksys::act::areAllActorsDeletedForReset())
                break;

            if (auto* placement_mgr = ksys::map::PlacementMgr::instance()) {
                if (auto* actors = placement_mgr->mPlacementActors) {
                    actors->mLock.readLock();

                    const s32 num_groups = actors->getNumGroups();
                    for (s32 group = 0; group < num_groups; ++group) {
                        const s32 num_objs = actors->getNumObjs(group);
                        for (s32 i = 0; i < num_objs; ++i) {
                            auto* obj = actors->getObj(group, i);
                            const char* name = obj->getUnitConfigName();
                            if (ksys::act::isAirOctaPlatform(name) ||
                                ksys::act::isAirOctaWoodPlatformDlc(name) ||
                                ksys::act::hasTag(name, 0x2bf99ca0) ||
                                sead::SafeString(name) == "AirOcta_Tag") {
                                auto& flags = obj->getFlags0();
                                flags.reset(ksys::map::Object::Flag0::MapPassiveSpawnRequested);
                                flags.reset(ksys::map::Object::Flag0::ActorSpawnRequested);
                                flags.reset(ksys::map::Object::Flag0::ActorSpawned);
                                flags.reset(ksys::map::Object::Flag0::Revival);
                                flags.reset(ksys::map::Object::Flag0::RevivalLink);
                                flags.reset(ksys::map::Object::Flag0::LinkRevival);
                            }
                        }
                    }

                    actors->mLock.readUnlock();
                }
            }
        }

        ksys::act::BaseProcMgr::instance()->decrementWorldResetCount();
        mPhase = Phase::WarpingPlayer;
        break;

    case Phase::WarpingPlayer:
        if (mWarpPlayer) {
            if (auto* player = act::PlayerInfo::instance()->getPlayer()) {
                player->setNewPlayerMtx(mResetTransform);
                if (player->isRidingHorse()) {
                    auto* proc = act::PlayerInfo::instance()->getHorseLink().getProc(nullptr);
                    if (auto* actor = sead::DynamicCast<ksys::act::Actor>(proc))
                        actor->setMtx(mResetTransform, false, true);
                }
            }
        }
        mPhase = Phase::SpecialProcessing;
        break;

    case Phase::SpecialProcessing:
        if (mResetOption != 1 && mResetType == 0)
            ksys::phys::System::instance()->waitForResourceCreation();
        mPhase = Phase::StartingActorGeneration;
        break;

    case Phase::StartingActorGeneration:
        ksys::act::BaseProcMgr::instance()->setActorGenerationEnabled(true);

        if (auto* actor_system = ksys::act::ActorSystem::instance()) {
            actor_system->callAutoPlacementInvoker3();
            actor_system->callRadarMgrInvoker();
        }

        if (auto* placement_mgr = ksys::map::PlacementMgr::instance()) {
            placement_mgr->mFlags.set(ksys::map::PlacementMgr::MgrFlag::ActorGenerationInProgress);
            placement_mgr->mFlags.reset(ksys::map::PlacementMgr::MgrFlag::StageResetInProgress);
        }

        if (auto* camera = ksys::CameraMgr::instance()->getLookAtCamera())
            ksys::terrainSetCameraLookAtPos(camera->getPos());

        mPhase = Phase::LoadingResources;
        break;

    case Phase::LoadingResources:
        if (auto* camera = ksys::CameraMgr::instance()->getLookAtCamera()) {
            if (!ksys::isResourceLoadDone(camera->getPos(), mPhaseName))
                break;
        }
        mPhase = Phase::Resetting;
        break;

    case Phase::Resetting:
        ui::resetScreensOnPlayerReset();
        StasisMgr::instance()->setCooldownTimer(0);
        ksys::act::BaseProcMgr::instance()->removeSpecialJobTypes(0x7f);
        ksys::act::BaseProcMgr::instance()->clearMode();
        if (auto* placement_mgr = ksys::map::PlacementMgr::instance())
            placement_mgr->mReadyFrameCount = 0;
        mPhase = Phase::WaitingForProcessing;
        break;

    case Phase::WaitingForProcessing: {
        auto* placement_mgr = ksys::map::PlacementMgr::instance();
        if (placement_mgr != nullptr) {
            if (placement_mgr->mReadyFrameCount < 11)
                break;

            placement_mgr->mFlags.reset(
                ksys::map::PlacementMgr::MgrFlag::ActorGenerationInProgress);
            placement_mgr->mWarpPlayerPos = placement_mgr->mCameraPos;

            if (auto* event = ksys::evt::Manager::instance()->getActiveEvent()) {
                auto* flow =
                    sead::DynamicCast<event::EventPlayerFlowchart>(event->getFlowControl());
                if (flow != nullptr)
                    flow->setWarpPos(placement_mgr->mCameraPos);
            }
        }

        gameSceneSetNeedStageGenFinalStepInPreCalc();
        mPhase = Phase::PreparingFadeIn;
        break;
    }

    case Phase::PreparingFadeIn:
        if (gameSceneIsNotNeedStageGenFinalStepInPreCalc())
            mPhase = Phase::ReadyForFadeIn;
        break;

    case Phase::ReadyForFadeIn:
        ksys::ui::showLoadSaveIcon(false);
        ksys::evt::Manager::instance()->setIsResetting(false);

        if (ksys::VFR::instance()->hasIntervalOverride())
            ksys::VFR::instance()->clearIntervalOverride();

        if (auto* wolf_link_mgr = WolfLinkMgr::instance())
            wolf_link_mgr->respawnStoredWolfLink();

        mWarpPlayer = false;
        mClearGearMgrTargets = false;
        mActorNames.copy(sead::SafeString::cEmptyString);

        PauseCtrl::instance()->setFlag(4, false);
        mPhase = Phase::Idle;
        break;
    }
}

}  // namespace uking
