#pragma once

#include <Havok/Common/Base/Container/Array/hkArray.h>
#include <Havok/Common/Base/Math/Vector/hkVector4.h>
#include <Havok/Common/Base/Math/hkMath.h>
#include <Havok/Common/Base/Object/hkBaseObject.h>
#include <Havok/Common/Base/Types/hkBaseTypes.h>

namespace hkaiVolumePathfindingUtil {

/// Partial stub. Models the memory layout that the HavokAI system relies on.
class FindPathInput : public hkBaseObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(FindPathInput);

    ~FindPathInput() override = default;

private:
    u8 _8[0x18];  // 0x08

public:
    hkArray<hkVector4> m_points;  // 0x20
    u8 _30[0x8];                  // 0x30
    hkArray<hkUint32> m_flags;    // 0x38
};

}  // namespace hkaiVolumePathfindingUtil
