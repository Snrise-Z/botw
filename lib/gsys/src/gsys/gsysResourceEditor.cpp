#include <gsys/gsysResourceEditor.h>

namespace gsys {

ResourceEditor::CreateArg::CreateArg()
    : mNumSkinningVtxDefine("GSYS_NUM_SKINNING_VTX"),
      mRelationsFilePath(
          "-rel %AGL_ROOT%/../gsys/resources/raw/shader/model/gsys_uber/relations.txt") {}

SEAD_SINGLETON_DISPOSER_IMPL(ResourceEditor)

}  // namespace gsys
