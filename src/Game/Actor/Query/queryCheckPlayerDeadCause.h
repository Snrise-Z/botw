#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

class CheckPlayerDeadCause : public ksys::act::ai::Query {
    SEAD_RTTI_OVERRIDE(CheckPlayerDeadCause, Query)
public:
    explicit CheckPlayerDeadCause(const InitArg& arg);
    ~CheckPlayerDeadCause() override;
    int doQuery() override;

    void loadParams() override;
    void loadParams(const evfl::QueryArg& arg) override;

protected:
    // Zero-initialised by the constructor but never read by any decompiled code, so its
    // concrete type is unknown. Kept because it is part of the original layout.
    void* _20{};
};
KSYS_CHECK_SIZE_NX150(CheckPlayerDeadCause, 0x28);

}  // namespace uking::query
