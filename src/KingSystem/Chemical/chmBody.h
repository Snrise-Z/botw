#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Chemical/chmObjectHolder.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// A chemical body: an object that is part of a chemical world and follows a rigid body.
class Body : public ObjectHolder {
    SEAD_RTTI_OVERRIDE(Body, ObjectHolder)
public:
    Body();
    virtual ~Body() override;

private:
    void* _8 = nullptr;   // 0x08
    void* _10 = nullptr;  // 0x10
    void* _18 = nullptr;  // 0x18
    void* _20 = nullptr;  // 0x20
    u8 _28[0x18];         // 0x28
    Object mObject;       // 0x40
    u8 _278[0x60];        // 0x278
};
KSYS_CHECK_SIZE_NX150(Body, 0x2d8);

}  // namespace ksys::chm
