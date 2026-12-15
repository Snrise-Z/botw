#pragma once

#include "KingSystem/Graphics/aglOcclusionQuery.h"

namespace gsys {

/// A GPU occlusion query owned by a model; the query object itself lives in agl.
class ModelOcclusionQuery : public agl::cull::OcclusionQuery {
public:
    static void destroy(ModelOcclusionQuery* query);
};

}  // namespace gsys
