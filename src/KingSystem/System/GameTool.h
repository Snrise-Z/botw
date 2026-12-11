#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {

// FIXME: incomplete. Only the RTTI interface and the virtual destructor are modelled; the base's
// other virtual functions and its fields (where the derived GameTool's members start) are not
// decompiled yet.
class GameToolBase {
public:
    SEAD_RTTI_BASE(GameToolBase)

    virtual ~GameToolBase();
};

// TODO: incomplete. Only the singleton disposer is implemented so far.
class GameTool : public GameToolBase {
    SEAD_SINGLETON_DISPOSER(GameTool)

public:
    ~GameTool() override;

    virtual const char* getName() const;
    virtual const char* getJpName() const;
};

}  // namespace ksys
