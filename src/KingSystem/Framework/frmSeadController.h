#pragma once

#include <container/seadListImpl.h>
#include <container/seadTreeNode.h>
#include <controller/seadController.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class Controller;

class SeadController : public sead::Controller {
    SEAD_RTTI_OVERRIDE(SeadController, sead::Controller)
public:
    explicit SeadController(s32 port);
    ~SeadController() override;

    void calcImpl_() override;

    virtual sead::SafeString getName() const;
    virtual void calcInput();
    virtual bool isEnabled() const;

    /// Clears the first bit of the controller's flags.
    void resetFlag0();

    void clearUpdateFlag_();

    s32 getIdleFrame() const { return mIdleFrame; }

    static s32 getListNodeOffset() { return offsetof(SeadController, mListNode); }

    static SeadController* getInstance();
    static void setInstance(SeadController* instance);

private:
    class SubObject1 {
    public:
        virtual ~SubObject1() = default;
    };

    /// A helper object that only has a virtual destructor. Its members are currently only
    /// zero-initialised; no decompiled code reads them yet.
    class SubObject2 {
    public:
        virtual ~SubObject2() = default;

        bool _8 = false;
        u32 _c = 0;
        u32 _10 = 0;
    };

protected:
    sead::ListNode mListNode;          // 0x178 (node in Controller's OffsetList<SeadController>)
    u32 mFlags = 0;                    // 0x188
    u32 mPadReleaseMask = 0xffffffff;  // 0x18c: pad bits to release when the controller is gone
    u32 mPadEnableMask = 0xffffffff;   // 0x190: limits which pad bits are tracked
    u32 mPadForceReleaseMask = 0;      // 0x194: temporary release mask set by MaskController
    u32 mPadActiveMask = 0;            // 0x198: pad bits currently active
    s32 mPort;                         // 0x19c
    u32 mPadDetectState = 0;           // 0x1a0
    u32 mPadState = 0;                 // 0x1a4
    sead::TTreeNode<SeadController*> mTreeNode;
    SubObject1 mSubObject1;
    SubObject2 mSubObject2;

    __attribute__((visibility("hidden"))) static SeadController* sInstance;
};
KSYS_CHECK_SIZE_NX150(SeadController, 0x1f0);

}  // namespace ksys::frm
