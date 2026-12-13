#include "KingSystem/Graphics/gfxLocationalLightRig.h"

#include "KingSystem/Graphics/gfxLocationalLightRigNode.h"

namespace ksys::gfx {

LocationalLightRig::LocationalLightRig()
    : mLightType(0, "LightType", "ライト種類", this),
      mColor(sead::Color4f::cRed, "Color", "色（輝度で正規化されます）", this),
      mIntensity(10.0f, "Intensity", "強度（明るさ）", "Min=0", this),
      mInnerRadius(0.3f, "InnerRadius", "光源半径（内側ライトの半径。スペキュラサイズにも影響。）",
                   "Min=0", this),
      mEnableEffectMoth(false, "EnableEffectMoth", "蛾エフェクト", this),
      mFlickeringIntensityRate(0.1f, "FlickeringIntensityRate", "揺れ強度率", "Min=0", this),
      mFlickeringSpeed(1.0f, "FlickeringSpeed", "揺れ速度", "Min=0", this) {
    mNodes.initOffset(LocationalLightRigNode::getListNodeOffset());
}

LocationalLightRig::~LocationalLightRig() = default;

void LocationalLightRig::initialize(int x, sead::Heap* heap) {
    ModelRig::initialize(x, heap);
}

}  // namespace ksys::gfx
