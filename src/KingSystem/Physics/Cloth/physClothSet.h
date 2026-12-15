#pragma once

#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class ClothResource;
struct ClothSetParam;

/// Runtime Havok cloth instance created from a phys::ClothResource.
///
/// FIXME: incomplete. Only the members that are currently referenced have been identified.
class ClothSet : public sead::hostio::Node {
public:
    ClothResource* getClothResource() const { return mClothResource; }
    ClothSetParam* getParam() const { return mParam; }

private:
    /* 0x08 */ ClothResource* mClothResource{};
    /* 0x10 */ ClothSetParam* mParam{};
    /* 0x18 */ u8 _18[0x70];
};
KSYS_CHECK_SIZE_NX150(ClothSet, 0x88);

}  // namespace ksys::phys
