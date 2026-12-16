#include <gsys/gsysCSUtil.h>

#include <mc/seadCoreInfo.h>
#include <nn/vfx/System.h>

namespace gsys {

bool CSUtil::GetUboTempBuffer(nn::vfx::System* system, CustomShaderUbo* ubo, u32 size) {
    const s32 core = sead::CoreInfo::getCurrentCoreId();
    ubo->mHostAddress = system->AllocFromTempBuffer(core, &ubo->mGpuAddress, size);
    return ubo->mHostAddress != nullptr;
}

}  // namespace gsys
