#include "KingSystem/Graphics/gfxResMaterial.h"

#include <nn/g3d/g3d_ResMaterial.h>
#include <nn/util/util_ResDic.h>

#include "gsys/gsysResMaterialParamArea.h"

namespace ksys::gfx {

s32 findResMaterialShaderParamIndex(const nn::g3d::ResMaterial* material, const char* name) {
    const auto* params = reinterpret_cast<const gsys::ResMaterialParamArea*>(material);
    if (params->pDic == nullptr)
        return nn::util::ResDic::Npos;

    return params->pDic->FindIndex(name);
}

}  // namespace ksys::gfx
