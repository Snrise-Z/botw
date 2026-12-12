#pragma once

#include <devenv/seadGameConfig.h>
#include <prim/seadSafeString.h>

namespace ksys {

class GameConfig : public sead::GameConfig {
public:
    GameConfig();

    static GameConfig* getInstance() { return sInstancePtr; }

    // The engine base (sead::GameConfig) is not fully modelled yet, so the rest of
    // the leading region stays opaque. The size expression keeps _3dd at 0x3dd.
    char _0[0x3dc - sizeof(sead::GameConfig)];
    bool _3dc;
    bool _3dd;
    char _3de[0x3b];
    bool _419;
    sead::SafeString mPatrolFeatures;

    // The remaining members are not decompiled yet; the padding keeps GameConfig's true 0x680-byte
    // size so that derived classes keep their correct layout.
    u8 _430[0x680 - 0x430];

private:
    static GameConfig* sInstancePtr;
};

}  // namespace ksys
