#include "Game/Actor/AI/aiSetPartBind.h"

#include <gsys/gsysModel.h>
#include <prim/seadBitUtil.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SetPartBind::SetPartBind(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SetPartBind::~SetPartBind() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

void SetPartBind::enter_(ksys::act::ai::InlineParamPack* params) {
    setupPartialAnmBones();
    changeChild("行動", params);
}

// NON_MATCHING: codegen only. The actor, model and AS-list pointers and the two bone keys are
// assigned to different registers and stack slots than the original; the calls and the order in
// which the flags are set are identical.
void SetPartBind::setupPartialAnmBones() {
    if (!mActor)
        return;

    gsys::Model* model = mActor->getModel();
    if (!model)
        return;

    ksys::as::ASList* as = mActor->getASList();
    if (!as)
        return;

    const gsys::BoneAccessKey base_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mBaseNodeName_s.cstr()));
    const gsys::BoneAccessKey partial_key =
        sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mPartialNodeName_s.cstr()));
    if (!base_key.isValid())
        return;
    if (!partial_key.isValid())
        return;

    as->resetPartialBindFlags(0);
    as->getSequenceSets()[0].setBindFlag(base_key, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[0].setBindFlag(partial_key, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL,
                                         true);
    as->getSequenceSets()[0].applyBindFlags(false);

    as->resetPartialBindFlags(1);
    as->getSequenceSets()[1].setBindFlag(base_key, nn::g3d::AnimObj::BIND_FLAG_ADD_PARTIAL, true);
    as->getSequenceSets()[1].setBindFlag(partial_key, nn::g3d::AnimObj::BIND_FLAG_NONE, true);
    as->getSequenceSets()[1].applyBindFlags(false);
}

void SetPartBind::calc_() {
    if (getCurrentChild()->isFinished())
        setFinished();
    else if (getCurrentChild()->isFailed())
        setFailed();
}

void SetPartBind::leave_() {
    ksys::act::Actor* actor = mActor;
    if (!actor)
        return;

    if (!actor->getModel())
        return;

    if (!actor->getASList())
        return;

    actor->getASList()->resetSequence(1, 0, true);
    actor->getASList()->applyPartialAnmBoneTargets();
    actor->getASList()->applyBasePartialAnmBoneTargets(true);
}

bool SetPartBind::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SetPartBind::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool SetPartBind::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

void SetPartBind::loadParams_() {
    getStaticParam(&mBaseNodeName_s, "BaseNodeName");
    getStaticParam(&mPartialNodeName_s, "PartialNodeName");
}

}  // namespace uking::ai
