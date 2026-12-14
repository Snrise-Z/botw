#include <gsys/gsysResourceEditor.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelMgr.h>
#include <gsys/gsysModelScene.h>
#include <gsys/gsysORUtil.h>

#include <detail/aglPrivateResource.h>

namespace gsys {

ResourceEditor::CreateArg::CreateArg()
    : mNumSkinningVtxDefine("GSYS_NUM_SKINNING_VTX"),
      mRelationsFilePath(
          "-rel %AGL_ROOT%/../gsys/resources/raw/shader/model/gsys_uber/relations.txt") {}

ResourceEditor::ResourceEditor()
    : mCurrentModelScene(nullptr), mModelName(), mModelNameValid(false), mModelIndex(0),
      mCallback(nullptr), mModelIter(nullptr), mCS(), mModelResource(nullptr), mModel(nullptr) {
    mOffText = "0:off";
    mOnText = "1:on";
}

ResourceEditor::~ResourceEditor() = default;

void ResourceEditor::cleanup() {
    mCurrentModelScene = nullptr;
}

void ResourceEditor::setCurrentModelScene(ModelScene* scene, bool flag) {
    if (mCurrentModelScene != scene)
        mCurrentModelScene = scene;
}

void ResourceEditor::createEditor(const CreateArg& arg) {
    sead::Heap* heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    if (ModelMgr::instance()->getModelSceneNum() != 0)
        setCurrentModelScene(ModelMgr::instance()->getModelScene(0), false);
    else
        cleanup();

    mModelNameValid = false;
    ORUtil::setNodeMeta(this, ORUtil::Category::Editor, heap);
}

// NON_MATCHING: the compiler allocates the model resource, debug heap and animation pointers to
// different callee-saved registers, spills the address-taken resource pointer to a larger stack
// frame and canonicalises the animation key validity test from a complemented low-half check to an
// equivalent compare against 0xffff; the control flow and every call are identical.
void ResourceEditor::calc(bool flag) {
    if (mModelResource) {
        sead::Heap* heap = agl::detail::PrivateResource::instance()->getDebugHeap();

        Model::CreateArg model_arg;
        model_arg.mNumViews = 8;
        mModel = Model::create(mModelResource, "バイナリチェックモデル", model_arg, heap, nullptr);

        ModelAnimation::CreateArg anim_arg;
        anim_arg.mMaterialAnimNum = 0xc;
        ModelResource* resource = mModelResource;
        mModel->createAnimation(&resource, 1, anim_arg, heap);

        ModelAnimation* anim = mModel->getAnimation();
        if (anim->getSkeletalAnmNum() > 0) {
            anim->setSkeletalAnmByKey(
                0, AnimationAccessKey<SkeletalAnmType>(SkeletalAnmType::Default), nullptr);
        }

        s32 index = 0;
        if (anim->getMaterialAnmNum(MaterialAnmType::Fts) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Fts), 0.0f);
        if (anim->getMaterialAnmNum(MaterialAnmType::Fcl) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Fcl), 0.0f);
        if (anim->getMaterialAnmNum(MaterialAnmType::Fsp) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Fsp), 0.0f);
        if (anim->getMaterialAnmNum(MaterialAnmType::Ftp) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Ftp), 0.0f);
        if (anim->getMaterialAnmNum(MaterialAnmType::Fvb) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Fvb), 0.0f);
        if (anim->getMaterialAnmNum(MaterialAnmType::Fvm) > 0)
            anim->setMaterialAnmByKey(
                index++, AnimationAccessKey<MaterialAnmType>(MaterialAnmType::Fvm), 0.0f);

        if (mCurrentModelScene)
            mModel->bind(mCurrentModelScene);

        mModelResource = nullptr;
    }

    Model* model = mModel;
    if (model != nullptr && model->getScene() != nullptr) {
        ModelAnimation* anim = model->getAnimation();

        sead::Buffer<SkeletalAnmSlot>& skeletal_slots = anim->getSkeletalAnmSlots();
        for (s32 i = 0; i < skeletal_slots.size(); ++i) {
            SkeletalAnmSlot& slot = skeletal_slots[i];
            if (slot.mKey.isValid())
                slot.mAnimObj.mFrameCtrl->calc(1.0f);
        }

        sead::Buffer<MaterialAnmSlot>& material_slots = anim->getMaterialAnmSlots();
        for (s32 i = 0; i < material_slots.size(); ++i) {
            MaterialAnmSlot& slot = material_slots[i];
            if (slot.mKey.isValid())
                anim->setMaterialAnmFrame(i, slot.mAnimObj->mFrameCtrl->mFrame + 1.0f);
        }

        model->requestUpdate(3);
        if (flag)
            model->requestDraw();
    }
}

void ResourceEditor::draw(agl::DrawContext*, const sead::FrameBuffer&, const sead::Viewport&, bool,
                          bool) {}

void ResourceEditor::destroyEditor() {}

void ResourceEditor::setCallback(IResourceEditorCallback* callback) {
    mCallback = callback;
}

SEAD_SINGLETON_DISPOSER_IMPL(ResourceEditor)

}  // namespace gsys
