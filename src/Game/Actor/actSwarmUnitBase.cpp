#include "Game/Actor/actSwarmUnitBase.h"

#include <nn/g3d/g3d_ResFile.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/util/util_ResDic.h>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmPlainUnit.h"
#include "Game/Actor/actSwarmUnitBird.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceASList.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/VFR.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelAnimation.h"
#include "gsys/gsysModelResource.h"

namespace uking::act {

namespace {

/// Returns the model of @a res_file whose name is @a name, or null if there is none.
nn::g3d::ResModelData* findModelData(nn::g3d::ResFile* res_file, const char* name) {
    auto* dict = reinterpret_cast<nn::util::ResDic*>(res_file->mModelDictOffset);
    if (!dict)
        return nullptr;

    const s32 index = dict->FindIndex(name);
    if (index == nn::util::ResDic::Npos)
        return nullptr;

    auto* models = reinterpret_cast<nn::g3d::ResModelData*>(res_file->mModels);
    return &models[index];
}

}  // namespace

SwarmUnitBase::SwarmUnitBase() = default;

void SwarmUnitBase::setRotation(const sead::Matrix33f& rotation) {
    for (s32 row = 0; row < 3; ++row) {
        for (s32 col = 0; col < 3; ++col)
            mLocalMtx(row, col) = rotation(row, col);
    }
}

void SwarmUnitBase::setTranslationFromLocal(const sead::Vector3f& pos) {
    mLocalMtx.setTranslation(mActor->getMtx() * pos);
}

void SwarmUnitBase::getLocalPos(sead::Vector3f* pos) const {
    if (!pos)
        return;
    mLocalMtx.getTranslation(*pos);
    pos->mul(static_cast<Swarm*>(mActor)->mInverseMtx);
}

bool SwarmUnitBase::initModel(ksys::act::Actor* actor, sead::Heap* heap) {
    mActor = actor;
    return allocateAndLoadModelResources(heap);
}

void SwarmUnitBase::finalizeModel() {
    for (s32 i = 0; i < mTextureBindings.size(); ++i)
        mTextureBindings[i].finalize();
    mTextureBindings.freeBuffer();

    if (mModel) {
        gsys::Model::destroy(mModel);
        mModel = nullptr;
    }

    for (s32 i = 0; i < mModelResources.size(); ++i)
        mModelResources[i].requestUnload2();
    mModelResources.freeBuffer();
}

void SwarmUnitBase::reset() {
    mFlags.makeAllZero();
    mScale = 1.0f;
    mLocalMtx = sead::Matrix34f::ident;
    mCryTimer = 0.0f;
    mActor->applyStasisFlagsToModel(mModel);
    mActor->attachModel(mModel);
}

void SwarmUnitBase::startFadeIn() {
    if (!isHidden())
        return;
    mFlags.resetBit(1);
    mFlags.resetBit(3);
    mFlags.setBit(2);
    mScale = 0.0f;
}

void SwarmUnitBase::startFadeOut() {
    if (isHidden())
        return;
    mFlags.resetBit(2);
    mFlags.setBit(3);
}

static f32 chaseScale(f32 scale, f32 target) {
    sead::Mathf::chase(&scale, target, ksys::VFR::instance()->getDeltaFrame() * 0.1f);
    return scale;
}

// NON_MATCHING: For both fades the downward chase compares the new and old scales in
// reverse order, with the corresponding reversed branch condition.
void SwarmUnitBase::calc() {
    const auto pos = mLocalMtx.getTranslation();
    mLocalMtx.makeRT(mLocalMtx.getRotation(), pos);
    if (isReleased() || isHidden() || !mModel)
        return;

    if (mFlags.isOnBit(2)) {
        mScale = chaseScale(mScale, 1.0f);
        if (mScale >= 1.0f)
            mFlags.resetBit(2);
    } else if (isShrinking()) {
        mScale = chaseScale(mScale, 0.0f);
        if (mScale <= 0.0f) {
            mFlags.resetBit(2);
            mFlags.resetBit(3);
            mFlags.setBit(1);
            mScale = 0.0f;
        }
    }
}

void SwarmUnitBase::applyVelocity() {
    mVelocity.updateStats();
    for (s32 axis = 0; axis < 3; ++axis)
        mLocalMtx(axis, 3) += mVelocity.mean.e[axis];
}

bool SwarmUnitBase::requestModelDelete() {
    if (mModel) {
        mModel->clearModelAccesssHandle();
        mModel->requestDelete();
        if (mModel->isDrawRequested())
            return false;
    }
    return true;
}

void SwarmUnitBase::release() {
    static_cast<Swarm*>(mActor)->releaseUnit(this);
}

// NON_MATCHING: Saving the frame and preparing the slot-name receiver are scheduled in reverse.
bool SwarmUnitBase::setMaterialAnim(f32 frame, const sead::SafeString& name) {
    auto* animation = mAnimation;
    if (animation->getMaterialAnmSlotName(0) != name ||
        animation->getMaterialAnmSlots()[0].mAnimObj->mFrameCtrl->mFrame != frame) {
        const auto key = animation->searchMaterialAnmKey(gsys::MaterialAnmType::Ftp, name);
        animation->setMaterialAnmByKey(0, key, frame);
        animation->applyMaterialAnm(mModel);
        return true;
    }
    return false;
}

SwarmUnitBase::~SwarmUnitBase() {
    // The body is empty; the null statement keeps the destructor non-trivial so that the complete
    // object destructor stores the vptr.
    ;
}

// NON_MATCHING: the local model/skeleton arrays and the format string occupy different stack
// slots, the dictionary-key string-view construction emits an extra null check, and the compiler
// schedules the retarget lookups and the animation argument setup differently. The lookups test
// the same model entries and store the same skeleton list; the control flow, the calls and the
// values stored are otherwise identical.
bool SwarmUnitBase::createAnimation(sead::Heap* heap, bool flag) {
    if (!mModel)
        return true;

    ksys::res::LoadRequest load_req;
    load_req.mRequester = mActor->getName();

    auto* as_list = mActor->getParam()->getRes().mASList;
    const s32 num_add_res = as_list->getAddReses().size();

    gsys::ModelResource* resources[16];
    resources[0] = mModelResources[0].getGsysModelResource();

    nn::g3d::SkeletonData* skeletons[16] = {};
    s32 num = 1;
    bool has_skeleton = false;

    if (!flag) {
        // Reuse the model resources that were loaded before instead of loading the AddRes models.
        for (s32 i = 1; i < mNumModelResources; ++i) {
            if (gsys::ModelResource* resource = mModelResources[i].getGsysModelResource())
                resources[num++] = resource;
        }
    } else if (num_add_res >= 1) {
        sead::FixedSafeString<64> path;
        for (s32 i = 0; i < num_add_res; ++i) {
            const auto& add_res = as_list->getAddReses()[i];

            const char* anim = add_res.anim.ref().cstr();
            const char* retarget_model = add_res.retarget_model.ref().cstr();
            if (anim[0] == '\0')
                break;

            path.format("Model/%s.bfres", anim);

            ksys::res::Handle::Status status = ksys::res::Handle::Status::LoadSucceeded;
            if (!mModelResources[mNumModelResources].load(path, &load_req, &status))
                return false;

            if (!mModelResources[mNumModelResources].getGsysModelResource())
                return false;

            gsys::ModelResource* resource =
                mModelResources[mNumModelResources].getGsysModelResource();
            resources[num] = resource;

            if (retarget_model[0] != '\0') {
                nn::g3d::ResModelData* model =
                    findModelData(resource->getResFile(), retarget_model);
                if (!model)
                    model = findModelData(resources[0]->getResFile(), retarget_model);
                if (model) {
                    skeletons[num] = model->mSkeleton;
                    has_skeleton = true;
                }
            }

            ++num;
            ++mNumModelResources;
        }
    }

    if (num >= 1) {
        gsys::ModelAnimation::CreateArg arg;
        mActor->getAnimationCreateArg(&arg);
        if (has_skeleton)
            arg.mSkeletons = skeletons;
        mAnimation = mModel->createAnimation(resources, num, arg, heap);
    }

    return true;
}

SwarmPlainUnit::~SwarmPlainUnit() = default;
SwarmUnitBird::~SwarmUnitBird() = default;

}  // namespace uking::act
