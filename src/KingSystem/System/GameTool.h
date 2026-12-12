#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/System/GameToolBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

// TODO: incomplete. Only the singleton machinery is decompiled so far.
class GameTool : public GameToolBase {
    // 0x08: members before the singleton disposer have not been decompiled yet.
    u8 _8[0x2c];
    SEAD_SINGLETON_DISPOSER(GameTool)

    GameTool();

public:
    ~GameTool() override;

    virtual const char* getName() const;
    virtual const char* getJpName() const;

private:
    // 0x54: the rest of the class layout has not been decompiled yet.
    u8 _54[0x20c];
};
KSYS_CHECK_SIZE_NX150(GameTool, 0x260);

}  // namespace ksys
