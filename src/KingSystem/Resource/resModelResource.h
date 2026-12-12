#pragma once

#include "KingSystem/Resource/resResource.h"

namespace gsys {
class ModelResource;
}  // namespace gsys

namespace ksys::res {

/// A resource that holds a model (.bfres) and its texture bindings.
class ModelResource : public Resource {
    SEAD_RTTI_OVERRIDE(ModelResource, Resource)
public:
    gsys::ModelResource* getGsysModelResource() const { return mGsysModelResource; }

private:
    u8 _38[0x18];
    gsys::ModelResource* mGsysModelResource;  // 0x50
};

}  // namespace ksys::res
