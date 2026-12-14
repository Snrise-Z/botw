#include "gsys/gsysModelMgr.h"

namespace gsys {

// NON_MATCHING: only createInstance is affected; this compiler folds the model-node list's offset
// and the adjacent view count into one unaligned 8-byte store instead of the original's aligned
// 8-byte store followed by a 4-byte store, and it orders the embedded node's zero-initialisation
// and vptr store differently. Every field, its offset and its value is identical.
SEAD_SINGLETON_DISPOSER_IMPL(ModelMgr)

ModelMgr::ModelMgr() {
    mModelNodes.initOffset(8);
    mModelCalcList.initOffset(0x110);
    mModelDrawList.initOffset(0x120);
    mModelUpdateList.initOffset(0x120);
}

ModelMgr::ModelNode::~ModelNode() {
    // The virtual call is what makes the compiler reset the vptr like the original does.
    getNodeClassType();
}

ModelMgr::ModelNameNode::~ModelNameNode() {}

}  // namespace gsys
