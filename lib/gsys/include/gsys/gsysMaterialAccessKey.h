#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitUtil.h>

namespace gsys {

class MaterialAccessKey {
public:
    MaterialAccessKey() { reset(); }

    void reset() {
        model_unit_index = -1;
        material_index = -1;
    }

    bool isValid() const { return model_unit_index != -1 && material_index != -1; }

    friend bool operator==(const MaterialAccessKey& lhs, const MaterialAccessKey& rhs) {
        static_assert(sizeof(MaterialAccessKey) == sizeof(u32));
        return sead::BitUtil::bitCastPtr<u32>(&lhs) == sead::BitUtil::bitCastPtr<u32>(&rhs);
    }

    friend bool operator!=(const MaterialAccessKey& lhs, const MaterialAccessKey& rhs) {
        return !operator==(lhs, rhs);
    }

    s16 model_unit_index{};
    s16 material_index{};
};

}  // namespace gsys
