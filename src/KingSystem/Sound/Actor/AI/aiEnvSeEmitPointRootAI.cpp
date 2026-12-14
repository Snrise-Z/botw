#include "KingSystem/Sound/Actor/AI/aiEnvSeEmitPointRootAI.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Sound/sndEnvSeEmitPoint.h"
#include "KingSystem/Sound/sndEnvSeEmitPointList.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

namespace {

/// Registers the actor's emit point with the sound manager or unregisters it, depending on
/// whether it should be playing a sound.
void notifyEmitPointChanged(ksys::act::Actor* actor, bool should_play) {
    auto* point = sead::DynamicCast<EnvSeEmitPoint>(actor);
    if (!point)
        return;

    EnvSeEmitPointList* list = SoundMgr::instance()->mEnvSePointMgr->mEmitPointList;
    if (should_play)
        list->add(point);
    else
        list->remove(point);
}

}  // namespace

EnvSeEmitPointRootAI::EnvSeEmitPointRootAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnvSeEmitPointRootAI::~EnvSeEmitPointRootAI() = default;

bool EnvSeEmitPointRootAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The zero for the ignored height component is
// materialised one instruction earlier than in the original; the arithmetic, the result and
// the register allocation are otherwise identical, so the difference is only the instruction
// schedule.
void EnvSeEmitPointRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    f32 distance = sead::Mathf::maxNumber();
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::ActorSystem::instance()->getPlayer(&accessor);
        if (accessor.hasProc()) {
            const sead::Matrix34f& player_mtx = accessor.getActorMtx();
            if (mActor) {
                const sead::Vector3f player_pos = player_mtx.getTranslation();
                sead::Vector3f diff = mActor->getMtx().getTranslation() - player_pos;
                diff.y = 0.0f;
                distance = diff.length();
            }
        }
    }

    if (*mInvalidatePlayDistance_s > distance || distance > *mPlayDistance_s) {
        changeChild("待機");
        notifyEmitPointChanged(mActor, false);
    } else {
        changeChild("再生");
        notifyEmitPointChanged(mActor, true);
    }
}

// NON_MATCHING: pure codegen difference. See enter_: the zero for the ignored height component
// is materialised one instruction earlier than in the original; the result is identical.
void EnvSeEmitPointRootAI::calc_() {
    f32 distance = sead::Mathf::maxNumber();
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::ActorSystem::instance()->getPlayer(&accessor);
        if (accessor.hasProc()) {
            const sead::Matrix34f& player_mtx = accessor.getActorMtx();
            if (mActor) {
                const sead::Vector3f player_pos = player_mtx.getTranslation();
                sead::Vector3f diff = mActor->getMtx().getTranslation() - player_pos;
                diff.y = 0.0f;
                distance = diff.length();
            }
        }
    }

    if (isCurrentChild("待機")) {
        if (*mInvalidatePlayDistance_s + 3.0f > distance || distance > *mPlayDistance_s - 3.0f)
            return;

        changeChild("再生");
        notifyEmitPointChanged(mActor, true);
    } else if (isCurrentChild("再生")) {
        if (distance < *mInvalidatePlayDistance_s || *mPlayDistance_s < distance) {
            changeChild("待機");
            notifyEmitPointChanged(mActor, false);
        }
    }
}

void EnvSeEmitPointRootAI::leave_() {
    ksys::act::ai::Ai::leave_();

    notifyEmitPointChanged(mActor, false);
}

void EnvSeEmitPointRootAI::loadParams_() {
    getStaticParam(&mInvalidatePlayDistance_s, "InvalidatePlayDistance");
    getStaticParam(&mPlayDistance_s, "PlayDistance");
}

}  // namespace ksys::snd
