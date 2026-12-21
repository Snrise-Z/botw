#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DownloadAlbum : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DownloadAlbum, ksys::act::ai::Action)
public:
    explicit DownloadAlbum(const InitArg& arg);
    ~DownloadAlbum() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Download state machine: 0 before the download is requested, 1 while it is being started,
    /// and 2 once it has been started.
    s32 mState{};  // 0x1c
};

}  // namespace uking::action
