#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

class ResShaderOption;
class ResShaderProgram;

/// A shading model of a shader archive.
///
/// This is a partial declaration: only the members used by gsys are exposed here.
class ResShadingModel {
public:
    ResShaderProgram* FindStaticOption(const sead::SafeStringBase<char>& name) const;

    /* 0x00 */ u8 _00[0x10];
    /// The names of the static shader options of the shading model.
    /* 0x10 */ nn::util::ResDic* mStaticOptionDic;
    /// The shader options of the shading model.
    /* 0x18 */ ResShaderOption* mShaderOptions;
    /// The names of the dynamic shader options of the shading model.
    /* 0x20 */ nn::util::ResDic* mDynamicOptionDic;
    /* 0x28 */ u8 _28[0x38];
    /* 0x60 */ ResShaderProgram* mPrograms;
    /* 0x68 */ u8 _68[0x28];
    /// Application specific data attached to the shading model.
    /* 0x90 */ void* mEx;
    /* 0x98 */ u8 _98[0x14];
    /* 0xac */ u16 mProgramNum;
    /* 0xae */ u8 _ae[0x5];
    /// The number of sampler and uniform block locations each program of the shading model has.
    /* 0xb3 */ u8 mSamplerNum;
    /* 0xb4 */ u8 mUniformBlockNum;
    /* 0xb5 */ u8 _b5[0xb];
};

}  // namespace nn::g3d
