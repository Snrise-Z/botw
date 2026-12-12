#pragma once

#include "KingSystem/Resource/resResource.h"

namespace ksys::res {

/// A resource that holds a model (.bfres) and its texture bindings.
class ModelResource : public Resource {
    SEAD_RTTI_OVERRIDE(ModelResource, Resource)
public:
};

}  // namespace ksys::res
