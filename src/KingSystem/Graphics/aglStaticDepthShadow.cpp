#include "KingSystem/Graphics/aglStaticDepthShadow.h"

#include "common/aglTextureEnum.h"

namespace agl::sdw {

StaticDepthShadow::CreateArg::CreateArg()
    : mWidth(512), mDepthFormat(static_cast<s32>(TextureFormat::cTextureFormat_Depth_16)),
      mShadowMapFormat(static_cast<s32>(TextureFormat::cTextureFormat_R16_G16_uNorm)) {}

}  // namespace agl::sdw
