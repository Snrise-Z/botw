#include "Game/AutoPlacement/AutoPlacementUtil.h"

#include <container/seadSafeArray.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actDragon.h"
#include "Game/AutoPlacement/AutoPlacement.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/Ecosystem/ecoSystem.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking {

namespace {

/// Returns whether the dragon's placement object (or its placement LOD counterpart) is positioned
/// above the ground. A dragon that is not in the world is kept below the ground.
bool isDragonInWorld(ksys::map::Object* dragon) {
    if (dragon == nullptr)
        return false;

    if (dragon->getTranslate().y >= 0.0f)
        return true;

    auto* lod = dragon->getPlacementLODLinkObj_0();
    return lod != nullptr && lod->getTranslate().y >= 0.0f;
}

}  // namespace

// The near flag is only kept in the signature: dragons are always placed the same way.
// NON_MATCHING: purely codegen differences. The placement manager singleton is loaded later than
// in the original instead of being hoisted to the start of the function, the three components of
// the new position are written with a paired store, and the registers that hold the dragon index
// and the placement objects are allocated differently, which also changes the order in which the
// callee-saved registers are restored.
bool spawnDragon(bool, const sead::SafeString& name, const sead::Matrix34f& mtx,
                 AutoPlacement* placement) {
    s32 dragon_idx;
    if (name == "Enemy_Dragon_Fire")
        dragon_idx = 0;
    else if (name == "Enemy_Dragon_Ice")
        dragon_idx = 1;
    else if (name == "Enemy_Dragon_Electric")
        dragon_idx = 2;
    else
        return false;

    auto* mgr = ksys::map::PlacementMgr::instance();
    if (mgr == nullptr)
        return true;

    auto* actors = mgr->mPlacementActors;
    if (actors == nullptr || !act::isOutside1kmOfHyruleCastle())
        return true;

    if (isDragonInWorld(actors->mDragons[0]) || isDragonInWorld(actors->mDragons[1]) ||
        isDragonInWorld(actors->mDragons[2]))
        return true;

    auto* dragon = actors->mDragons[dragon_idx];
    if (dragon == nullptr)
        return true;

    // Pass the name of the placement entry to the dragon that is about to be spawned.
    act::setDragonRailName(placement->getCurrentName(), dragon_idx);

    const sead::Vector3f pos = mtx.getTranslation();

    dragon->setTranslate(pos);
    dragon->getFlags0().reset(ksys::map::Object::Flag0::RespawnDragon);
    if (auto* lod = dragon->getPlacementLODLinkObj_0()) {
        lod->setTranslate(pos);
        lod->getFlags0().reset(ksys::map::Object::Flag0::RespawnDragon);
    }

    return true;
}

ksys::eco::AreaItem* findEcoAreaItemAtPos(ksys::eco::AreaItemSet* out, const sead::Vector3f& pos,
                                          const sead::SafeString& name) {
    auto* eco = ksys::eco::Ecosystem::instance();
    if (eco == nullptr)
        return nullptr;

    const s32 area = eco->getFieldMapArea(pos.x, pos.z);
    if (area < 0)
        return nullptr;

    eco->getAreaItems(area, ksys::eco::AreaItemType::Enemy, out);

    for (s32 i = 0; i < out->count; ++i) {
        auto& item = out->items[i];
        if (item.num > 0.0f && name == item.name)
            return &item;
    }
    return nullptr;
}

// NON_MATCHING: purely codegen differences. The three "the name matches the requested weapon
// category" tests are folded into a single combined boolean expression instead of separate
// branches, the blocks are laid out in a different order (the "no category requested" path is
// emitted first), the two candidate arrays are placed at different stack offsets and the register
// allocation differs throughout.
s32 pickRandomWeightedEntryByItemUse(ksys::eco::AreaItem* item, s32 item_use) {
    if (item == nullptr || item_use == static_cast<s32>(ui::ItemUse::ArmorHead))
        return -1;

    sead::SafeArray<ksys::eco::AreaWeapon, 32> candidates;
    sead::SafeArray<s32, 32> candidate_indices;
    s32 num_candidates = 0;
    f32 total_prob = 0.0f;

    const s32 num_weapons = item->num_weapons;

    if (item_use < 0) {
        // No category was requested, so every weapon is a candidate.
        for (s32 i = 0; i < num_weapons; ++i) {
            candidates[i] = item->weapons[i];
            candidate_indices[i] = i;
            total_prob += item->weapons[i].prob;
        }
        num_candidates = num_weapons;
    } else {
        if (num_weapons < 1)
            return -1;

        for (s32 i = 0; i < num_weapons; ++i) {
            const sead::SafeString names{item->weapons[i].name};
            sead::FixedSafeString<64> name;

            const auto end = names.tokenEnd(",");

            auto it = names.tokenBegin(",");
            s32 index = -1;
            while (it != end) {
                it.getAndForward(&name);
                if (name.isEmpty())
                    break;

                const s32 use = static_cast<s32>(ui::getItemUse(name));
                if (item_use == static_cast<s32>(ui::ItemUse::WeaponLargeSword) &&
                    use == static_cast<s32>(ui::ItemUse::WeaponLargeSword)) {
                    index = i;
                    break;
                }
                if (item_use == static_cast<s32>(ui::ItemUse::WeaponSpear) &&
                    use == static_cast<s32>(ui::ItemUse::WeaponSpear)) {
                    index = i;
                    break;
                }
                if (item_use == static_cast<s32>(ui::ItemUse::WeaponBow) &&
                    use == static_cast<s32>(ui::ItemUse::WeaponBow)) {
                    index = i;
                    break;
                }
                if (item_use == static_cast<s32>(ui::ItemUse::WeaponShield)) {
                    if (use == static_cast<s32>(ui::ItemUse::WeaponShield)) {
                        index = i;
                        break;
                    }
                    if (use == static_cast<s32>(ui::ItemUse::WeaponSmallSword))
                        continue;
                    break;
                }
                if (item_use == static_cast<s32>(ui::ItemUse::WeaponSmallSword)) {
                    // A small sword name makes the weapon a candidate but keeps the scan going; a
                    // shield name ends it.
                    if (use == static_cast<s32>(ui::ItemUse::WeaponSmallSword))
                        index = i;
                    if (use != static_cast<s32>(ui::ItemUse::WeaponShield))
                        continue;
                    break;
                }
                break;
            }

            if (index != -1) {
                candidates[num_candidates] = item->weapons[index];
                candidate_indices[num_candidates] = index;
                total_prob += item->weapons[index].prob;
                ++num_candidates;
            }
        }
    }

    if (num_candidates == 0)
        return -1;

    f32 value = total_prob * sead::GlobalRandom::instance()->getF32();
    s32 selected = 0;
    for (s32 i = 0; i < num_candidates; ++i) {
        if (candidates[i].prob >= value) {
            selected = i;
            break;
        }
        value -= candidates[i].prob;
    }
    return candidate_indices[selected];
}

// NON_MATCHING: purely codegen differences. The iterator comparison at the end of the loop is
// emitted as two short-circuiting branches instead of one combined boolean test, and the loop
// index and string pointers are kept in different registers, which also changes the order in
// which the callee-saved registers are restored.
bool splitCommaSeparatedNames(sead::FixedSafeString<64>* out, ksys::eco::AreaItem* item,
                              s32 index) {
    if (item == nullptr || index < 0)
        return false;

    const sead::SafeString names{item->weapons[index].name};
    const auto end = names.tokenEnd(",");

    auto it = names.tokenBegin(",");
    s32 i = 0;
    do {
        it.getAndForward(&out[i]);
        if (out[i].isEmpty())
            break;
    } while (++i < 3 && it != end);

    return true;
}

/// Parses the leading decimal number of @a str into @a out. Digits are accumulated into the
/// existing value of @a out and the result is then scaled by the number of fractional digits.
// NON_MATCHING: purely codegen differences. The loop induction variable is kept in a 32-bit
// register instead of being zero-extended in a 64-bit one, and the length==0 case of the loop
// guard and the position of the store to *out are scheduled differently. The logic is identical.
void parseDecimalFloatString(f32* out, const sead::SafeString& str) {
    const s32 length = str.calcLength();
    s32 num_digits = 0;
    s32 dot_pos = -1;
    for (u32 i = 0; i != length + 1; ++i) {
        // Every at() call re-inlines calcLength(), so the character is looked up again for each
        // use instead of being cached in a local.
        const char c = str.at(i);
        if (c == '.') {
            if (dot_pos != -1)
                break;
            dot_pos = num_digits;
            continue;
        }

        if (str.at(i) < '0')
            break;
        if (str.at(i) > '9')
            break;

        *out = *out * 10.0f + static_cast<f32>(str.at(i) - '0');
        ++num_digits;
    }

    if (dot_pos < 0)
        return;

    const s32 num_fraction_digits = num_digits - dot_pos;
    if (num_fraction_digits < 1)
        return;

    *out *= 1.0f / sead::Mathf::pow(10.0f, static_cast<f32>(num_fraction_digits));
}

// NON_MATCHING: purely codegen differences. Assigning the empty string to the output strings is
// emitted as virtual calls to the assignment operator instead of inlined buffer clears, and the
// register allocation and instruction scheduling of the token loop differ. The logic is identical.
void getRideHorseName(sead::FixedSafeString<64>* out, const sead::SafeString& unit_name) {
    if (unit_name.isEmpty())
        return;

    sead::FixedSafeString<64> name;
    // A second buffer that the original code constructs but never uses.
    sead::FixedSafeString<64> unused_buffer;

    f32 rate = sead::GlobalRandom::instance()->getF32();

    out[0] = sead::SafeString("");
    out[1] = sead::SafeString("");
    out[2] = sead::SafeString("");

    const sead::SafeString delimiter(",");
    const auto end = unit_name.tokenEnd(delimiter);
    auto it = unit_name.tokenBegin(delimiter);
    while (it != end) {
        it.getAndForward(&name);
        if (name.isEmpty())
            break;

        const s32 colon_pos = name.rfindIndex(sead::SafeString(":"));
        f32 value = 0.0f;
        if (colon_pos < 0)
            value = 1.0f;
        else
            parseDecimalFloatString(&value, name.getPart(colon_pos + 1));

        if (rate < value) {
            splitColonSeparatedNames(out, name, colon_pos);
            return;
        }

        rate -= value;
    }

    s32 pos = 0;
    for (s32 i = unit_name.calcLength() - 2; i >= 0; --i) {
        if (unit_name.at(i) == ',') {
            pos = i + 1;
            break;
        }
    }

    name = unit_name.getPart(pos);
    splitColonSeparatedNames(out, name, name.rfindIndex(sead::SafeString(":")));
}

}  // namespace uking
