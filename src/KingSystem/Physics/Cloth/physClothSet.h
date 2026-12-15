#pragma once

#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::phys {

class ClothResource;
struct ClothSetParam;

/// Runtime Havok cloth instance created from a phys::ClothResource.
///
/// FIXME: incomplete. Only the members that are currently referenced have been identified.
class ClothSet : public sead::hostio::Node {
public:
    /// Creates a cloth instance from @a res using the parameters in @a param.
    static ClothSet* create(const sead::SafeString& name, gsys::Model* model, ClothResource* res,
                            ClothSetParam* param, sead::Heap* heap, const sead::SafeString& path);

    ClothResource* getClothResource() const { return mClothResource; }
    ClothSetParam* getParam() const { return mParam; }

private:
    /* 0x08 */ ClothResource* mClothResource{};
    /* 0x10 */ ClothSetParam* mParam{};
    /* 0x18 */ u8 _18[0x70];
};
KSYS_CHECK_SIZE_NX150(ClothSet, 0x88);

}  // namespace ksys::phys
