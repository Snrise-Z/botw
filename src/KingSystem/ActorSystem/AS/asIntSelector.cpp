#include "KingSystem/ActorSystem/AS/asIntSelector.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Mii/miiUMii.h"
#include "KingSystem/Resource/Actor/resResourceASResource.h"
#include "KingSystem/System/StageInfo.h"

namespace ksys::as {

IntSelector::IntSelector(const InitArg& arg, s32, res::ASResource* resource) : Selector() {
    if (sead::IsDerivedFrom<res::ASResourceWithChildren>(resource))
        mValue = getValue(arg.actor, resource);
}

// IntSelector::make is defined in resResourceASResource.cpp, next to the element factory table.

// NON_MATCHING: the number length is tested with a sign-bit test instead of a flag-setting
// subtraction; the condition and the result are the same.
s32 IntSelector::getValue(act::Actor* actor, res::ASResource* resource) {
    mii::UMii* umii = actor->mUMii;

    switch (resource->getTypeIndex()) {
    case 0x13: {  // DungeonNumberSelector: "<...>Dungeon<number>"
        const sead::SafeString dungeon("Dungeon");
        const s32 dungeon_len = dungeon.calcLength();
        const sead::SafeString& map_name = StageInfo::getCurrentMapName();
        const s32 number_len = map_name.calcLength() - dungeon_len;

        s32 value = -1;
        if (number_len >= 0 && map_name.comparen(dungeon, dungeon_len) == 0) {
            const sead::SafeString number = map_name.getPart(dungeon_len);
            if (number_len >= 1) {
                value = 0;
                for (s32 i = 0; i < number_len; ++i)
                    value = value * 10 + sead::Mathi::clamp(number[i] - '0', 0, 9);
            }
        }

        return resource->findIntIndex(value);
    }
    case 0x16:  // EyeSelector
        return resource->findIntIndex(actor->getMiiColorIndex());
    case 0x17:  // EyebrowSelector
        return resource->findIntIndex(actor->mMiiEyebrowType);
    case 0x20:  // GenerationSelector
        return resource->findIntIndex(umii ? umii->getAge() : -0x80000000);
    case 0x28:  // MouthSelector
        return resource->findIntIndex(actor->mMiiMouthType);
    case 0x2d: {  // PersonalitySelector
        sead::SafeString personality;
        if (umii)
            personality = *umii->getPersonal().personality;
        else
            personality = res::ASResource::getDefaultStr();
        return resource->findStringIndex(personality);
    }
    case 0x3b:  // SelfHeightSelector
        return resource->findIntIndex(umii ? *umii->getBody().height : -0x80000000);
    case 0x3c:  // SelfWeightSelector
        return resource->findIntIndex(umii ? *umii->getBody().weight : -0x80000000);
    default:
        return -1;
    }
}

s32 IntSelector::select() {
    return mValue;
}

}  // namespace ksys::as
