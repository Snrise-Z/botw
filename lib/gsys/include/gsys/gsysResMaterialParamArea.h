#pragma once

#include <basis/seadTypes.h>

namespace nn::util {
class ResDic;
}

namespace gsys {

/// A view of the shader parameter data of an nn::g3d::ResMaterial, which the decompiled nnware
/// header leaves unnamed.
struct ResMaterialParamArea {
    u8 _00[0x50];                   // 0x00
    nn::util::ResDic* pTextureDic;  // 0x50
    const u8* pEntryTable;          // 0x58
    nn::util::ResDic* pDic;         // 0x60
    u8* pValues;                    // 0x68, byte-addressed by the parameter index
    u8 _70[0x44];                   // 0x70
};

}  // namespace gsys
