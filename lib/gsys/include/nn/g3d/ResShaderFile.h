#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinaryFormat.h>

namespace nn::g3d {

class ResShaderArchive;

/// Resource file for shader archives (.bfsha).
class ResShaderFile : public nn::util::BinaryFileHeader {
public:
    static ResShaderFile* ResCast(void*);

    /* 0x20 */ ResShaderArchive* mShaderArchive;
};

}  // namespace nn::g3d
