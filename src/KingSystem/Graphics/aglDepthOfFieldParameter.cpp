#include <postfx/aglDepthOfFieldParameter.h>

namespace agl::pfx {

// NON_MATCHING: The out-of-line VignettingShapeParam initializer ignores its heap argument.
// This translation unit still preserves it across registration and passes it to both shapes.
void DepthOfFieldParameter::initialize(utl::IParameterObj* param_obj, sead::Heap* heap) {
    mLevel.init(2.0f, "level", "ぼかしレベル", "Min=0, Max=6", param_obj);
    mStart.init(100.0f, "start", "ぼけ開始深度", param_obj);
    mEnd.init(200.0f, "end", "ぼけ終了深度", param_obj);
    mEnableNear.init(false, "near_enable", "近景ぼけ有効", param_obj);
    mEnableFar.init(true, "far_enable", "遠景ぼけ有効", param_obj);
    mDepthBlur.init(false, "depth_blur", "近景ぼけの深度ぼかし", param_obj);
    mEnableVignettingColor.init(false, "enable_vignetting_color", "周辺減光有効", param_obj);
    mEnableVignettingBlur.init(false, "enable_vignetting_blur", "周辺ぼけ有効", param_obj);
    mEnableVignetting2Shape.init(false, "enable_vignetting_2_shape", "形状設定をわける", param_obj);
    mEnableColorControl.init(false, "enable_color_control", "深度による色調整", param_obj);
    mEnableColorReverse.init(true, "enable_color_reverse", "色調整をもどす", param_obj);
    mIndirectEnable.init(false, "indirect_enable", "インダイレクト処理有効", param_obj);
    mIndirectDepthCancelEnable.init(false, "indirect_depth_cancelenable",
                                    "インダイレクト処理をDepthでキャンセル", param_obj);
    mEnableReduceDraw.init(false, "enable_reduce_draw", "低解像度描画有効", param_obj);
    mFarStart.init(120.0f, "far_start", "近景ぼけ開始深度", param_obj);
    mFarEnd.init(0.0f, "far_end", "近景ぼけ終了深度", param_obj);
    mDepthBlurAdd.init(0.0f, "depth_blur_add", "深度ぼかし加算", param_obj);
    mSaturateMin.init(1.0f, "saturate_min", "彩度", param_obj);
    mColorCtrlDepth.init(sead::Vector4f(1000.0f, 2000.0f, 3000.0f, 4000.0f), "color_ctrl_depth",
                         "色調整距離", param_obj);

    mIndirectTexTrans.init(sead::Vector2f::zero, "indirect_tex_trans", "テクスチャ行列Trans",
                           param_obj);
    mIndirectTexRotate.init(0.0f, "indirect_tex_rotate", "テクスチャ行列Rotate", param_obj);
    mIndirectTexScale.init(sead::Vector2f::ones, "indirect_tex_scale", "テクスチャ行列Scale",
                           param_obj);
    mIndirectScale.init(0.2f, "indirect_scale", "ゆがみ幅", param_obj);

    mVignettingBlur.init(1.0f, "vignetting_blur", "周辺ぼけ強さ", param_obj);
    mVignettingBlend.init(0, "vignetting_blend", "ブレンド", param_obj);
    mVignettingColor.init(sead::Color4f(0.0f, 0.0f, 0.0f, 0.75f), "vignetting_color", "周辺減光色",
                          param_obj);
    mFarMulColor.init(sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f), "far_mul_color", "乗算色", param_obj);
    mVignettingShape0.initialize("vignetting_shape_0", param_obj, heap);
    mVignettingShape1.initialize("vignetting_shape_1", param_obj, heap);

    mEnableDofFarMax.init(false, "enable_dof_far_max", "一定距離以上で無効化する", param_obj);
    mDofFarMax.init(200.0f, "dof_far_max", "無効化する距離", "Max=100000", param_obj);
    mEnableIndirectFromFull.init(false, "enable_indirect_from_full",
                                 "インダイレクトバッファをフル解像度にする", param_obj);
}

}  // namespace agl::pfx
