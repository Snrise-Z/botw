#include "Game/Actor/AI/behaviorOnChangeXLinkCreateAtTarget.h"

#include <math/seadMatrix.h>
#include <resource/seadResource.h>
#include "Game/AutoPlacement/MapStaticLoadMgr.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

OnChangeXLinkCreateAtTarget::OnChangeXLinkCreateAtTarget(const InitArg& arg)
    : OnChangeXLinkCreate(arg), mTargetPos(sead::Vector3f::zero) {}

OnChangeXLinkCreateAtTarget::~OnChangeXLinkCreateAtTarget() {
    // Explicitly destroy the string member; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mTargetUniqueName.~SafeStringBase();
}

bool OnChangeXLinkCreateAtTarget::init_(sead::Heap* heap) {
    if (!OnChangeXLinkCreate::init_(heap))
        return false;

    getVolcanoEruptionTargetPosFromMainFieldMubin();
    return true;
}

void OnChangeXLinkCreateAtTarget::enter() {
    OnChangeXLinkCreate::enter();
}

void OnChangeXLinkCreateAtTarget::calc() {
    OnChangeXLinkCreate::calc();
}

void OnChangeXLinkCreateAtTarget::leave() {
    OnChangeXLinkCreate::leave();
}

void OnChangeXLinkCreateAtTarget::emitXLink() {
    eft::Effect effect;
    ksys::xlink::xlinkSearchAndEmit(mActor, mKey.cstr(), ksys::xlink::SearchType::Both, &effect);
    effect.setMtx(sead::Matrix34f::ident);
    effect.setPos(mTargetPos);
}

void OnChangeXLinkCreateAtTarget::loadParams() {
    OnChangeXLinkCreate::loadParams();
    getString(&mTargetUniqueName, "TargetUniqueName");
}

// NON_MATCHING: the compiler computes the boolean return value before storing the horizontal
// components of the position instead of after; the copied values and the behaviour are identical.
bool OnChangeXLinkCreateAtTarget::getVolcanoEruptionTargetPosFromMainFieldMubin() {
    ksys::res::Handle* handle = uking::MapStaticLoadMgr::getMapStaticMubin("MainField");
    if (!handle || !handle->requestedLoad() || !handle->isSuccess())
        return false;

    sead::DirectResource* resource = handle->getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return false;

    al::ByamlIter iter(resource->getRawData());
    if (!iter.isValid())
        return false;

    al::ByamlIter target_pos_marker;
    iter.tryGetIterByKey(&target_pos_marker, "TargetPosMarker");
    if (!target_pos_marker.isValid())
        return false;

    const s32 size = target_pos_marker.getSize();

    al::ByamlIter entry;
    const char* unique_name = nullptr;
    sead::Vector3f translate = sead::Vector3f::zero;
    const sead::SafeString field_name("VolcanoEruptionField");

    for (s32 i = 0; i < size; ++i) {
        target_pos_marker.tryGetIterByIndex(&entry, i);
        if (!entry.isValid())
            continue;

        if (!entry.tryGetStringByKey(&unique_name, "UniqueName"))
            continue;

        if (field_name == unique_name) {
            if (al::tryGetByamlV3f(&translate, entry, "Translate")) {
                mTargetPos.set(translate);
                return true;
            }
        }
    }

    return false;
}

}  // namespace uking::behavior
