#include "Game/Scene/Resetter.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/SceneMgr.h"
#include "Game/Scene/gameScene.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking {

// NON_MATCHING: only createInstance is affected; the member initialisation order is identical but
// the compiler hoists the second safe string's setup and delays the disposer's bookkeeping.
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

}  // namespace uking
