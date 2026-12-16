#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include <common/aglShaderProgramArchive.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class ArchiveRes;
class Heap;
}  // namespace sead

namespace gsys {

/// Holds the shader program archive that the game's uber shaders are loaded from.
class ShaderHolder : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ShaderHolder)
public:
    ShaderHolder();
    virtual ~ShaderHolder();

    void initialize(sead::ArchiveRes* archive, sead::Heap* heap1, sead::Heap* heap2);

    agl::ShaderProgramArchive& getArchive() { return mArchive; }

private:
    agl::ShaderProgramArchive mArchive;  // 0x28
};
KSYS_CHECK_SIZE_NX150(ShaderHolder, 0xe8);

}  // namespace gsys
