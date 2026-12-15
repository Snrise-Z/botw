#include "gsys/gsysModelOcclusionQuery.h"

namespace gsys {

void ModelOcclusionQuery::destroy(ModelOcclusionQuery* query) {
    delete query;
}

}  // namespace gsys
