#pragma once

#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

/// Restricts transition effects to actors whose AI tree has IsDrop set.
class OnChangeXLinkCreateTrgDrop : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateTrgDrop, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateTrgDrop(const InitArg& arg);
    ~OnChangeXLinkCreateTrgDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void emitXLink() override;

private:
    /* 0x40 */ bool* mIsDrop{};
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateTrgDrop, 0x48);

}  // namespace uking::behavior
