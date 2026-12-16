/**
 * @file g3d_ResMaterial.h
 *
 * This is a shadow of nnware's g3d_ResMaterial.h. gsys/include is searched before nnware's headers,
 * so gsys code sees this version, which names the parameter data that the decompiled nnware header
 * leaves unnamed.
 */

#pragma once

#include <cstdint>

#include <nn/g3d/g3d_ResRenderInfo.h>
#include <nn/gfx/gfx_Types.h>
#include <nn/util/util_BinTypes.h>
#include <nn/util/util_ResDic.h>

namespace nn::g3d {

typedef void* TextureRef;

class ResMaterial {
public:
    uint64_t BindTexture(nn::g3d::TextureRef (*)(char const*, void*), void*);
    void ForceBindTexture(nn::g3d::TextureRef const&, char const*);
    void ReleaseTexture();
    void Setup(gfx::Device*);
    void Cleanup(gfx::Device*);
    void Reset();
    void Reset(uint32_t);
    const nn::g3d::ResRenderInfo* FindRenderInfo(char const* name) const;

    uint8_t _0[0x18];                                    // 0x00
    nn::util::BinTPtr<ResRenderInfo> pRenderInfoArray;   // 0x18
    nn::util::BinTPtr<nn::util::ResDic> pRenderInfoDic;  // 0x20
    uint8_t _28[0x30];                                   // 0x28
    /// Table of the material's shader parameters.
    const uint8_t* pParameterEntries;  // 0x58
    /// Dictionary that maps parameter names to their index in the table above.
    nn::util::ResDic* pParameterDic;  // 0x60
    /// The values of the material's shader parameters.
    float* pParameterValues;  // 0x68
    uint8_t _70[0x44];        // 0x70
};

}  // namespace nn::g3d
