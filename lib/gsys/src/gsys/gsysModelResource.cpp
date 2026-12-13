#include "gsys/gsysModelResource.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>

namespace gsys {

ModelResource::CreateArg::CreateArg(void* res) : mRes(res), mShaderArchives() {
    mShaderArchives.setBuffer(0x100, mShaderArchiveBuffer);
    mBindTexture = true;
    mCreateShapeInfo = true;
    mCreateMaterialInfo = false;
    mCreateTextureInfo = false;
    mTextureType = -1;
    mCallback = nullptr;
}

void ModelResource::CreateArg::pushBack(ModelShaderArchive* shader) {
    mShaderArchives.pushBack(shader);
}

// The member's destructor is elided by the optimiser, so it is called explicitly to keep the
// virtual pointer update the original destructor performs.
ModelResource::NameNode::~NameNode() {
    mName.~SafeStringBase();
}

ModelResourceMgr::~ModelResourceMgr() = default;

SEAD_SINGLETON_DISPOSER_IMPL(ModelResourceMgr)

}  // namespace gsys
