#include "Game/Actor/Action/actionDefeatedHugeEnemyCount.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

DefeatedHugeEnemyCount::DefeatedHugeEnemyCount(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DefeatedHugeEnemyCount::~DefeatedHugeEnemyCount() = default;

bool DefeatedHugeEnemyCount::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DefeatedHugeEnemyCount::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* gdm = ksys::gdt::Manager::instance()) {
        const s32 enemy_type = *mEnemyType_d;

        // The enemy types are 0 for forest giants, 1 for golems and 2 for sandworms. Each type
        // counts the bool flags of one game data flag category: the number of flags that were
        // set when the save data was loaded is the number of defeated enemies.
        s32 category;
        switch (enemy_type) {
        case 0:
            category = 7;
            break;
        case 1:
            category = 9;
            break;
        case 2:
            category = 8;
            break;
        default:
            category = 7;
            break;
        }

        auto* trigger_param = gdm->getParam().get().getBuffer();
        const s32 num = trigger_param->getNumLoadedBoolFlagsPerCategory(category);
        switch (enemy_type) {
        case 0:
            ksys::gdt::setFlag_DefeatedForestGiantNum(num);
            break;
        case 1:
            ksys::gdt::setFlag_DefeatedGolemNum(num);
            break;
        case 2:
            ksys::gdt::setFlag_DefeatedSandwormNum(num);
            break;
        }
    }

    mIsFirstCalc = true;
}

void DefeatedHugeEnemyCount::leave_() {
    ksys::act::ai::Action::leave_();
}

void DefeatedHugeEnemyCount::loadParams_() {
    getDynamicParam(&mEnemyType_d, "EnemyType");
}

void DefeatedHugeEnemyCount::calc_() {
    if (mIsFirstCalc) {
        mIsFirstCalc = false;
        return;
    }

    setFinished();
}

}  // namespace uking::action
