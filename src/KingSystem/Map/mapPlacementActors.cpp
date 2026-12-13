#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/ActorSystem/actInfoData.h"

namespace ksys::map {

// Traverse distances (in metres) indexed by the integer part of the bounding radius of an actor.
static const f32 sPassiveTraverseDistTable[] = {
    80.0,  100.0, 130.0, 154.0,  169.0,  184.0,  215.0,  246.0,  277.0,  308.0,
    354.0, 400.0, 446.0, 492.0,  539.0,  600.0,  650.0,  700.0,  750.0,  800.0,
    850.0, 900.0, 950.0, 1000.0, 1050.0, 1100.0, 1300.0, 1400.0, 1500.0, 1600.0,
};

static const f32 sNonPassiveTraverseDistTable[] = {
    70.0,  80.0,  90.0,  100.0, 110.0, 120.0, 140.0, 160.0,
    180.0, 200.0, 230.0, 260.0, 290.0, 320.0, 350.0,
};

f32 getActorTraverseDist(const sead::SafeString& name, f32 value) {
    const f32 traverse_dist = act::InfoData::instance()->getTraverseDist(name.cstr());
    if (traverse_dist > 0.0f) {
        const char* profile;
        act::InfoData::instance()->getActorProfile(&profile, name.cstr());
        const sead::SafeString profile_str(profile);
        if (profile_str.findIndex("Enemy") != -1 || profile_str.findIndex("NPC") != -1)
            return traverse_dist * 0.7f;
        return traverse_dist;
    }

    f32 bounding = act::InfoData::instance()->getBoundingForTraverse(name.cstr());
    if (bounding <= 0.0f)
        bounding = value;

    const char* profile;
    act::InfoData::instance()->getActorProfile(&profile, name.cstr());
    const sead::SafeString profile_str(profile);
    if (profile_str.findIndex("Passive") != -1) {
        if (bounding < 0.3f)
            return 30.0f;
        if (bounding < 0.5f)
            return 50.0f;

        s32 idx = static_cast<s32>(bounding);
        if (idx > 29)
            idx = 29;
        return sPassiveTraverseDistTable[idx];
    }

    if (bounding < 0.3f)
        return 40.0f;
    if (bounding < 0.5f)
        return 45.0f;
    if (bounding < 0.8f)
        return 50.0f;

    s32 idx = static_cast<s32>(bounding);
    if (idx > 14)
        idx = 14;
    return sNonPassiveTraverseDistTable[idx] * 0.8f;
}

f32 getActorTraverseDistPlus100(const sead::SafeString& name, f32 value) {
    return getActorTraverseDist(name, value) + 100.0f;
}

}  // namespace ksys::map
