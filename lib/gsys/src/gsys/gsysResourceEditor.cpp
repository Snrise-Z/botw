#include <gsys/gsysResourceEditor.h>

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

SEAD_SINGLETON_DISPOSER_IMPL(ResourceEditor)

}  // namespace gsys
