#pragma once

#include <heap/seadDisposer.h>
#include <nn/os.h>
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/GameToolBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

class GameTool : public GameToolBase {
    u64 _8 = 0;                                  // 0x08
    u64 _10 = 0;                                 // 0x10
    u64 _18 = 0;                                 // 0x18
    u64 _20 = 0;                                 // 0x20
    frm::SeadController* mController = nullptr;  // 0x28
    u32 _30 = 5;                                 // 0x30
    SEAD_SINGLETON_DISPOSER(GameTool)

    GameTool();

public:
    ~GameTool() override;

    virtual const char* getName() const;
    virtual const char* getJpName() const;
    /// Per-frame update; advances the frame-time value mValue and manages the debug menu.
    virtual void update();
    /// Per-frame update of the debug camera state and texture-handle flags.
    virtual bool updateDebugCamera();
    /// Copies the camera parameters of @a src to both @a dst1 and @a dst2.
    virtual void copyCameraToBoth(void* dst1, void* dst2, void* src);
    virtual bool m4_return1();
    virtual void m5_null();
    virtual void m6_null();
    virtual void m7_null();
    virtual void m8_null();
    virtual void loadMapWaitPrintInfo(void* info);
    virtual void m10_null();
    virtual void m11_null();

private:
    u8 _54 = 0;                           // 0x54
    frm::SeadController mSeadController;  // 0x58
    nn::os::Tick mLastTick;               // 0x248
    f32 mValue;                           // 0x250
    bool _254;                            // 0x254
    bool _255;                            // 0x255
    bool _256;                            // 0x256
    bool _257;                            // 0x257
    bool _258;                            // 0x258
    bool _259;                            // 0x259
    u16 _25a;                             // 0x25a
    s32 mFrame;                           // 0x25c
};
KSYS_CHECK_SIZE_NX150(GameTool, 0x260);

}  // namespace ksys
