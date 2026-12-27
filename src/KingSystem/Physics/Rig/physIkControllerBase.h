#pragma once

#include <container/seadListImpl.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class LodState;
}

namespace ksys::phys {

class SystemGroupHandler;

class IkControllerBase {
public:
    explicit IkControllerBase(s32 calculate_type);
    virtual ~IkControllerBase();
    SEAD_RTTI_BASE(IkControllerBase)

protected:
    virtual void reset();
    virtual void calc(const sead::Matrix34f& mtx, bool on_ground, f32 speed,
                      SystemGroupHandler* group_handler);

    /* 0x08 */ s32 mCalculateType;
    /* 0x10 */ sead::ListNode mListNode;
    /* 0x20 */ sead::Vector3f mPosition = sead::Vector3f::zero;
    /* 0x30 */ act::LodState* mLodState = nullptr;
    /* 0x38 */ bool mDisabledByLod = false;
};
KSYS_CHECK_SIZE_NX150(IkControllerBase, 0x40);

}  // namespace ksys::phys
