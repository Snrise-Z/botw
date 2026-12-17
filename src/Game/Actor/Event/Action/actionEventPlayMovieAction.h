#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/StringBoard.h"

namespace uking::action {

class EventPlayMovieAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventPlayMovieAction, ksys::act::ai::Action)
public:
    explicit EventPlayMovieAction(const InitArg& arg);
    ~EventPlayMovieAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    sead::SafeString mFileName_d{};
    ksys::StringBoard mStringBoard;  // 0x30
    /// The prompt shown while the movie can be skipped.
    sead::FixedSafeString<32> mSkipText{"Skip A !"};  // 0x38
    /// Movie playback parameters. Which position each of these describes is not known yet.
    sead::Vector2f mMovieParam0{1.5f, 474.0f};   // 0x70
    sead::Vector2f mMovieParam1{-300.0f, 0.0f};  // 0x78
    sead::Vector2f mMovieParam2{206.0f, 50.0f};  // 0x80
};
KSYS_CHECK_SIZE_NX150(EventPlayMovieAction, 0x88);

}  // namespace uking::action
