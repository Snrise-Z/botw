#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class ResShaderProgram;
class ShaderSelector;
}  // namespace nn::g3d

namespace gsys {

/// The list of shader variation names the material search feeds to a g3d shader selector.
class ModelShaderVariationKey {
public:
    ModelShaderVariationKey();
    virtual ~ModelShaderVariationKey() { ; }

    void pushBack(const char* name, const char* value);

    const nn::g3d::ResShaderProgram* search(nn::g3d::ShaderSelector* selector) const;

private:
    static constexpr s32 cCapacity = 0x20;

    s32 mCount;                      // 0x08
    const char* mNames[cCapacity];   // 0x10
    const char* mValues[cCapacity];  // 0x110
};
KSYS_CHECK_SIZE_NX150(ModelShaderVariationKey, 0x210);

}  // namespace gsys
