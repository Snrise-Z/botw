#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::utl {

/// A page of debug textures.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class DebugTexturePage : public sead::IDisposer, public sead::hostio::Node {
public:
    DebugTexturePage();
    ~DebugTexturePage() override { cleanUp(); }

    void setUp(u32 size, const sead::SafeString& name, sead::Heap* heap);
    void cleanUp();

private:
    u8 _28[0x240 - 0x28];
};

KSYS_CHECK_SIZE_NX150(DebugTexturePage, 0x240);

}  // namespace agl::utl
