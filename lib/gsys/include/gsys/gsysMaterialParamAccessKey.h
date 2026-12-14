#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// Location of a material parameter within a model: the model unit, the material and the parameter.
class MaterialParamAccessKey {
public:
    bool isValid() const {
        return model_unit_index != -1 && material_index != -1 && param_index != -1;
    }

    s16 model_unit_index{};
    s16 material_index{};
    s16 param_index{};
};

}  // namespace gsys
