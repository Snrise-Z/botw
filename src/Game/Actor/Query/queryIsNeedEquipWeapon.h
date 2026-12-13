#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

/// Result written by the ASList lookup callback: the name of the AS sub-entry that is currently
/// active, followed by two values that this query does not use.
struct ASListEntryInfo {
    sead::SafeString name;  // 0x00
    s32 _10;                // 0x10
    s32 _14;                // 0x14
};

class IsNeedEquipWeapon : public ksys::act::ai::Query {
    SEAD_RTTI_OVERRIDE(IsNeedEquipWeapon, Query)
public:
    explicit IsNeedEquipWeapon(const InitArg& arg);
    ~IsNeedEquipWeapon() override;
    int doQuery() override;

    void loadParams() override;
    void loadParams(const evfl::QueryArg& arg) override;
};

}  // namespace uking::query
