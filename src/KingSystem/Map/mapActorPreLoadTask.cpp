#include "KingSystem/Map/mapActorPreLoadTask.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace ksys::map {

// NON_MATCHING: the singleton instance address is not hoisted, so ActorParamMgr::instance()
// is re-materialized at every use site. Behaviour is identical.
bool ActorPreLoadTask::run() {
    switch (mState) {
    case State::LoadingActorPack:
        if (!mPackHandle.isReadyOrNeedsParse())
            break;

        mPackHandle.parseResource(nullptr);
        {
            bool allocated_new = false;
            mParam = act::ActorParamMgr::instance()->loadParamAsync(
                mActorName.cstr(), &mPackHandle, &allocated_new, &mLoadContext, 1);

            if (mParam == nullptr) {
                mState = State::Finished;
                mPackHandle.requestUnload();
                mLoaded = false;
                mNeedsUpdate = false;
                return true;
            }

            mState = allocated_new ? State::WaitingForActorLink : State::WaitingForSharedActorParam;
        }
        break;

    case State::WaitingForActorLink:
        if (!act::ActorParamMgr::instance()->finishLoadingActorLink(mParam, &mLoadContext))
            break;

        if (mParam->isDummy()) {
            mParam->mIsLoading = false;
            mParam->setEventSignal();

            if (mParam != nullptr) {
                act::BaseProcMgr::instance()->requestUnloadActorParam(mParam);
                mParam = nullptr;
            }

            mPackHandle.requestUnload();
            mLoaded = false;
            mState = State::Finished;
            mNeedsUpdate = false;
            return true;
        }

        act::ActorParamMgr::instance()->loadParamAsyncStep2(mParam, &mPackHandle, &mLoadContext, 1);
        mState = State::WaitingForActorParamStep2;
        break;

    case State::WaitingForActorParamStep2:
        if (!act::ActorParamMgr::instance()->finishLoadingStep2(mParam, &mLoadContext))
            break;

        act::ActorParamMgr::instance()->loadExtraResAsync(mParam, &mPackHandle, &mLoadContext, 1);
        mState = State::WaitingForActorParamExtraRes;
        break;

    case State::WaitingForActorParamExtraRes:
        if (!act::ActorParamMgr::instance()->finishLoadingExtraRes(mParam, &mLoadContext))
            break;
        if (loadModelResources())
            break;

        mNeedsUpdate = false;
        return true;

    case State::WaitingForSharedActorParam:
        if (!mParam->isSignalSet())
            break;
        if (loadModelResources())
            break;

        mNeedsUpdate = false;
        return true;

    case State::LoadingModelResources: {
        for (u32 i = 0; i < mNumExtraRes; ++i) {
            const u32 bit = 1u << i;
            if (mExtraResFlags & bit)
                continue;

            u32 idx = i;
            if (idx >= 32)
                idx = 0;

            res::Handle& handle = mExtraResHandles[idx];
            if (!handle.isReadyOrNeedsParse()) {
                mNeedsUpdate = true;
                return true;
            }

            handle.parseResource(nullptr);
            if (handle.checkLoadStatus())
                handle.requestUnload();

            mExtraResFlags |= bit;
        }

        mPackHandle.requestUnload();
        mLoaded = false;

        if (mParam != nullptr && mParam->isDummy()) {
            act::BaseProcMgr::instance()->requestUnloadActorParam(mParam);
            mParam = nullptr;
        }

        mState = State::Finished;
        mNeedsUpdate = false;
        return true;
    }

    default:
        return true;
    }

    mNeedsUpdate = true;
    return true;
}

}  // namespace ksys::map
