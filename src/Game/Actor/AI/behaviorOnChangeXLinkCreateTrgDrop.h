#pragma once

#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class OnChangeXLinkCreateTrgDrop : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateTrgDrop, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateTrgDrop(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x40 */ u8 _40[0x8];
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateTrgDrop, 0x48);

}  // namespace uking::behavior
