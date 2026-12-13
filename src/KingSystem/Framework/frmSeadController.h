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

    static s32 getListNodeOffset() { return offsetof(SeadController, mListNode); }

    static SeadController* getInstance();
    static void setInstance(SeadController* instance);

private:
    class SubObject1 {
    public:
        virtual ~SubObject1() = default;
    };

    class SubObject2 {
    public:
        virtual ~SubObject2() = default;

        bool _8 = false;
        u32 _c = 0;
        u32 _10 = 0;
    };

    sead::ListNode mListNode;  // 0x178
    u32 mFlags = 0;
    u32 _18c = 0xffffffff;
    u32 _190 = 0xffffffff;
    u32 _194 = 0;
    u32 _198 = 0;
    s32 mPort;
    u32 _1a0 = 0;
    u32 _1a4 = 0;
    sead::TTreeNode<SeadController*> mTreeNode;
    SubObject1 mSubObject1;
    SubObject2 mSubObject2;

    __attribute__((visibility("hidden"))) static SeadController* sInstance;
};
KSYS_CHECK_SIZE_NX150(SeadController, 0x1f0);

}  // namespace ksys::frm
