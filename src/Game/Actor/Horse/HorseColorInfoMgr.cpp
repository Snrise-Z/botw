#include "Game/Actor/Horse/HorseColorInfoMgr.h"

#include "Game/Event/GameEventSystem.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"
#include "gsys/gsysModel.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(HorseColorInfoMgr)

namespace {

const sead::SafeString sBodyModelPath("Model/Horse_Link.bfres");
const sead::SafeString sManeModelPath("Model/Horse_Link_Mane.bfres");
const sead::SafeString sManeAnimPath("Model/Horse_Link_Mane_Animation.bfres");

}  // namespace

HorseColorInfoMgr::~HorseColorInfoMgr() {
    unloadModels();
}

// NON_MATCHING: the three resource path strings are placed at different addresses than in the
// original, so the base register and the adrp/add immediate used to materialise them differ.
bool HorseColorInfoMgr::loadResources(void*) {
    ksys::res::LoadRequest req;
    req.mRequester = "HorseColorInfoMgr";

    ksys::res::Handle::Status status = ksys::res::Handle::Status::LoadFailed;
    auto* body_res = mBodyRes.load(sBodyModelPath, &req, &status);
    status = ksys::res::Handle::Status::LoadFailed;
    auto* mane_res = mManeRes.load(sManeModelPath, &req, &status);
    status = ksys::res::Handle::Status::LoadFailed;
    auto* mane_anim_res = mManeAnimRes.load(sManeAnimPath, &req, &status);

    if (body_res && mane_res && mane_anim_res && createModels())
        return true;

    if (mBodyRes.requestedLoad())
        mBodyRes.requestUnload();
    if (mManeRes.requestedLoad())
        mManeRes.requestUnload();
    if (mManeAnimRes.requestedLoad())
        mManeAnimRes.requestUnload();

    if (mBodyModel) {
        gsys::Model::destroy(mBodyModel);
        mBodyModel = nullptr;
    }
    if (mManeModel) {
        gsys::Model::destroy(mManeModel);
        mManeModel = nullptr;
    }
    if (mModelHeap) {
        mModelHeap->destroy();
        mModelHeap = nullptr;
    }

    return false;
}

// NON_MATCHING: the fields of the low priority request are materialised in a different order and
// with different store widths, and the SafeString vtable is reached through a different GOT slot;
// the values that are stored are identical. The compiler also lays the two state bodies out in a
// different order than the original (it branches to the loading body instead of falling into it).
void HorseColorInfoMgr::calc() {
    if (mState != State::Loaded) {
        if (mState != State::Loading)
            return;
        if (mTask.getStatus() != ksys::Task::Status::PostFinishCallback)
            return;

        if (mBodyModel && mManeModel) {
            mLoadRetryCount = 0;
            mState = State::Loaded;
            return;
        }

        if (++mLoadRetryCount <= 3) {
            ksys::LowPrioThreadMgr::Request request;
            request.try_submit = false;
            request.lane_id = 1;
            request.flags = 0;
            request.delegate = &mTaskDelegate;
            request.user_data = nullptr;
            request.remove_callback = nullptr;
            request.post_callback = nullptr;
            request.task = &mTask;
            request.mgr = nullptr;
            request.handle = nullptr;
            request.name = "HorseColorInfoMgr";

            request.lane_id = 2;
            request.flags.setBit(request.lane_id);

            ksys::frm::submitLowPriorityRequest(request);
            return;
        }

        mFlags.set(Flag::LoadFailed);
        mState = State::Idle;
        return;
    }

    if (ui::isStableNpcOrHorseGodActor(event::getActiveEventName()))
        return;

    if (mState == State::Idle) {
        mFlags.reset(Flag::DeleteRequested);
        return;
    }
    if (!mFlags.isOn(Flag::DeleteRequested))
        return;

    mFlags.reset(Flag::DeleteRequested);

    if (mBodyModel) {
        gsys::Model::destroy(mBodyModel);
        mBodyModel = nullptr;
    }
    if (mManeModel) {
        gsys::Model::destroy(mManeModel);
        mManeModel = nullptr;
    }
    if (mModelHeap) {
        mModelHeap->destroy();
        mModelHeap = nullptr;
    }
    if (mBodyRes.requestedLoad())
        mBodyRes.requestUnload();
    if (mManeRes.requestedLoad())
        mManeRes.requestUnload();
    if (mManeAnimRes.requestedLoad())
        mManeAnimRes.requestUnload();

    mState = State::Idle;
}

void HorseColorInfoMgr::unloadModels() {
    mFlags.reset(Flag::LoadFailed);
    mLoadRetryCount = 0;
    mTask.removeFromQueue();

    if (mBodyModel) {
        gsys::Model::destroy(mBodyModel);
        mBodyModel = nullptr;
    }
    if (mManeModel) {
        gsys::Model::destroy(mManeModel);
        mManeModel = nullptr;
    }
    if (mModelHeap) {
        mModelHeap->destroy();
        mModelHeap = nullptr;
    }

    if (mBodyRes.requestedLoad())
        mBodyRes.requestUnload();
    if (mManeRes.requestedLoad())
        mManeRes.requestUnload();
    if (mManeAnimRes.requestedLoad())
        mManeAnimRes.requestUnload();

    mState = State::Idle;
}

// NON_MATCHING: the fields of the low priority request are materialised in a different order and
// with different store widths; the values that are stored are identical.
void HorseColorInfoMgr::requestCreateModel() {
    if (mState != State::Idle) {
        if (mFlags.isOn(Flag::DeleteRequested))
            mFlags.reset(Flag::DeleteRequested);
        return;
    }

    mFlags.reset(Flag::LoadFailed);
    mLoadRetryCount = 0;

    ksys::LowPrioThreadMgr::Request request;
    request.try_submit = false;
    request.lane_id = 1;
    request.flags = 0;
    request.delegate = &mTaskDelegate;
    request.user_data = nullptr;
    request.remove_callback = nullptr;
    request.post_callback = nullptr;
    request.task = &mTask;
    request.mgr = nullptr;
    request.handle = nullptr;
    request.name = "HorseColorInfoMgr";

    request.lane_id = 2;
    request.flags.setBit(request.lane_id);

    ksys::frm::submitLowPriorityRequest(request);
    mState = State::Loading;
}

void HorseColorInfoMgr::requestDeleteModel() {
    if (mState == State::Loaded)
        mFlags.set(Flag::DeleteRequested);
}

// NON_MATCHING: the compiler assigns the local create arguments and resource pointers to different
// frame slots, so the pointers passed to Model::createAnimation are loaded from different offsets;
// the calls themselves are identical.
bool HorseColorInfoMgr::createModels() {
    mModelHeap = sead::ExpHeap::tryCreate(0x64000, "HorseColorInfoMgr", ui::getHeap(), 8,
                                          sead::Heap::HeapDirection::cHeapDirection_Reverse, false);
    if (!mModelHeap)
        return false;

    gsys::Model::CreateArg model_arg;
    gsys::ModelAnimation::CreateArg anim_arg;
    model_arg.mNumViews = 2;
    anim_arg.mMaterialAnimNum = 4;

    gsys::ModelResource* res = mBodyRes.getGsysModelResource();
    if (res) {
        mBodyModel =
            gsys::Model::create(res, "HorseColorInfo_Body", model_arg, mModelHeap, nullptr);
        if (mBodyModel)
            mBodyModel->createAnimation(&res, 1, anim_arg, mModelHeap);
    }

    res = mManeRes.getGsysModelResource();
    if (res) {
        mManeModel =
            gsys::Model::create(res, "HorseColorInfo_Mane", model_arg, mModelHeap, nullptr);

        gsys::ModelResource* mane_anim_res = mManeAnimRes.getGsysModelResource();
        if (mane_anim_res && mManeModel)
            mManeModel->createAnimation(&mane_anim_res, 1, anim_arg, mModelHeap);
    }

    mModelHeap->adjust();
    return mBodyModel && mManeModel;
}

}  // namespace uking
