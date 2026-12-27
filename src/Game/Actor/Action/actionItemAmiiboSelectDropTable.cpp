#include "Game/Actor/Action/actionItemAmiiboSelectDropTable.h"

#include "Game/Amiibo/amiiboUtil.h"

namespace uking::action {

static const sead::SafeString sDropTable012("Item_Amiibo_DropTable_012");
static const sead::SafeString sDropTable013("Item_Amiibo_DropTable_013");
static const sead::SafeString sDropTable014("Item_Amiibo_DropTable_014");
static const sead::SafeString sDropTable015("Item_Amiibo_DropTable_015");

ItemAmiiboSelectDropTable::ItemAmiiboSelectDropTable(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ItemAmiiboSelectDropTable::~ItemAmiiboSelectDropTable() = default;

bool ItemAmiiboSelectDropTable::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ItemAmiiboSelectDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ItemAmiiboSelectDropTable::leave_() {
    ksys::act::ai::Action::leave_();
}

void ItemAmiiboSelectDropTable::loadParams_() {
    getStaticParam(&mTableCommon_s, "TableCommon");
    getStaticParam(&mTableGanondorf_s, "TableGanondorf");
    getStaticParam(&mTableToonLink_s, "TableToonLink");
    getStaticParam(&mTableSheik_s, "TableSheik");
    getStaticParam(&mTableLink_s, "TableLink");
    getStaticParam(&mTableZelda_s, "TableZelda");
    getStaticParam(&mTableWolfLink_s, "TableWolfLink");
    getStaticParam(&mTableGuardian_s, "TableGuardian");
    getStaticParam(&mTableBokoblin_s, "TableBokoblin");
    getStaticParam(&mTableCross_Ganondorf_s, "TableCross_Ganondorf");
    getStaticParam(&mTableCross_ToonLink_s, "TableCross_ToonLink");
    getStaticParam(&mTableCross_Sheik_s, "TableCross_Sheik");
    getStaticParam(&mTableCross_Link_s, "TableCross_Link");
    getStaticParam(&mTableCross_Zelda_s, "TableCross_Zelda");
    getStaticParam(&mTableKing_WolfLink_s, "TableKing_WolfLink");
    getStaticParam(&mTableKing_Link_Bow_s, "TableKing_Link_Bow");
    getStaticParam(&mTableKing_Link_Horse_s, "TableKing_Link_Horse");
    getStaticParam(&mTableKing_Zelda_Doctor_s, "TableKing_Zelda_Doctor");
    getStaticParam(&mTableKing_Guardian_s, "TableKing_Guardian");
    getStaticParam(&mTableKing_Bokoblin_s, "TableKing_Bokoblin");
    getStaticParam(&mTableKing30th_Link_Ocarina_s, "TableKing30th_Link_Ocarina");
    getStaticParam(&mTableKing30th_Link_Majora_s, "TableKing30th_Link_Majora");
    getStaticParam(&mTableKing30th_Link_Takt_s, "TableKing30th_Link_Takt");
    getStaticParam(&mTableKing30th_Zelda_Takt_s, "TableKing30th_Zelda_Takt");
    getStaticParam(&mTableKing30th_Link_Twilight_s, "TableKing30th_Link_Twilight");
    getStaticParam(&mTableKing30th_Link_Skyward_s, "TableKing30th_Link_Skyward");
    getStaticParam(&mTableKing30th_Link_Dot_s, "TableKing30th_Link_Dot");
    getMapUnitParam(&mAmiiboCharacterId_m, "AmiiboCharacterId");
    getMapUnitParam(&mAmiiboNumberingId_m, "AmiiboNumberingId");
}

void ItemAmiiboSelectDropTable::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the compiler swaps the stack slots for the character argument and the series
// result of amiiboCharacterIdToSeriesIndex. All figure and variant checks are unchanged.
sead::SafeString
ItemAmiiboSelectDropTable::getDropTableNameForAmiibo(AmiiboCharacterId character_id,
                                                     AmiiboId amiibo_id) const {
    // A specific figure takes precedence over the character and its series.
    switch (amiibo_id.value()) {
    case 0x4:
        return mTableCross_Link_s;
    case 0xe:
        return mTableCross_Zelda_s;
    case 0x16:
        return mTableCross_ToonLink_s;
    case 0x17:
        return mTableCross_Sheik_s;
    case 0x1b:
        return mTableCross_Ganondorf_s;
    case 0x24f:
        return mTableKing_WolfLink_s;
    case 0x34b:
        return mTableKing30th_Link_Ocarina_s;
    case 0x34c:
        return mTableKing30th_Link_Majora_s;
    case 0x34d:
        return mTableKing30th_Link_Twilight_s;
    case 0x34e:
        return mTableKing30th_Link_Skyward_s;
    case 0x34f:
        return mTableKing30th_Link_Dot_s;
    case 0x350:
        return mTableKing30th_Link_Takt_s;
    case 0x352:
        return mTableKing30th_Zelda_Takt_s;
    case 0x353:
        return mTableKing_Link_Bow_s;
    case 0x354:
        return mTableKing_Link_Horse_s;
    case 0x355:
        return mTableKing_Guardian_s;
    case 0x356:
        return mTableKing_Zelda_Doctor_s;
    case 0x358:
        return sDropTable012;
    case 0x359:
        return sDropTable015;
    case 0x35a:
        return sDropTable014;
    case 0x35b:
        return sDropTable013;
    case 0x35c:
        return mTableKing_Bokoblin_s;
    }

    switch (amiiboCharacterIdToSeriesIndex(character_id.value()).value()) {
    case AmiiboSeriesId::LinkToonLink:
        if (character_id.value() == AmiiboCharacterId::ToonLink)
            return mTableToonLink_s;
        return mTableLink_s;
    case AmiiboSeriesId::ZeldaSheik:
        if (character_id.value() == AmiiboCharacterId::Sheik)
            return mTableSheik_s;
        return mTableZelda_s;
    case AmiiboSeriesId::Ganondorf:
        return mTableGanondorf_s;
    case AmiiboSeriesId::WolfLink:
        return mTableWolfLink_s;
    case AmiiboSeriesId::Amiibo012:
        return sDropTable012;
    // Series 0x106 and 0x108 use the opposite table numbers from their enum names.
    case AmiiboSeriesId::Amiibo013:
        return sDropTable015;
    case AmiiboSeriesId::Amiibo014:
        return sDropTable014;
    case AmiiboSeriesId::Amiibo015:
        return sDropTable013;
    case AmiiboSeriesId::Guardian:
        return mTableGuardian_s;
    case AmiiboSeriesId::Bokoblin:
        return mTableBokoblin_s;
    default:
        return mTableCommon_s;
    }
}

}  // namespace uking::action
