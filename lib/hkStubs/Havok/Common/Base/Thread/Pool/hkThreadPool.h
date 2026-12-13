#pragma once

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Object/hkReferencedObject.h>

/// Base class for the Havok thread pools.
class hkThreadPool : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkThreadPool)

    virtual ~hkThreadPool() = default;
};
