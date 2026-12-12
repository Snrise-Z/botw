#include "KingSystem/World/worldShootingStarMgrEx.h"

namespace ksys::world {

static const sead::SafeString sMainField("MainField");

ShootingStarMgrEx::ShootingStarMgrEx() : mFieldName(sMainField) {}

ShootingStarMgrEx::~ShootingStarMgrEx() {
    mStars.freeBuffer();
}

void ShootingStarMgrEx::init_(sead::Heap* heap) {
    ShootingStarMgr::init_(heap);
    if (!mStars.tryAllocBuffer(0x20, heap))
        return;
}

void ShootingStarMgrEx::calc_() {
    ShootingStarMgr::calc_();

    for (size_t i = 0; i < size_t(mStars.size()); ++i)
        calcShootingStarDLC(mStars[s32(i)]);
}

void ShootingStarMgrEx::spawnStar() {
    ShootingStarMgr::spawnStar();

    mStars.clear();
    setupStars();

    for (size_t i = 0; i < size_t(mStars.size()); ++i)
        mStars[s32(i)]->spawn();
}

void ShootingStarMgrEx::m11() {}

}  // namespace ksys::world
