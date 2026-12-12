#pragma once

#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace ksys {

class GameConfig {
public:
    static GameConfig* getInstance() { return sInstancePtr; }

    virtual sead::hostio::Reflexible::NodeClassType getNodeClassType() const;
    virtual ~GameConfig();
    virtual sead::SafeString getSettingFilePath() const;
    virtual sead::SafeString getConfigFilePath() const;
    virtual sead::SafeString getSystemConfigFilePath() const;
    virtual s32 returnTrue();

    // The polymorphic base (sead::hostio::Node / sead::GameConfig) is not modelled yet, so the
    // bytes after the vtable pointer are kept opaque.
    char _8[0x3dd - 0x8];
    bool _3dd;
    char _3de[0x3b];
    bool _419;
    sead::SafeString mPatrolFeatures;

private:
    static GameConfig* sInstancePtr;
};

}  // namespace ksys
