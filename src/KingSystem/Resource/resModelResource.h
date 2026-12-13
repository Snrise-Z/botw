#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resResource.h"

namespace gsys {
class ModelResource;
}  // namespace gsys

namespace ksys::res {

/// Copies the source model texture name to dst, dropping a trailing "-NN" level suffix if there is
/// one.
void copyModelTexName(sead::BufferedSafeString& dst, const sead::SafeString& src);

/// Selects between the two texture archive layouts. Clearing the caches is required because the
/// archives have already been loaded.
void setUseTex2(bool use);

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
