#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace nn::g3d {

class ResShaderProgram;

/// A shading model of a shader archive.
///
/// This is a partial declaration: only the members used by gsys are exposed here.
class ResShadingModel {
public:
    ResShaderProgram* FindStaticOption(const sead::SafeStringBase<char>& name) const;

    /* 0x00 */ u8 _00[0x60];
    /* 0x60 */ ResShaderProgram* mPrograms;
    /* 0x68 */ u8 _68[0x28];
    /// Application specific data attached to the shading model.
    /* 0x90 */ void* mEx;
    /* 0x98 */ u8 _98[0x14];
    /* 0xac */ u16 mProgramNum;
    /* 0xae */ u8 _ae[0x12];
};

}  // namespace nn::g3d
