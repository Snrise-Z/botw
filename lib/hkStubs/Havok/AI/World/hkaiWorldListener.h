#pragma once

#include <Havok/Common/Base/Memory/Router/hkMemoryRouter.h>
#include <Havok/Common/Base/Object/hkBaseObject.h>

/// Base class for objects that can be attached to a hkaiWorld as a listener.
class hkaiWorldListener : public hkBaseObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaiWorldListener)
    ~hkaiWorldListener() override = default;
};
