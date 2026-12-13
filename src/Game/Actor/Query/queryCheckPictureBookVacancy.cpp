#include "Game/Actor/Query/queryCheckPictureBookVacancy.h"
#include <evfl/Query.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::query {

CheckPictureBookVacancy::CheckPictureBookVacancy(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPictureBookVacancy::~CheckPictureBookVacancy() = default;

// NON_MATCHING: codegen only; the final comparison is compiled as a select, not a branch.
int CheckPictureBookVacancy::doQuery() {
    if (!ksys::gdt::Manager::instance())
        return 0;

    const char* photo_name;
    if (mCategory == "Creature")
        photo_name = "Obj_Photo_Animal";
    else if (mCategory == "Enemy")
        photo_name = "Obj_Photo_Enemy";
    else if (mCategory == "Boss")
        photo_name = "Obj_Photo_BossEnemy";
    else if (mCategory == "Material")
        photo_name = "Obj_Photo_Material";
    else if (mCategory == "Weapon")
        photo_name = "Obj_Photo_Weapon";
    else
        photo_name = "Obj_Photo_Other";

    const int category = ui::getPictureBookCategoryFromPhotoName(photo_name);
    if (ui::getPictureBookVacancy(category) >= *mVacancyNum)
        return 1;

    return 0;
}

void CheckPictureBookVacancy::loadParams(const evfl::QueryArg& arg) {
    loadInt(arg.param_accessor, "VacancyNum");
    loadString(arg.param_accessor, "Category");
}

void CheckPictureBookVacancy::loadParams() {
    getDynamicParam(&mVacancyNum, "VacancyNum");
    getDynamicParam(&mCategory, "Category");
}

}  // namespace uking::query
