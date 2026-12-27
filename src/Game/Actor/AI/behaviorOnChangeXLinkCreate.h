#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Base behaviour for xlink-creating behaviours that run when a child changes.
class OnChangeXLinkCreate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreate, ksys::act::ai::Behavior)
public:
    explicit OnChangeXLinkCreate(const InitArg& arg);

    // Keep init_ as the key function while the destructor remains undecompiled.
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void onChangeChild() override;

    ~OnChangeXLinkCreate() override;

    /// Emits the xlink named by Key.
    virtual void emitXLink();

protected:
    /* 0x28 */ const bool* mDoOnChangeAI{};
    /* 0x30 */ sead::SafeString mKey;
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreate, 0x40);

}  // namespace uking::behavior
