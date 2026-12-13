#include "KingSystem/Sound/Actor/Action/actionSoundProxyRootAction.h"

#include <aal/Shape.h>
#include <heap/seadExpHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Sound/sndSoundProxy.h"

namespace ksys::snd {

SoundProxyRootAction::SoundProxyRootAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SoundProxyRootAction::~SoundProxyRootAction() {
    if (mProxy) {
        aal::Shape* shape = mProxy->getShape();
        if (shape) {
            mProxy->stopAllEvents();
            mProxy->setShape(nullptr);
            shape->destroy();
        }
    }

    if (mHeap) {
        mHeap->destroy();
        mHeap = nullptr;
    }

    if (mHandle) {
        delete mHandle;
        mHandle = nullptr;
    }
}

bool SoundProxyRootAction::init_(sead::Heap* heap) {
    mActive = false;

    ksys::act::Actor* actor = mActor;
    if (!actor)
        return false;

    mHeap = sead::ExpHeap::create(0x2d0, "SoundProxyRootAction", heap, 8,
                                  sead::ExpHeap::cHeapDirection_Forward, false);
    if (!mHeap)
        return false;

    SoundProxy* proxy = sead::DynamicCast<SoundProxy>(actor);
    mProxy = proxy;
    if (!proxy)
        return false;

    mHandle = new (heap) xlink2::HandleSLink;
    return true;
}

void SoundProxyRootAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mActor) {
        map::Object* map_object = mActor->getMapObject();
        mProxy->setMapObject(map_object);
    }

    update_();

    if (mProxy && mHandle) {
        xlink2::Event* event = mHandle->getEvent();
        if (!event || event->getCreateId() != u32(mHandle->getCreateId()))
            mProxy->emitSLink("Wait", mHandle);
    }

    mActive = true;
}

void SoundProxyRootAction::leave_() {
    mActive = false;

    if (mHandle && mProxy)
        mProxy->stopSLink(mHandle, -1);

    if (!mProxy)
        return;

    aal::Shape* shape = mProxy->getShape();
    if (shape) {
        mProxy->stopAllEvents();
        mProxy->setShape(nullptr);
        shape->destroy();
    }

    if (mProxy)
        mProxy->clearMapObject();
}

void SoundProxyRootAction::loadParams_() {}

void SoundProxyRootAction::calc_() {
    if (!mActive)
        return;

    update_();

    if (mProxy && mHandle) {
        xlink2::Event* event = mHandle->getEvent();
        if (!event || event->getCreateId() != u32(mHandle->getCreateId()))
            mProxy->emitSLink("Wait", mHandle);
    }
}

}  // namespace ksys::snd
