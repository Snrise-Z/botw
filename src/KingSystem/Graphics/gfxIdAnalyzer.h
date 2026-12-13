#pragma once

#include <hostio/seadHostIONode.h>
#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Graphics/gfxIdAnalyzerContext.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Analyzes the scene's material IDs.
class IdAnalyzer : public sead::hostio::Node {
public:
    IdAnalyzer();
    virtual ~IdAnalyzer();

private:
    u32 _8 = 0;                                    // 0x08
    u32 _c;                                        // 0x0c
    s32 mContextCount = 0;                         // 0x10
    IdAnalyzerContext* mContexts = nullptr;        // 0x18
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x20
    void* _260 = nullptr;                          // 0x260
};
KSYS_CHECK_SIZE_NX150(IdAnalyzer, 0x268);

}  // namespace ksys::gfx
