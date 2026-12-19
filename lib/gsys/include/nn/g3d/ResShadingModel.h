#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace nn::util {
class ResDic;
}

namespace nn::g3d {

class ResShaderOption;
class ResShaderProgram;

/// A shading model of a shader archive.
///
/// This is a partial declaration: only the members used by gsys and agl are exposed here.
class ResShadingModel {
public:
    /// One vertex attribute declared by the shading model.
    struct Attribute {
        u8 _0;         // 0x0
        s8 mLocation;  // 0x1: the vertex shader slot of the attribute, -1 if it is unused
    };
    KSYS_CHECK_SIZE_NX150(Attribute, 0x2);

    ResShaderProgram* FindStaticOption(const sead::SafeStringBase<char>& name) const;

    /* 0x00 */ u8 _00[0x10];
    /// The names of the static shader options of the shading model.
    /* 0x10 */ nn::util::ResDic* mStaticOptionDic;
    /// The shader options of the shading model.
    /* 0x18 */ ResShaderOption* mShaderOptions;
    /// The names of the dynamic shader options of the shading model.
    /* 0x20 */ nn::util::ResDic* mDynamicOptionDic;
    /// The vertex attributes of the shading model.
    /* 0x28 */ const Attribute* mAttributes;
    /// The names of the vertex attributes.
    /* 0x30 */ nn::util::ResDic* mAttributeDic;
    /* 0x38 */ u8 _38[0x08];
    /// The names of the samplers of the shading model.
    /* 0x40 */ nn::util::ResDic* mSamplerDic;
    /* 0x48 */ u8 _48[0x08];
    /// The names of the uniform blocks of the shading model.
    /* 0x50 */ nn::util::ResDic* mUniformBlockDic;
    /* 0x58 */ u8 _58[0x08];
    /* 0x60 */ ResShaderProgram* mPrograms;
    /* 0x68 */ u8 _68[0x28];
    /// Application specific data attached to the shading model.
    /* 0x90 */ void* mEx;
    /* 0x98 */ u8 _98[0x14];
    /* 0xac */ u16 mProgramNum;
    /* 0xae */ u8 _ae[0x4];
    /// The number of vertex attributes the shading model declares.
    /* 0xb2 */ u8 mAttributeNum;
    /* 0xb3 */ u8 mSamplerNum;
    /* 0xb4 */ u8 mUniformBlockNum;
    /* 0xb5 */ u8 _b5[0xb];
};

}  // namespace nn::g3d
