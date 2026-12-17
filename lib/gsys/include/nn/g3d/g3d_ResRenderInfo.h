/**
 * @file g3d_ResRenderInfo.h
 *
 * This is a shadow of nnware's g3d_ResRenderInfo.h. gsys/include is searched before nnware's
 * headers, so gsys code sees this version, which exposes the value storage that the decompiled
 * nnware header keeps private.
 */

#pragma once

#include <cstdint>

#include <nn/util/util_BinTypes.h>

namespace nn::g3d {

/// A render info entry of a material. A shape selects an entry by name and reads the
/// value strings to choose the render state of its shader.
class ResRenderInfo {
public:
    ResRenderInfo(const ResRenderInfo&) = delete;
    auto operator=(const ResRenderInfo&) = delete;

    // 0x00
    uint8_t _0[0x8];
    /// The values of the entry.
    nn::util::BinTPtr<nn::util::BinPtrToString> pValues;  // 0x08
    /// The number of values.
    uint16_t valueCount;  // 0x10
    /// The type of the values.
    uint8_t type;      // 0x12
    uint8_t _13[0x5];  // 0x13
};

}  // namespace nn::g3d
