#pragma once

#include <devenv/seadGameConfig.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

class GameConfig : public sead::GameConfig {
public:
    GameConfig();
    virtual ~GameConfig();

    static GameConfig* getInstance() { return sInstancePtr; }

    /// Serialises the configuration to a file through a small temporary buffer.
    class FileWriteCallback {
    public:
        virtual ~FileWriteCallback();
        virtual void save();

    private:
        void* mBuffer = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(FileWriteCallback, 0x10);

    char _0[0x180 - sizeof(sead::GameConfig)];
    FileWriteCallback mFileWriteCallback;  // 0x180

    // The engine base (sead::GameConfig) is not fully modelled yet, so the rest of
    // the leading region stays opaque. The size expression keeps _3dd at 0x3dd.
    char _1[0x3dc - 0x190];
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
