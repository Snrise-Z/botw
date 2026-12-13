#include "KingSystem/Graphics/gfxLightAnalyzer.h"

namespace ksys::gfx {

LightAnalyzer::LightAnalyzer() : agl::utl::IParameterIO("ksysla", 0) {
    mCharaAmbientGraY.init(1.0f, "chara_ambient_gra_y", "キャラY", &mParamObj);
    mCharaAmbientGraYOffset.init(0.0f, "chara_ambient_gra_y_offset", "キャラYオフセット",
                                 &mParamObj);
    mFieldAmbientSat.init(0.5f, "field_ambient_sat", "地形彩度", &mParamObj);
    mFieldAmbientSatMin.init(0.8f, "field_ambient_sat_min", "地形彩度（スケールダウン）",
                             &mParamObj);
    mCharaAmbientSat.init(0.5f, "chara_ambient_sat", "キャラ彩度", &mParamObj);
    mCharaAmbientSatMin.init(0.75f, "chara_ambient_sat_min", "キャラ彩度（スケールダウン）",
                             &mParamObj);
    mEffectAmbientSat.init(2.0f, "effect_ambient_sat", "エフェクト彩度", &mParamObj);
    mAmbientOffsetCubemap.init(0.01f, "ambient_offset_cubemap", "キューブマップ", &mParamObj);
    mAmbientOffsetFar.init(1.0f, "ambient_offset_far", "遠景", &mParamObj);
    mAmbientOffsetFieldMin.init(0.1f, "ambient_offset_field_min", "地形（暗）", &mParamObj);
    mAmbientOffsetFieldMax.init(0.5f, "ambient_offset_field_max", "地形（明）", &mParamObj);
    mAmbientOffsetFieldScale.init(1.0f, "ambient_offset_field_scale", "地形倍率", &mParamObj);
    mAmbientOffsetCharaMin.init(0.1f, "ambient_offset_chara_min", "キャラクタ（暗）", &mParamObj);
    mAmbientOffsetCharaMax.init(0.5f, "ambient_offset_chara_max", "キャラクタ（明）", &mParamObj);
    mAmbientOffsetCharaScale.init(1.75f, "ambient_offset_chara_scale", "キャラクタ倍率",
                                  &mParamObj);
    mLightPrepass.init(0.1f, "light_prepass", "ライトプリパス輝度閾値", &mParamObj);
    mLightPrepassThreshold.init(3.0f, "light_prepass_threshold",
                                "ライトプリパス用アンビエント輝度最小値", &mParamObj);
    mLightPrepassOffset.init(3.0f, "light_prepass_offset", "ライトプリパス用輝度閾値オフセット",
                             &mParamObj);
    addObj(&mParamObj, "parameters");
}

// NON_MATCHING: the original destroys the agl::RenderTargetColor through its out-of-line
// destructor, which destroys the NVNtexture_ that it inherits from agl::TextureData; lib/agl
// stores that NVNtexture_ in untyped padding and treats agl::RenderTargetColor as trivially
// destructible, so the texture is modelled directly in Unit and destroyed in place. The result is
// equivalent; the remaining differences are instruction scheduling and register allocation only.
LightAnalyzer::~LightAnalyzer() {
    Unit* unit = mUnits;
    for (s32 i = mNumUnits; i != 0; --i, ++unit) {
        const agl::GPUMemAddrBase addr(unit->mImageAddr, 0);
        addr.deleteGPUMemBlock();
    }

    delete[] mUnits;
    mUnits = nullptr;
    mNumUnits = 0;
}

}  // namespace ksys::gfx
