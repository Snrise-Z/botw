#include "Game/Actor/Query/queryCheckDownloadItemNum.h"
#include <evfl/Query.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::query {

CheckDownloadItemNum::CheckDownloadItemNum(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckDownloadItemNum::~CheckDownloadItemNum() = default;

// NON_MATCHING: the compiler if-converts the three-way comparison into a conditional select
// instead of a branch; semantically identical.
int CheckDownloadItemNum::doQuery() {
    int num = ui::getDownloadItemNum();
    if (*mIsUnityCheckBomb && ksys::gdt::getFlag_IsGet_Obj_RemoteBomb(false))
        num = -1;

    if (num > *mCheckNum)
        return 0;
    if (num < *mCheckNum)
        return 2;
    return 1;
}

void CheckDownloadItemNum::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "CheckNum");
    loadBool(arg.param_accessor, "IsUnityCheckBomb");
}

void CheckDownloadItemNum::loadParams() {
    getDynamicParam(&mCheckNum, "CheckNum");
    getDynamicParam(&mIsUnityCheckBomb, "IsUnityCheckBomb");
}

}  // namespace uking::query
