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

/// A material access key together with the index of the parameter that was looked up.
struct MaterialParamAccessKey {
    MaterialAccessKey key;
    s16 param_index;
};

}  // namespace gsys
