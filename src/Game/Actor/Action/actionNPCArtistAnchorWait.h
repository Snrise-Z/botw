#pragma once

#include "Game/Actor/Action/actionNPCAnchorWait.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class NPCArtistAnchorWait : public NPCAnchorWait {
    SEAD_RTTI_OVERRIDE(NPCArtistAnchorWait, NPCAnchorWait)
public:
    explicit NPCArtistAnchorWait(const InitArg& arg);
    ~NPCArtistAnchorWait() override;

    const char* getASName();

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    // The base class is incomplete, so the space it occupies is only modelled up to 0x40.
    // 0x40
    u8 _40[0x60];
};
KSYS_CHECK_SIZE_NX150(NPCArtistAnchorWait, 0xa0);

}  // namespace uking::action
