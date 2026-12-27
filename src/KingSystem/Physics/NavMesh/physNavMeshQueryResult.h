#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Utils/Types.h"

class hkaiStreamingCollection;

namespace ksys::phys {

/// A face in a streaming collection. When the face outlives a query it holds a reference to
/// the world's step event; faces passed directly to callbacks need not hold one.
class NavMeshQueryResult {
public:
    NavMeshQueryResult();  // 0x7100f7e9f0
    NavMeshQueryResult(const NavMeshQueryResult&) = delete;
    /// Releases the old event reference before acquiring the source's (0x7100f7ea64).
    NavMeshQueryResult& operator=(const NavMeshQueryResult& other);
    ~NavMeshQueryResult();  // 0x7100f7eb14

    /// Returns whether both the collection and the packed face key are valid.
    bool isValid() const;

    /// A step event protects the lifetime of a face, but is not part of its identity.
    bool operator==(const NavMeshQueryResult& other) const {
        return mCollection == other.mCollection && mFaceKey == other.mFaceKey;
    }

private:
    hkaiStreamingCollection* mCollection;
    u32 mFaceKey;
    HavokAI::StepEvent* mStepEvent;
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryResult, 0x18);

}  // namespace ksys::phys
