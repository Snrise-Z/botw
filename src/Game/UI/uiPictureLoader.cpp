#include "Game/UI/uiPictureLoader.h"

#include <filedevice/seadFileDeviceMgr.h>
#include <prim/seadDelegate.h>

#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiLowPrioThreadMgr.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiPictureResource.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/Task.h"

// The picture loader is used as a task post-run callback; instantiate the delegate so the
// out-of-line copy is emitted even though no decompiled caller uses it yet.
template class sead::Delegate2<uking::ui::PictureLoader, ksys::TaskPostRunResult*,
                               const ksys::TaskPostRunContext&>;

namespace uking::ui {

namespace {

/// The request pool entry type: 0 is a free/reusable slot, 6 is a queued request.
constexpr u32 cRequestTypeFree = 0;
constexpr u32 cRequestTypeQueued = 6;

}  // namespace

PictureLoader::LoadArg::LoadArg() = default;

PictureLoader::LoadArg::~LoadArg() {
    mPath.clear();
    mName.clear();
    mSuffix = sead::SafeString();
    mDecodeParam = 8;
    mTextureSlot = 0;
    mSlotAssigned = 0;
    mRetryLimit = 100;
}

// NON_MATCHING: register allocation and instruction scheduling only; the same members are
// initialised and the same delegates are bound.
PictureLoader::PictureLoader() {
    mTaskDelegate.bind(this, &PictureLoader::stepLoadState);
    mPostRunCallback.bind(this, &PictureLoader::processRequestQueue);
    mRemoveCallback.bind(this, &PictureLoader::onTaskRemoved);
}

PictureLoader::~PictureLoader() {
    mCriticalSection.lock();
    auto* handle = mData.mTaskHandle;
    mCriticalSection.unlock();

    if (handle && handle->hasTask())
        handle->removeTaskFromQueue();

    if (mHandle) {
        mHandle->requestUnload();
        ksys::util::safeDelete(mHandle);
    }
}

void PictureLoader::initPane(sead::Heap* heap, eui::LayoutEx* layout,
                             const sead::SafeString& name) {
    if (!layout)
        return;

    const char* name_str = name.cstr();
    nn::ui2d::Pane* pane = layout->GetPane()->FindPaneByName(name_str, true);
    if (!pane)
        return;

    nn::ui2d::Material* material = pane->GetMaterial();

    mHandle = new (heap) ksys::res::Handle;
    mMaterial = material;

    if (material)
        eui::SetTextureInfoFromTexMap(&mTextureInfo, *materialTexMap(material));
}

void PictureLoader::initAnimator(eui::LayoutEx* layout, const sead::SafeString& name) {
    mAnimator = layout->tryCreateAnimatorAuto(name.cstr(), false);
}

void PictureLoader::update() {
    if (mApplied || mData.mQueue.size() != 0)
        return;
    if (mData.mState != State::Loaded)
        return;

    nn::ui2d::TextureInfo* texture = getLoadedResourceData();
    if (!texture)
        return;

    if (mMaterial)
        materialTexMap(mMaterial)->mTexture = texture;
    if (mAnimator)
        mAnimator->PlayAuto(1.0f);

    mApplied = true;
}

bool PictureLoader::isLoaded() const {
    if (mData.mQueue.size() != 0)
        return false;
    return mData.mState == State::Loaded;
}

bool PictureLoader::isReleased() const {
    if (mData.mQueue.size() != 0)
        return false;
    return mData.mState == State::Released;
}

nn::ui2d::TextureInfo* PictureLoader::getLoadedResourceData() {
    if (!mHandle)
        return nullptr;
    if (!mHandle->hasParsedResource())
        return nullptr;

    auto* res = mHandle->getResource();
    if (!res)
        return nullptr;

    const sead::RuntimeTypeInfo::Interface* type_info = PictureResource::getRuntimeTypeInfoStatic();
    if (!res->checkDerivedRuntimeTypeInfo(type_info))
        return nullptr;

    auto* picture = static_cast<PictureResource*>(res);

    mCriticalSection.lock();
    nn::ui2d::TextureInfo* texture = mData.mActiveArg.mTextureSlot != 0 ?
                                         picture->getTextureSlot1() :
                                         picture->getTextureSlot0();
    mCriticalSection.unlock();

    return texture;
}

void PictureLoader::onTaskRemoved(const ksys::TaskRemoveCallbackContext&) {
    mCriticalSection.lock();

    if (mData.mTaskHandle) {
        auto* handle = mData.mTaskHandle;
        mData.mTaskHandle = nullptr;
        mCriticalSection.unlock();
        handle->finalize();
        return;
    }

    mCriticalSection.unlock();
}

// NON_MATCHING: the compiler unrolls the request-pool scan differently (a different pairing of
// the two type checks) and allocates registers differently. The scan only needs to know whether a
// free entry or a pending request exists, so the behaviour is identical.
void PictureLoader::requestLoad(const LoadArg& arg) {
    if (!mHandle)
        return;

    mCriticalSection.lock();

    Request* pending_request = nullptr;
    Request* free_slot = nullptr;
    const s32 size = mData.mQueue.size();
    for (s32 i = 0; i < size; i++) {
        Request* node = mData.mQueue[i];
        if (node->mType == cRequestTypeFree)
            free_slot = node;
        else if (node->mType == cRequestTypeQueued)
            pending_request = node;
    }

    if (!free_slot && size < mData.mQueue.capacity()) {
        Request* node = mData.mFreeList;
        if (node)
            mData.mFreeList = node->mNext;
        node->mType = cRequestTypeFree;
        mData.mQueue.pushBack(node);
        free_slot = node;
    }

    if (free_slot) {
        mData.mRequestArg.mPath = arg.mPath;
        mData.mRequestArg.mName = arg.mName;
        mData.mRequestArg.mSuffix = arg.mSuffix;
        mData.mRequestArg.mDecodeParam = arg.mDecodeParam;
        mData.mRequestArg.mTextureSlot = arg.mTextureSlot;
        mData.mRequestArg.mRetryLimit = arg.mRetryLimit;
        mData.mRequestArg.mSlotAssigned = 1;
    }

    const s32 state = static_cast<s32>(mData.mState);
    if (state >= 0 && !pending_request && state < static_cast<s32>(State::ReleaseWaitStart)) {
        if (mData.mQueue.size() < mData.mQueue.capacity()) {
            Request* node = mData.mFreeList;
            mData.mFreeList = node->mNext;
            node->mType = cRequestTypeFree;
            mData.mQueue.insert(0, node);
            node->mType = cRequestTypeQueued;
        }

        if (mMaterial)
            materialTexMap(mMaterial)->mTexture = &mTextureInfo;
        if (mAnimator)
            mAnimator->Stop(0.0f);
        mApplied = false;
    }

    if (!mData.mTaskHandle) {
        LowPrioThreadMgr::Request request;
        request.delegate = &mTaskDelegate;
        request.user_data = nullptr;
        request.remove_callback = &mRemoveCallback;
        request.post_callback = &mPostRunCallback;
        request.handle = mData.mTaskHandle;
        request.task = nullptr;
        mData.mTaskHandle = LowPrioThreadMgr::instance()->submitRequest(request);
    }

    mCriticalSection.unlock();
}

// NON_MATCHING: the compiler emits the request-pool scan, the queue removal and the state range
// test with a different loop shape and register allocation. The original keeps a one-iteration copy
// loop for the removal and an unsigned range test for the state, while this build uses a straight-
// line indexed load/store and a plain comparison. Every request-pool field update, queue edit and
// state transition is identical.
void PictureLoader::requestUnload() {
    if (!mHandle)
        return;

    mCriticalSection.lock();

    Request* pending_request = nullptr;
    Request* free_slot = nullptr;
    const s32 size = mData.mQueue.size();
    for (s32 i = 0; i < size; i++) {
        Request* node = mData.mQueue[i];
        if (node->mType == cRequestTypeFree)
            free_slot = node;
        else if (node->mType == cRequestTypeQueued)
            pending_request = node;
    }

    if (free_slot) {
        mData.mRequestArg.mPath.clear();
        mData.mRequestArg.mName.clear();
        mData.mRequestArg.mSuffix = sead::SafeString();
        mData.mRequestArg.mDecodeParam = 8;
        mData.mRequestArg.mTextureSlot = 0;
        mData.mRequestArg.mSlotAssigned = 0;
        mData.mRequestArg.mRetryLimit = 100;

        const s32 index = mData.mQueue.indexOf(free_slot);
        if (index < mData.mQueue.size()) {
            Request* node = mData.mQueue(index);
            node->mNext = mData.mFreeList;
            mData.mFreeList = node;
        }
        mData.mQueue.erase(index, 1);
    }

    if (mData.mState < State::ReleaseWaitStart) {
        if (!pending_request) {
            if (mData.mQueue.size() < mData.mQueue.capacity()) {
                Request* node = mData.mFreeList;
                mData.mFreeList = node->mNext;
                node->mType = cRequestTypeFree;
                mData.mQueue.insert(0, node);
                node->mType = cRequestTypeQueued;
            }

            if (mMaterial)
                materialTexMap(mMaterial)->mTexture = &mTextureInfo;
            if (mAnimator)
                mAnimator->Stop(0.0f);
            mApplied = false;
        }

        if (!mData.mTaskHandle) {
            LowPrioThreadMgr::Request request;
            request.delegate = &mTaskDelegate;
            request.user_data = nullptr;
            request.remove_callback = &mRemoveCallback;
            request.post_callback = &mPostRunCallback;
            request.handle = mData.mTaskHandle;
            request.task = nullptr;
            mData.mTaskHandle = LowPrioThreadMgr::instance()->submitRequest(request);
        }
    }

    mCriticalSection.unlock();
}

void PictureLoader::release() {
    mCriticalSection.lock();

    s32 i = 0;
    while (i < mData.mQueue.size()) {
        Request* node = mData.mQueue(i);
        node->mNext = mData.mFreeList;
        mData.mFreeList = node;
        i++;
    }
    mData.mQueue.clear();

    auto* handle = mData.mTaskHandle;
    mData.mState = State::Released;
    mCriticalSection.unlock();

    if (handle && handle->hasTask())
        handle->removeTaskFromQueue();

    if (mMaterial)
        materialTexMap(mMaterial)->mTexture = &mTextureInfo;
    if (mAnimator)
        mAnimator->Stop(0.0f);

    mApplied = false;

    if (!mHandle)
        return;

    auto* res = mHandle->getResource();
    if (res) {
        const sead::RuntimeTypeInfo::Interface* type_info =
            PictureResource::getRuntimeTypeInfoStatic();
        if (res->checkDerivedRuntimeTypeInfo(type_info))
            static_cast<PictureResource*>(res)->clearTextureRefs();
    }

    mHandle->requestUnload();
}

// NON_MATCHING: basic block layout and register allocation differ only; the queue processing, the
// texture teardown and the resubmit/finalize decisions are identical.
void PictureLoader::processRequestQueue(ksys::TaskPostRunResult* result,
                                        const ksys::TaskPostRunContext& ctx) {
    mCriticalSection.lock();

    auto* handle = mData.mTaskHandle;
    bool finalize_handle = false;

    if (ctx.mCancelled) {
        if (handle) {
            mData.mTaskHandle = nullptr;
            finalize_handle = true;
        }
    } else {
        if (mData.mQueue.size() > 0) {
            Request* node = mData.mQueue.front();
            if (node) {
                if (node->mType == cRequestTypeQueued) {
                    s32 state = static_cast<s32>(mData.mState);
                    if (state > static_cast<s32>(State::UnloadWaiting)) {
                        Request* first = mData.mQueue.front();
                        first->mNext = mData.mFreeList;
                        mData.mFreeList = first;
                        mData.mQueue.erase(0, 1);
                    }
                    if (state == static_cast<s32>(State::Loaded) ||
                        state == static_cast<s32>(State::Parsing)) {
                        mData.mState = State::ReleaseWaitStart;
                        if (mData.mQueue.size() > 0) {
                            Request* first = mData.mQueue.front();
                            first->mNext = mData.mFreeList;
                            mData.mFreeList = first;
                        }
                        mData.mQueue.erase(0, 1);
                    }
                } else if (node->mType == cRequestTypeFree &&
                           static_cast<s32>(mData.mState) >
                               static_cast<s32>(State::UnloadWaiting)) {
                    mData.mState = State::Idle;

                    mData.mActiveArg.mPath = mData.mRequestArg.mPath;
                    mData.mActiveArg.mName = mData.mRequestArg.mName;
                    mData.mActiveArg.mSuffix = mData.mRequestArg.mSuffix;
                    mData.mActiveArg.mDecodeParam = mData.mRequestArg.mDecodeParam;
                    mData.mActiveArg.mRetryLimit = mData.mRequestArg.mRetryLimit;
                    mData.mActiveArg.mTextureSlot = mData.mRequestArg.mTextureSlot;
                    mData.mActiveArg.mSlotAssigned = 1;

                    if (mData.mQueue.size() > 0) {
                        Request* first = mData.mQueue.front();
                        first->mNext = mData.mFreeList;
                        mData.mFreeList = first;
                    }
                    mData.mQueue.erase(0, 1);

                    mData.mRequestArg.mPath.clear();
                    mData.mRequestArg.mName.clear();
                    mData.mRequestArg.mSuffix = sead::SafeString();
                    mData.mRequestArg.mDecodeParam = 8;
                    mData.mRequestArg.mTextureSlot = 0;
                    mData.mRequestArg.mSlotAssigned = 0;
                    mData.mRequestArg.mRetryLimit = 100;
                }
            }
        }

        const s32 state = static_cast<s32>(mData.mState);
        const bool done = mData.mQueue.size() == 0 && state < 0xe &&
                          (state == static_cast<s32>(State::Loaded) ||
                           state == static_cast<s32>(State::ReleaseFinishing) ||
                           state == static_cast<s32>(State::Released));
        if (done) {
            if (mData.mTaskHandle) {
                mData.mTaskHandle = nullptr;
                finalize_handle = true;
            }
        } else if (mData.mTaskHandle) {
            LowPrioThreadMgr::Request request;
            request.delegate = &mTaskDelegate;
            request.user_data = nullptr;
            request.remove_callback = &mRemoveCallback;
            request.post_callback = &mPostRunCallback;
            request.handle = mData.mTaskHandle;
            request.task = static_cast<ksys::ManagedTask*>(ctx.mTask);
            mData.mTaskHandle = LowPrioThreadMgr::instance()->submitRequest(request);
            result->setResult(true);
        }

        if (mData.mState == State::ReleaseFinishing) {
            mData.mActiveArg.mPath.clear();
            mData.mActiveArg.mName.clear();
            mData.mActiveArg.mSuffix = sead::SafeString();
            mData.mActiveArg.mDecodeParam = 8;
            mData.mActiveArg.mTextureSlot = 0;
            mData.mActiveArg.mSlotAssigned = 0;
            mData.mActiveArg.mRetryLimit = 100;
            mData.mState = State::Released;
        }
    }

    mCriticalSection.unlock();

    if (handle && finalize_handle)
        handle->finalize();
}

// NON_MATCHING: the state comparisons and basic blocks are emitted in a different order and with
// different register allocation only; every state transition and every LoadRequest field is
// identical.
bool PictureLoader::stepLoadState(void*) {
    LoadArg arg;

    mCriticalSection.lock();
    const State state = mData.mState;
    arg.mPath = mData.mActiveArg.mPath;
    arg.mName = mData.mActiveArg.mName;
    arg.mSuffix = mData.mActiveArg.mSuffix;
    arg.mDecodeParam = mData.mActiveArg.mDecodeParam;
    arg.mTextureSlot = mData.mActiveArg.mTextureSlot;
    arg.mRetryLimit = mData.mActiveArg.mRetryLimit;
    mCriticalSection.unlock();

    State next = state;

    if (state == State::Decoding) {
        if (mHandle->hasParsedResource()) {
            auto* res = static_cast<PictureResource*>(mHandle->getResource());
            const sead::RuntimeTypeInfo::Interface* type_info =
                PictureResource::getRuntimeTypeInfoStatic();
            if (res && res->checkDerivedRuntimeTypeInfo(type_info)) {
                if (arg.mTextureSlot == 0) {
                    if (res->hasTextureSlot0() || res->decodeJpegToTexture(arg.mDecodeParam))
                        next = State::Decoded;
                } else {
                    if (res->hasTextureSlot1() || res->decodeJpegToTextureSlot1(arg.mDecodeParam))
                        next = State::Decoded;
                }
            }
        }

        if (next != State::Decoded) {
            if (++mRetryCount < arg.mRetryLimit) {
                next = State::Parsing;
            } else {
                mHandle->requestUnload();
                next = State::UnloadWaiting;
            }
        }
    } else if (state == State::Loading) {
        if (!mHandle->hasParsedResource())
            next = State::Loading;
        else if (mHandle->isSuccess())
            next = State::Parsing;
        else
            next = State::UnloadWaiting;

        if (mHandle->isReadyOrNeedsParse())
            mHandle->parseResource(nullptr);
    } else if (state == State::Idle) {
        if (!SaveSystem::instance()->isIdle_0()) {
            next = State::Idle;
        } else {
            ksys::res::LoadRequest request;
            request.mRequester = arg.mSuffix;
            request.mDeferUnload = false;
            request.mEntryFactory = Manager::instance()->mPictureEntryFactory;
            request.mAocFileDevice = sead::FileDeviceMgr::instance()->findDevice(arg.mPath.cstr());

            mHandle->requestLoad(arg.mName, &request, nullptr);
            mRetryCount = 0;
            next = State::Loading;
        }
    } else {
        State helper = state == State::Parsing ? State::Decoding : state;
        helper = state == State::Decoded ? State::Loaded : helper;

        if (state == State::ReleaseWait) {
            if (Manager::instance()->mGameTime - static_cast<u32>(mTimestamp) >= 2)
                next = State::ReleaseStart;
            else
                next = helper;
        } else if (state == State::ReleaseWaitStart) {
            mTimestamp = static_cast<s32>(Manager::instance()->mGameTime);
            next = State::ReleaseWait;
        } else {
            next = state == State::ReleaseStart ? State::Releasing : helper;

            if (state == State::UnloadWaiting) {
                if (!mHandle->requestedLoad())
                    next = State::ReleaseFinishing;
            } else if (state == State::Unloading) {
                if (mHandle->requestedLoad() && mHandle->hasParsedResource())
                    mHandle->requestUnload();
                next = State::UnloadWaiting;
            } else if (state == State::Releasing) {
                if (!mHandle->hasParsedResource()) {
                    next = State::Unloading;
                } else {
                    auto* res = static_cast<PictureResource*>(mHandle->getResource());
                    const sead::RuntimeTypeInfo::Interface* type_info =
                        PictureResource::getRuntimeTypeInfoStatic();
                    if (res && res->checkDerivedRuntimeTypeInfo(type_info)) {
                        if (arg.mTextureSlot == 0) {
                            if (res->hasTextureSlot0())
                                res->releaseTextureSlot0();
                        } else if (res->hasTextureSlot1()) {
                            res->releaseTextureSlot1();
                        }
                    }
                    next = State::Unloading;
                }
            }
        }
    }

    mCriticalSection.lock();
    mData.mState = next;
    mCriticalSection.unlock();

    return true;
}

}  // namespace uking::ui
