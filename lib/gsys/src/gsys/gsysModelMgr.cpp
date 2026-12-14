#include "gsys/gsysModelMgr.h"

namespace gsys {

SEAD_SINGLETON_DISPOSER_IMPL(ModelMgr)

ModelMgr::ModelNode::~ModelNode() {
    // The virtual call is what makes the compiler reset the vptr like the original does.
    getNodeClassType();
}

ModelMgr::ModelNameNode::~ModelNameNode() {}

}  // namespace gsys
