#pragma once

#include <Havok/Common/Base/hkBase.h>

class hkpCharacterState : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterState)

    ~hkpCharacterState() override = default;
};
