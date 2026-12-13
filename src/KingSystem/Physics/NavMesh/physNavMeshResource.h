#pragma once

#include "KingSystem/Resource/resResource.h"

class hkaiNavMeshInstance;

namespace ksys::phys {

/// A .hknm2 navigation mesh resource. Parsing yields a set of Havok AI nav mesh instances.
class NavMeshResource : public res::Resource {
    SEAD_RTTI_OVERRIDE(NavMeshResource, res::Resource)
public:
    NavMeshResource();
    ~NavMeshResource() override;

    bool needsParse() const override { return true; }

private:
    u32 mNumInstances = 0;                      // 0x38
    hkaiNavMeshInstance* mInstances = nullptr;  // 0x40
};
KSYS_CHECK_SIZE_NX150(NavMeshResource, 0x48);

}  // namespace ksys::phys
