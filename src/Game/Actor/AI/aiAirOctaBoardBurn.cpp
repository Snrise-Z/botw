#include "Game/Actor/AI/aiAirOctaBoardBurn.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AirOctaBoardBurn::AirOctaBoardBurn(const InitArg& arg) : SeqTwoAction(arg) {}

AirOctaBoardBurn::~AirOctaBoardBurn() = default;

bool AirOctaBoardBurn::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void AirOctaBoardBurn::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* data_mgr = getDataMgr();

    sead::Vector3f pos = sead::Vector3f::zero;
    ksys::act::ActorLinkConstDataAccess accessor;
    if (data_mgr) {
        if (ksys::act::acquireActor(&data_mgr->mBaseProcLink2, &accessor) && accessor.hasProc()) {
            // Burn the octas at the position of the board the octas are attached to.
            const sead::Matrix34f& mtx = accessor.getActorMtx();
            pos.x = mtx.m[0][3];
            pos.y = mtx.m[1][3];
            pos.z = mtx.m[2][3];
        }
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    SeqTwoAction::enter_(&pack);
}

void AirOctaBoardBurn::calc_() {
    SeqTwoAction::calc_();

    if (isCurrentChild("先行動"))
        getActor()->requestNoticeUIState(4, 0.0f);
    else
        getActor()->requestNoticeUIState(0, 0.0f);
}

void AirOctaBoardBurn::leave_() {
    SeqTwoAction::leave_();
}

void AirOctaBoardBurn::loadParams_() {
    SeqTwoAction::loadParams_();
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

}  // namespace uking::ai
