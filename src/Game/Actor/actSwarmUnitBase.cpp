#include "Game/Actor/actSwarmUnitBase.h"

#include <nn/g3d/g3d_ResFile.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/util/util_ResDic.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceASList.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelAnimation.h"
#include "gsys/gsysModelResource.h"

namespace uking::act {

namespace {

/// Returns the skeleton of the model named @a name in @a res_file, or null if there is none.
nn::g3d::SkeletonData* findModelSkeleton(nn::g3d::ResFile* res_file, const char* name) {
    if (!res_file)
        return nullptr;

    auto* dict = reinterpret_cast<nn::util::ResDic*>(res_file->mModelDictOffset);
    if (!dict)
        return nullptr;

    const s32 index = dict->FindIndex(name);
    if (index == nn::util::ResDic::Npos)
        return nullptr;

    auto* models = reinterpret_cast<nn::g3d::ResModelData*>(res_file->mModels);
    return models[index].mSkeleton;
}

}  // namespace

SwarmUnitBase::~SwarmUnitBase() {
    // The body is empty; the null statement keeps the destructor non-trivial so that the complete
    // object destructor stores the vptr.
    ;
}

// NON_MATCHING: the local model/skeleton arrays and the format string occupy different stack
// slots, the string-view construction for the dictionary lookup emits an extra null check, and the
// compiler schedules the retarget-string lookups and the animation argument setup differently. The
// control flow, the calls and the values stored are identical.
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
                nn::g3d::SkeletonData* skeleton =
                    findModelSkeleton(resource->getResFile(), retarget_model);
                if (!skeleton)
                    skeleton = findModelSkeleton(resources[0]->getResFile(), retarget_model);
                if (skeleton) {
                    skeletons[num] = skeleton;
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

}  // namespace uking::act
