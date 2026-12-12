#include "Game/Framework/frmErrorViewerTask.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglRenderer.h"

namespace ksys::nfp {

void registerCallback1(void* callback);
void registerCallback2(void* callback);

}  // namespace ksys::nfp

namespace uking::frm {

ErrorViewerTask* ErrorViewerTask::sInstance = nullptr;

ErrorViewerTask::Entry::Entry() : mId(0), mValue(0) {}

bool ErrorViewerTask::Entry::isValid() const {
    return mId != 0 || mValue != 0;
}

void ErrorViewerTask::setInstance(ErrorViewerTask* instance) {
    if (sInstance)
        return;

    sInstance = instance;
    instance->mRegisteredAsSingleton = true;
}

// NON_MATCHING: the singleton is unregistered before the member destructors are called
// instead of right before the base destructor
ErrorViewerTask::~ErrorViewerTask() {
    if (mRegisteredAsSingleton)
        sInstance = nullptr;
}

// NON_MATCHING: the local Entry copy is folded into a single 8-byte store and the
// out-of-line default construction of the copy is dropped
void ErrorViewerTask::pushError(Entry entry) {
    auto lock = sead::makeScopedLock(mCS);

    Entry local;
    local.mId = entry.mId;
    local.mValue = entry.mValue;
    mErrorQueue.pushBack(local);
}

ErrorViewerTask::State ErrorViewerTask::getState() {
    auto lock = sead::makeScopedLock(mCS);
    return mState2;
}

void ErrorViewerTask::exit() {
    if (mOwnsBuffer && mBuffer) {
        delete[] mBuffer;
        mBuffer = nullptr;
    }
}

void ErrorViewerTask::registerNfpCallbacks() {
    ksys::nfp::registerCallback1(&_4c0);
    ksys::nfp::registerCallback2(&_4e0);
}

// NON_MATCHING: the layer array element is addressed relative to the array base rather
// than as a constant offset from it
void ErrorViewerTask::pushBackDrawMethods() {
    if (!agl::lyr::Renderer::instance())
        return;

    if (auto* layer = agl::lyr::Renderer::instance()->getLayer(20))
        layer->pushBackDrawMethod(0, &mDrawMethod1);
    if (auto* layer = agl::lyr::Renderer::instance()->getLayer(21))
        layer->pushBackDrawMethod(0, &mDrawMethod2);
}

}  // namespace uking::frm
