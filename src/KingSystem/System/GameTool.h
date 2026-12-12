#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/System/GameToolBase.h"

namespace ksys {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class GameTool : public GameToolBase {
    SEAD_SINGLETON_DISPOSER(GameTool)

public:
    ~GameTool() override;

    virtual const char* getName() const;
    virtual const char* getJpName() const;
};

}  // namespace ksys
