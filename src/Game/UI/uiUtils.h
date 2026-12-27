#pragma once

#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <time/seadCalendarTime.h>
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiArmorInfo.h"
#include "Game/UI/uiCookEffectDisplayInfo.h"
#include "Game/UI/uiDropMaterialList.h"
#include "Game/UI/uiDungeonMapState.h"
#include "Game/UI/uiRuneAppDisplayInfo.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {
enum class CreateEquipmentSlot : u8;
class NpcShopData;
class Player;
}  // namespace uking::act

namespace uking {
struct HorseColorInfo;
}

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace ksys::frm {
class SeadController;
}

namespace ksys::qst {
class Quest;
}

namespace ksys::ui {
class Control;
}

namespace eui {
class Animator;
class CapturePane;
class ControlBase;
class LayoutEx;
class MessageString;
class PictureEx;
class Screen;
class TraceGaugeControl;
}  // namespace eui

namespace uking::ui {

/// @return whether the rune with the given UI index has been obtained.
/// The body (0x7100a9cf44) has not been decompiled yet; only its signature is known.
bool checkIsGetRune(s32 rune, bool debug = false);

class HeartGauge;
class HeartGaugeState;
class MainScreenTempMeterPart;
class MapAppDataMgr;
class ScreenMainScreen3D;

/// @return whether the main HUD screen is turned on.
/// The body (0x7100aa8fc4) has not been decompiled yet; only its signature is known.
bool getMainScreenOnOff();

/// @return whether the extra stamina gauge is displayed. The body (0x71009452c4) has not been
/// decompiled yet; only its signature is known.
bool getStaminaGaugeDisplayExFlag();

/// @return the player's stamina. The body (0x7100a9b6d0) has not been decompiled yet; only its
/// signature is known.
f32 getUiStamina();

/// @return the player's extra stamina. The body (0x7100a9b710) has not been decompiled yet; only
/// its signature is known.
f32 getUiExtraStamina();

/// @return the temperature the player is currently exposed to.
/// The body (0x7100a9d7cc) has not been decompiled yet; only its signature is known.
f32 getTempMgrTemperature();

/// Updates the attention cursor and the attention of the shop item the player is pointing at.
/// The body (0x7100a15890) has not been decompiled yet; only its signature is known.
void updateShopItemBuyAttention(ScreenMainScreen3D* screen);

/// Draws the outline of a rectangle in the given screen.
void drawDebugRectLines(const sead::Vector4f& rect, eui::Screen* screen, const sead::Color4f& color,
                        bool a, bool b, bool c);

/// Formats the given position into @a text and does nothing else. Used by the debug drawing
/// helpers when nothing should actually be drawn.
void debugDrawNoOp(sead::BufferedSafeString* text, const sead::Vector2f& pos,
                   const sead::Color4f& color, const char* format, f32 scale, ...);

/// Draws a point marker at the given position in the given screen.
void drawDebugPointCoords(const sead::Vector2f& pos, eui::Screen* screen,
                          const sead::Color4f& color, bool a, bool b, const sead::Vector2f& size,
                          f32 x, f32 y);

/// Points the map icon of the remains at @a actor at that actor, so that the icon's state follows
/// the divine beast the remains belong to.
/// The body (0x7100a9a644) has not been decompiled yet; only its signature is known.
void setRemainsMapIconActor(ksys::act::Actor* actor);

/// Resets the map state of the divine beast remains.
/// The body (0x7100a9d748) has not been decompiled yet; only its signature is known.
void resetRemainsMapState();

/// Returns the heap used for temporary UI allocations.
sead::Heap* getHeap();

/// @return the current frame rate, or 30 if the game's frame rate can not be read.
/// The body (0x7100aa946c) has not been decompiled yet; only its signature is known.
u32 getVfrFrameRateOr30();

/// Enables or disables the render layer with the given index.
void setRenderLayerEnabled(s32 layer, bool enabled);

/// @return the game controller registered with the screen's UI input wrapper, or null.
/// The body (0x71010aa9d0) has not been decompiled yet; only its signature is known.
ksys::frm::SeadController* getActiveControlIfAny(eui::Screen* screen);

/// Returns whether the given active event name belongs to an NPC or horse god that must keep its
/// models loaded.
/// The body (0x7100aa8350) has not been decompiled yet; only its signature is known.
bool isStableNpcOrHorseGodActor(const sead::SafeString& event_name);

/// Looks up the name of the dungeon that contains the given position and writes it to @a name.
/// Returns whether a dungeon was found within @a radius of the position.
/// The body (0x7100a9f53c) has not been decompiled yet; only its signature is known.
bool findDungeonNameForPositionImpl(sead::SafeString& name, const sead::Vector3f& pos, f32 radius);

/// Re-evaluates whether the player is in a dungeon and updates the UI manager accordingly.
/// The body (0x7100a9e2c4) has not been decompiled yet; only its signature is known.
void uiManagerUpdateIsDungeon();

/// Tells the UI that the item of the currently shown "get item" demo could not be added to the
/// pouch, so the demo should mark the pouch as invalid.
/// The body (0x7100a9b2ac) has not been decompiled yet; only its signature is known.
void setGetDemoInvalidOpenPouchMaybe();

/// Overrides the item name that the "get item" demo message screen shows.
/// The body (0x7100a9b2f0) has not been decompiled yet; only its signature is known.
void setMessageGetNameString(const sead::SafeString& name);

/// Opens the item menu screen for the given @a menu_type.
/// The body (0x7100a9ebb8) has not been decompiled yet; only its signature is known.
void openItemMenu(s32 menu_type);

/// @return whether the "map open" demo has finished playing.
/// The body (0x7100a9a3f8) has not been decompiled yet; only its signature is known.
bool isMapOpenDemoFinished();

/// Opens the map screen centred on @a world_pos at the given @a scale_level.
/// The body (0x7100a9a21c) has not been decompiled yet; only its signature is known.
void openMapAtPosition(const sead::Vector3f& world_pos, s32 scale_level);

/// Shows the item download demo screen for the item with the given @a type.
/// The body (0x7100a9ec04) has not been decompiled yet; only its signature is known.
bool openItemDownloadDemo(s32 type, bool is_equip, bool is_power_up, bool is_player_close,
                          bool flag);

/// Returns whether the item download demo screen is ready to be closed.
/// The body (0x7100a9ecbc) has not been decompiled yet; only its signature is known.
bool isItemDownloadDemoReadyMaybe();

/// Returns whether the item download demo screen is open.
/// The body (0x7100a9ebec) has not been decompiled yet; only its signature is known.
bool isItemDownloadDemoScreenOpen();

/// Opens the item pickup screen for the item with the given @a name.
/// The body (0x7100a963c0) has not been decompiled yet; only its signature is known.
bool openPickUpScreenWithName(const sead::SafeString& name, s32 num);

/// Opens the item pickup screen for @a actor.
/// The body (0x7100a96490) has not been decompiled yet; only its signature is known.
void openPickUpScreen(ksys::act::Actor* actor);

/// Opens the porch (cooking pot) menu for the given @a category.
/// The body (0x7100a9e584) has not been decompiled yet; only its signature is known.
void openPorchWithCategory(s32 category);

/// Opens the porch (cooking pot) menu for the given @a stock_type.
/// The body (0x7100a9e5f8) has not been decompiled yet; only its signature is known.
void openPorchWithStockType(s32 stock_type);

/// @return whether the pause menu screen is not closed yet.
/// The body (0x7100a9e660) has not been decompiled yet; only its signature is known.
bool isPauseMenuScreenNotClosed();

/// Opens the pouch screen that adds stock for the given @a type.
/// The body (0x7100a9e6b0) has not been decompiled yet; only its signature is known.
void openPouchAddStockNum(s32 type);

/// @return whether the pouch add stock num screen can be opened.
/// The body (0x7100a9e864) has not been decompiled yet; only its signature is known.
bool canOpenPouchAddStockNum();

/// Opens the "thanks for playing" (E3) screen.
/// The body (0x7100a9f8b0) has not been decompiled yet; only its signature is known.
void openThanksScreen();

/// @return whether the "thanks for playing" (E3) screen is opened.
/// The body (0x7100a9f91c) has not been decompiled yet; only its signature is known.
bool isThanksScreenOpened();

/// Tells the tool that the item download it was waiting for has ended.
/// The body (0x71009fd6c0) has not been decompiled yet; only its signature is known.
void notifyAppToolDownloadEnd();

/// Requests the album to start downloading.
/// The body (0x7100a9f0cc) has not been decompiled yet; only its signature is known.
void startAlbumDownload();

/// @return whether the album download has finished.
/// The body (0x7100a9f104) has not been decompiled yet; only its signature is known.
bool isAlbumDownloadDone();

/// Shows the info overlay with the given message id.
/// The body (0x7100a95918) has not been decompiled yet; only its signature is known.
void showInfoOverlay(s32 id);

/// Requests the "do command" screen to run the given @a command.
/// The body (0x7100a95f5c) has not been decompiled yet; only its signature is known.
void requestDoCommand(s32 command);

/// Requests the pop-up help screen of the given @a help_type to be shown.
/// The body (0x7100a95dc4) has not been decompiled yet; only its signature is known.
void requestOpenPopUpHelp(s32 help_type);

/// Returns @a player if it is non-null, or the current player actor otherwise.
act::Player* getPlayerActor(act::Player* player);

/// @return the value of the runtime tip flag with the given index.
/// The body (0x7100a26bac) has not been decompiled yet; only its signature is known.
bool getRuntimeTipFlag(s32 index);

/// Shows the runtime tip with the given @a id, unless it is already shown.
/// The body (0x7100a95d04) has not been decompiled yet; only its signature is known.
void showRuntimeTip(s32 id);

/// @return the value of the control guide game-data flag with the given index.
/// The body (0x71010a7c00) has not been decompiled yet; only its signature is known.
bool getControlGuideFlag(s32 index);

enum class EquipmentSlot;
enum class PouchItemType;
class ItemSpIconListPart;
class MessageGetGearPart;
class PouchItem;
class ScreenEx;
class SheikSensorGaugeState;

struct WeaponStats {
    int durability{};
    /// Attack power (for offensive weapons) or guard power (for shields).
    int power{};
    act::WeaponModifierInfo modifier{};
    /// Bow modifier value ("add value") or 0 for weapons that are not bows.
    int bow_add_value{};
};

bool isMasterSwordItem(const PouchItem& item);

int getItemHitPointRecover(const sead::SafeString& name);

/// Fills in the name of the actor that the Master Sword's icon should use for the given item.
/// The body (0x7100aa4354) has not been decompiled yet; only its signature is known.
void getMasterSwordIconActorName(const PouchItem& item, sead::SafeString& out);

void getWeaponStats(const PouchItem& item, WeaponStats* stats);
int getBowActorInfoAddValue(const sead::SafeString& name);

/// @return the attack power of the weapon or the guard power of the shield with the given name.
int getItemAttackOrGuardPower(const sead::SafeString& name, bool is_shield);

/// Fills in the stats of the armour with the given name.
void getArmorInfo(const sead::SafeString& name, ArmorInfo* info);

/// Fills in the bonus effect flags of the armour set with the given name.
/// The body (0x7100aa6040) has not been decompiled yet; only its signature is known.
void getArmorSetBonusFlags(s32* out_flags, const sead::SafeString& set_name);

/// Writes the localized name of the set bonus of @a set_name into the @a widget_name text box of
/// @a layout. @return whether a name was found.
/// The body (0x7100aa6450) has not been decompiled yet; only its signature is known.
bool setArmorSetBonusNameText(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                              const s32* flags);

/// @return the icon index the given bonus effect uses, or -1 if it has no icon.
/// The body (0x7100aa4a2c) has not been decompiled yet; only its signature is known.
s32 getBonusEffectIconIndex(s32 bonus_id);

/// Shows or hides @a control and, when it is shown, synchronizes its animators with the animators
/// of @a source.
/// The body (0x7100aa1cdc) has not been decompiled yet; only its signature is known.
void setControlVisibleAndSyncAnimator(ksys::ui::Control* control, ksys::ui::Control* source,
                                      bool visible);

int getWeaponInventoryLife(const sead::SafeString& name);
bool isMasterSwordActorName(const sead::SafeString& name);

bool isOneHitObliteratorActorName(const sead::SafeString& name);
int getItemGeneralLife(const char* name);

/// Returns the number of downloadable items (Sheikah Slate runes) the player has obtained.
int getDownloadItemNum();

void addItemForDebug(const sead::SafeString& name, int value);

void setShowCheckPoint(s32 icon_type, const sead::SafeString& counter_name);
void setShowFlyDistance(const sead::SafeString& distance);
void setShowGolfCount(const sead::SafeString& counter_name);
void setShowRaceResult(s32 result_type);

int countCookResultsCheck(const sead::SafeString& name, s32 effect_type);
int countCookResultsAllOk(const sead::SafeString& name);

act::CreateEquipmentSlot getCreateEquipmentSlot(ui::PouchItemType type);
ui::EquipmentSlot getEquipmentSlot(act::CreateEquipmentSlot slot);
bool createEquipmentFromItem(const ui::PouchItem* item, const sead::SafeString& caller);

/// Fills in the localized name of the given item.
/// @return whether a localized name was found.
/// The body (0x7100aa2bdc) has not been decompiled yet; only its signature is known.
bool getItemNameMessage(const sead::SafeString& name, eui::MessageString& out);

/// Fills in the localized description of the given item.
/// @return the result of the message lookup: 0 if the description was found, non-zero if a
/// fallback message was stored instead.
/// The body (0x7100aa2e08) has not been decompiled yet; only its signature is known.
s32 getItemDescriptionMessage(const sead::SafeString& name, eui::MessageString& out);

/// Looks up the message with id @a id in @a message_set and stores it in @a out.
/// The body (0x7100aa248c) has not been decompiled yet; only its signature is known.
s32 getMessage(const sead::SafeString& message_set, const sead::SafeString& id,
               eui::MessageString& out);

/// Formats the date and time of @a time as a localized string and stores it in @a out.
/// The body (0x7100a9e034) has not been decompiled yet; only its signature is known.
void formatDate(const sead::CalendarTime& time, sead::FixedSafeString<128>& out);

/// Stores the localized location marker for the map or dungeon name @a name in @a out.
/// The body (0x7100aa3294) has not been decompiled yet; only its signature is known.
void getLocationMarker(const sead::SafeString& name, eui::MessageString& out);

/// @return whether the E3/RID demo is running and its 28-mode flag is set.
/// The body (0x7100aa0730) has not been decompiled yet; only its signature is known.
bool isRIDDemoAnd28IsOne();

/// Writes the Sheikah Sensor's item message ids for @a mode to @a out.
/// The original function ignores its leading argument.
/// The body (0x71009c1a9c) has not been decompiled yet; only its signature is known.
void getSheikSensorItemMessageIds(void*, s32 mode, sead::FixedSafeString<256>* out);

/// Builds the icon path ("...bitemico") for the given item.
void makeItemIconPath(const sead::SafeString& name, sead::BufferedSafeString* path, s32 index);

/// Derives the item name shown by the "get item" window from the base name that the "get item"
/// demo stored. @return whether a name was found.
/// The body (0x7100aa29c4) has not been decompiled yet; only its signature is known.
void getItemMessageBaseName(const sead::SafeString& base_name, sead::BufferedSafeString* out);

/// @return the index of the hero soul item named @a name, or -1 if it is not a hero soul.
/// The body (0x7100aa46f0) has not been decompiled yet; only its signature is known.
s32 findHeroSoulItemIndex(const sead::SafeString& name);

/// @return the icon index that is shown for the hero soul item with the given @a index, or -1.
/// The body (0x7100a25474) has not been decompiled yet; only its signature is known.
s32 getMessageGetCollectIconIndex(s32 index);

/// @return whether @a name is the One-Hit Obliterator, and writes the life value that should be
/// displayed for it to @a out.
/// The body (0x7100a9fc20) has not been decompiled yet; only its signature is known.
bool getOneHitObliteratorDisplayLife(const sead::SafeString& name, s32* out, bool flag);

/// Shows the cooking effect icons and gauge of @a part for @a info.
/// The body (0x71009b1148) has not been decompiled yet; only its signature is known.
void setCookEffectInfoWithGauge(MessageGetGearPart* part, const CookEffectDisplayInfo& info);

/// @return whether any equipment change flag has been set.
/// The body (0x7100a9ba48) has not been decompiled yet; only its signature is known.
bool hasAnyEquipChangedFlag();

/// Tells the "get item" demo that the pouch is invalid, so its next open is cancelled.
/// The body (0x7100a9b2d0) has not been decompiled yet; only its signature is known.
void resetGetDemoInvalidOpenPouch();

/// @return whether the Divine Beast clear-seal counter is being shown by the "get item" demo.
/// The body (0x7100a9760c) has not been decompiled yet; only its signature is known.
bool isDungeonClearSealNumInGetDemoMode();
/// Opens the Divine Beast clear-seal counter screen.
/// The body (0x7100a9732c) has not been decompiled yet; only its signature is known.
void openDungeonClearSealNumScreen();
/// @return whether the Korok seed counter is being shown by the "get item" demo.
/// The body (0x7100a97198) has not been decompiled yet; only its signature is known.
bool isKorokNutsNumInGetDemoMode();
/// Opens the Korok seed counter screen.
/// The body (0x7100a96eb8) has not been decompiled yet; only its signature is known.
void openKorokNutsNumScreen();
/// @return whether the hero-seal counter for @a relic_pattern is being shown by the "get item"
/// demo.
/// The body (0x7100a97ddc) has not been decompiled yet; only its signature is known.
bool isHeroSealNumInGetDemoMode(s32 relic_pattern);
/// Opens the hero-seal counter screen for @a relic_pattern.
/// The body (0x7100a97860) has not been decompiled yet; only its signature is known.
void openHeroSealNumScreen(s32 relic_pattern);
/// @return whether the Divine Beast clear-seal counter screen is still busy.
/// The body (0x7100a973e0) has not been decompiled yet; only its signature is known.
bool isDungeonClearSealNumScreenBusy();
/// @return whether the Korok seed counter screen is still busy.
/// The body (0x7100a96f6c) has not been decompiled yet; only its signature is known.
bool isKorokNutsNumScreenBusy();

/// Builds the icon path ("...bitemico") for the given pouch item.
void makePouchItemIconPath(const PouchItem* item, sead::BufferedSafeString* path);

/// Assigns the glyph text of @a icon to the button widget with the given name.
void setButtonIconGlyphText(eui::LayoutEx* layout, const sead::SafeString& name, s32 frame);

/// Assigns a localized message to the widget with the given id.
void setWidgetString_0(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                       const eui::MessageString& message);

/// Converts @p text to UTF-16 and assigns it to the widget with the given id.
void setWidgetString(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                     const sead::SafeString& text);

/// Assigns @p value to the number or time widget with the given id.
/// The body (0x7100aa3914) has not been decompiled yet; only its signature is known.
void setWidgetNumberOrTimeString(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                                 s32 mode, s32 value, s32 limit);

/// Assigns the UTF-8 @p text to the widget with the given id.
/// The body (0x7100aa275c) has not been decompiled yet; only its signature is known.
void setLayoutPaneTextFromUtf8(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                               const char* text);

/// Casts @a pane to a PictureEx if it is one, or returns nullptr otherwise.
/// The body (0x71009af838) has not been decompiled yet; only its signature is known.
eui::PictureEx* castToPictureEx(nn::ui2d::Pane* pane);

/// Sets the frame of @a animator from the number at the end of @a name.
/// The body (0x7100a50750) has not been decompiled yet; only its signature is known.
void setAnimFrameFromNameSuffixNumber(const sead::SafeString& mane_name, eui::Animator* animator,
                                      const sead::SafeString& name);

class ScreenShopHorse;

/// Initialises @a info's colours and texture names to their defaults.
/// The body (0x7100a5090c) has not been decompiled yet; only its signature is known.
void initHorseColorInfoDefaults(HorseColorInfo* info);

/// Applies the mane colour to the hair material of @a screen.
/// The body (0x7100a510f4) has not been decompiled yet; only its signature is known.
void setShopHorseManeColorMaybe(ScreenShopHorse* screen, f32 r, f32 g, f32 b, f32 a);

/// Formats @p value as the special attack power marker into @p out.
/// @return whether @p value is a special attack power value.
bool formatSpecialAttackPower(s32 value, sead::BufferedSafeString* out);

/// @return how much heat (in degrees) the currently equipped armour can resist.
f32 getResistHotVal(s32 level);

/// @return how much cold (in degrees) the currently equipped armour can resist.
f32 getResistColdVal(s32 level);

/// Fills in the heat and cold resistance levels granted by the currently equipped armour.
/// The body (0x7100a9b770) has not been decompiled yet; only its signature is known.
void getArmorResistLevels(s32* heat_level, s32* cold_level);

/// Sets the player state shown by the environment gauge of @a part.
/// The body (0x71009c9540) has not been decompiled yet; only its signature is known.
void envGaugeSetPlayerState(MainScreenTempMeterPart* part, s32 state);

/// Sets the heat/cold indicator shown by the environment gauge of @a part.
/// The body (0x71009c9554) has not been decompiled yet; only its signature is known.
void envGaugeSetHotColdIndicator(MainScreenTempMeterPart* part, s32 indicator);

/// @return the temperature shown for the item with the given name when it is previewed.
/// The body (0x7100aa9184) has not been decompiled yet; only its signature is known.
f32 getTemperatureForItemPreviewMaybe(const sead::SafeString& name);

/// Requests the environment gauge of @a part to appear.
/// The body (0x71009c9580) has not been decompiled yet; only its signature is known.
void envGaugeRequestAppear(MainScreenTempMeterPart* part);

/// Looks up the icon frame for the given weapon/armor bonus and stores it in @p frame.
/// The body (0x7100aa4a4c) has not been decompiled yet; only its signature is known.
bool getBonusIconFrame(s32 bonus_id, f32* frame);

/// Looks up the localized name of the given weapon/armor bonus.
/// The body (0x7100aa69b4) has not been decompiled yet; only its signature is known.
void getBonusName(s32 bonus_id, eui::MessageString& name);

/// Computes @p value as a fraction of @p max and stores the result in @p out.
/// The body (0x7100aa8fcc) has not been decompiled yet; only its signature is known.
void calcGaugePercent(f32 value, f32 max, f32* out);

/// Collects the drop materials of the actor with the given name into @a out.
/// The body (0x7100aa7d6c) has not been decompiled yet; only its signature is known.
void collectDropMaterials(DropMaterialList& out, const sead::SafeString& actor_name, bool flag);

/// Looks up the localized location name of the given map area.
/// @return whether a localized name was found.
/// The body (0x7100aa30ac) has not been decompiled yet; only its signature is known.
s32 getMapAreaLocationString(const sead::SafeString& location, eui::MessageString& out);

/// Returns the gauge control that the given parts layout describes.
/// The body (0x71009f4ae8) has not been decompiled yet; only its signature is known.
eui::TraceGaugeControl* findControlByLayoutTyped(ScreenEx* screen, eui::LayoutEx* layout);

/// Looks up the control with the given name in @a screen and returns it if it is of type T.
/// The body (0x7100a193bc) has not been decompiled yet; only its signature is known.
template <typename T>
T* findControlByNameTyped(ScreenEx* screen, const char* name);

/// Looks up the control with the given name in the parts layout @a parent in @a screen and returns
/// it if it is of type T. The body (0x7100a192ec) has not been decompiled yet.
template <typename T>
T* findControlWithParentLayoutTyped(ScreenEx* screen, const char* name, const char* parent);

/// Looks up the align pane with the given name in the given layout.
/// The body (0x71009b0b44) has not been decompiled yet; only its signature is known.
nn::ui2d::Pane* findAlignPaneByNameMaybe(eui::LayoutEx* layout, const char* name);

/// @return whether the Sheik Sensor is available. The original ignores @a state.
/// The body (0x710096828c) has not been decompiled yet; only its signature is known.
bool isSheikSensorAvailableGlobal(const SheikSensorGaugeState* state);

/// @return whether the Sheik Sensor's search is enabled. The original ignores @a state.
/// The body (0x71009682b4) has not been decompiled yet; only its signature is known.
bool isSheikSensorSearchEnabledGlobal(const SheikSensorGaugeState* state);

/// @return whether the Sheik Sensor currently has a target set. The original ignores @a mgr and
/// reads the gauge state instead.
/// The body (0x71009674e8) has not been decompiled yet; only its signature is known.
bool isSheikSensorTargetSet(MapAppDataMgr* mgr);

/// Shows the runtime tip of the given @a type.
/// The body (0x7100a95d04) has not been decompiled yet; only its signature is known.
void showRuntimeTip(s32 type);

/// Updates the cooking-effect icons and text of @a part from @a info.
/// The body (0x71009b1d74) has not been decompiled yet; only its signature is known.
void setCookEffectInfoPart(ItemSpIconListPart* part, const CookEffectDisplayInfo& info);

/// Starts closing the parts layout that @a part was built from.
/// The body (0x71009b2010) has not been decompiled yet; only its signature is known.
void requestPartLayoutClose(ItemSpIconListPart* part);

/// Moves @p value towards @p target, limited by the frame delta of @p screen.
f32 approachFloatByFrameRate(ScreenEx* screen, f32* value, f32 target, f32 speed, f32 max_step,
                             f32 tolerance);

/// Moves the two components of @p value towards @p target, limited by the frame delta of
/// @p screen.
/// The body (0x7100aa21f4) has not been decompiled yet; only its signature is known.
void approachVec2ByFrameRate(ScreenEx* screen, sead::Vector2f* value, const sead::Vector2f& target,
                             f32 speed, f32 max_step, f32 tolerance);

/// Opens @a layout if it is closed, then synchronises its loop animation with the loop
/// animation of @a other, if any.
/// The body (0x7100aa1d5c) has not been decompiled yet; only its signature is known.
void openLayoutAndSyncAnim(eui::LayoutEx* layout, eui::LayoutEx* other, bool flag);

/// Returns the effective attack power of the given weapon (including any bonuses).
s32 getWeaponEffectiveAttackPower(const PouchItem* item);

/// @return the stat the UI shows for the weapon the accessor points at: the guard power of a
/// shield, and the attack power of the other weapon types (scaled for bows).
/// The body (0x7100aa7b1c) has not been decompiled yet; only its signature is known.
s32 getWeaponStatValueForUi(const ksys::act::ActorLinkConstDataAccess& accessor,
                            PouchItemType type);

/// @return the result of the game over screen, or 6 if the screen is not open.
int getGameOverScreenResult();

/// Closes the game over screen if it is open and not currently opening.
/// @return whether the screen was closed.
/// The body (0x7100a96688) has not been decompiled yet; only its signature is known.
bool closeGameOverScreenIfNotOpening();

/// Opens the game over screen.
/// The body (0x7100a96614) has not been decompiled yet; only its signature is known.
void openGameOverScreen();

/// @return whether the game over screen's background has faded in completely.
/// The body (0x7100a96740) has not been decompiled yet; only its signature is known.
bool isGameOverBgFullyOpaque();

/// @return whether the game over screen has finished opening.
/// The body (0x7100a967f8) has not been decompiled yet; only its signature is known.
bool isGameOverScreenFinished();

/// @return whether the player can place a map pin.
bool canPlaceMapPin();

/// Looks up the map marker id that matches @p name and stores it in @p id.
/// @return whether a marker with that name exists.
bool findMapMarkerIdByName(const sead::SafeString& name, s32* id);

/// @return the state of the master sword held by the player (1 if not obtained, 2 if in its true
/// form, 0 otherwise).
int getMasterSwordState(const PouchItem* item);

/// @return the picture book category that the given photo actor name belongs to.
int getPictureBookCategoryFromPhotoName(const sead::SafeString& photo_name);

/// @return the number of vacant slots that the picture book has for the given category,
/// or 0 if the category is invalid.
int getPictureBookVacancy(int category);

/// @return the number of picture book entries of the given category that are registered but
/// have not been saved yet.
int countUnregisteredPictureBookEntries(int category);

/// @return whether there is room to add (or remove) the given number of the item.
bool checkWeaponFreeSlotImpl(const sead::SafeString& name, int count);

/// Starts the heart gauge's "life up" demo.
void startHeartGaugeLifeUpDemo();

/// Toggles the display of the heart gauge.
/// The body (0x7100a94b70) has not been decompiled yet; only its signature is known.
void setHeartGaugeDisplayed(bool display);

/// @return whether the heart gauge's "life up" demo is still playing.
/// The body (0x7100a94ac8) has not been decompiled yet; only its signature is known.
bool isHeartGaugeDemoPlaying();

/// @return whether the main HUD screen's 3D gauge-up demo is still playing.
/// The body (0x7100a94e08) has not been decompiled yet; only its signature is known.
bool isMainScreen3DGaugeUpDemoPlaying();

/// Makes the heart gauge's life-up animation move to the screen center.
/// The body (0x7100a94b90) has not been decompiled yet; only its signature is known.
void setHeartGaugeMoveCenter();

/// Updates the displayed life and maximum life values.
/// The body (0x7100a9b468) has not been decompiled yet; only its signature is known.
void updateLifeAndMaxLife(s32 life, s32 max_life);

/// @return the maximum life cached by the UI manager, in quarter hearts.
s32 getUiMaxLife();

/// @return the given life value (in quarter hearts) as a heart count.
f32 lifeToHeartCount(s32 life);

/// @return the number of hearts that the given life value (in quarter hearts) fills, rounding up.
s32 calcHeartCountFromQuarterLife(u32 life);

/// Plays the heart gauge's pinch animation from the beginning.
void playHeartGaugePinchAnim(HeartGauge* gauge);

/// Clears the preview flags of @a state unless the gauge is highlighted.
void clearHeartGaugePreviewFlagsMaybe(HeartGaugeState* state);

/// Syncs @a state with the live life values if a preview is active.
/// @return whether a preview was active.
bool syncHeartGaugeIfPreviewActiveMaybe(HeartGaugeState* state);

/// Computes the previewed life gain (@a life_gain) and extra-life gain (@a extra_life_gain) of
/// @a state and stores them in its preview fields.
void calcLifeGainPreview(HeartGaugeState* state, s32 life_gain, u32 extra_life_gain);

/// Clamps @a life_gain so that the extra life of @a state does not exceed 30 hearts.
s32 clampExtraLifeGain(HeartGaugeState* state, u32 life_gain);

/// 0x7100a96310: returns the actor ID currently shown by the main screen gauge, if any.
u32 getMainScreenGaugeActorIdMaybe();

/// Returns the display text for the given weather type.
/// The body (0x71009ca36c) has not been decompiled yet; only its signature is known.
const char* getWeatherTypeEnumText(u32 weather_type);

/// Finds the pane with the given name inside the layout.
nn::ui2d::Pane* findPaneByName(eui::LayoutEx* layout, const char* name);

/// Finds the capture pane with the given name inside the layout.
/// The body (0x7100945b38) has not been decompiled yet; only its signature is known.
eui::CapturePane* findPaneByNameAndCast(eui::LayoutEx* layout, const sead::SafeString& name);

/// Fills in the display info for the rune app with the given index.
void getRuneAppDisplayInfo(s32 index, RuneAppDisplayInfo* info, s32 flag);

/// Fills in the display info for the rune app in the given slot.
/// @return false if the slot is invalid.
bool getRuneAppDisplayInfoBySlot(s32 slot, RuneAppDisplayInfo* info, s32 flag);

/// @return whether the UI state with the given ID is active.
bool isUiStateIdActive(s32 id);

/// @return whether the Sheikah Slate camera (selfie) mode is active.
bool isSheikahCameraModeActive();

/// @return whether the player is not on the main map. The original implementation always returns
/// false; the body (0x7100a9bfa8) has not been decompiled yet.
bool return0();

/// @return whether the rune selected in the rune manager matches the given item (rune) type.
bool isSelectedRuneEqualToItemType(s32 type, const void* arg = nullptr);

/// @return whether the rune with the given type can currently be activated by @a player.
bool canActivateRune(s32 rune, uking::act::Player* player);

/// @return whether the dungeon rotation input is set to rotate left.
bool isDungeonRotationLeft();
/// @return whether the dungeon rotation input is set to rotate right.
bool isDungeonRotationRight();
/// @return whether the dungeon rotation input is set to rotate horizontally.
bool isDungeonRotationHorizontal();
/// Sets the dungeon rotation angle from the given Euler angles (in radians).
void setDungeonRotationAngle(f32 x, f32 y, f32 z);

/// Sets the dungeon rotation angle from the given angles (in radians).
void setDungeonRotationAngle(f32 x, f32 y);

/// Copies the ten dungeon rotation level angles (in radians) into the dungeon map state.
void setDungeonRotationLevels(const f32* levels);

/// @return the current rotation state of the dungeon map.
s32 getDungeonRotationState();

/// Consumes the pending rotation request of the given dungeon rotate part, if there is one.
/// @param part the id of the rotating part in the dungeon map state; the drums of the
/// remains-electric dungeon are the parts 0x18, 0x19 and 0x1a.
/// The body (0x7100a9d2d0) has not been decompiled yet; only its signature is known.
bool consumeDungeonRotateRequest(s32 part);

/// @return whether the target rotation of the given dungeon rotate part is 0 quarter turns.
/// The body (0x7100a9d308) has not been decompiled yet; only its signature is known.
bool isDungeonRotateTarget0(s32 part);
/// @return whether the target rotation of the given dungeon rotate part is 1 quarter turn
/// clockwise, i.e. -90 degrees.
/// The body (0x7100a9d3bc) has not been decompiled yet; only its signature is known.
bool isDungeonRotateTarget1(s32 part);
/// @return whether the target rotation of the given dungeon rotate part is 2 quarter turns
/// clockwise, i.e. 180 degrees.
/// The body (0x7100a9d380) has not been decompiled yet; only its signature is known.
bool isDungeonRotateTarget2(s32 part);
/// @return whether the target rotation of the given dungeon rotate part is 3 quarter turns
/// clockwise, i.e. 90 degrees.
/// The body (0x7100a9d344) has not been decompiled yet; only its signature is known.
bool isDungeonRotateTarget3(s32 part);

/// @return whether the dungeon rotation input requests rotating to 90 degrees.
bool isDungeonRotationTo90();
/// @return whether the dungeon rotation input requests rotating to 0 degrees.
bool isDungeonRotationTo0();

/// Registers @a info's actor with the dungeon map state, if one exists.
void addDungeonMapFieldBodyGroupActor(const DungeonMapState::ActorInfo& info);

/// @return whether the given rune type is the one currently selected in the rune manager.
/// The body (0x7100a9bcd4) has not been decompiled yet; only its signature is known.
bool isRuneCurrentItem(s32 rune_type);

/// @return whether the player has an arrow equipped; when @a name is not null, the arrow's name
/// is written to it.
/// The body (0x7100aa7bac) has not been decompiled yet; only its signature is known.
bool getEquippedBowArrowName(sead::BufferedSafeString* name);

/// @return the number of arrows the player has equipped.
/// The body (0x7100a95214) has not been decompiled yet; only its signature is known.
s32 getEquippedArrowCount();

/// @return the player's current bow charge ratio.
/// The body (0x7100a9b94c) has not been decompiled yet; only its signature is known.
f32 getBowChargeRatio();

/// Shows the rupee screen in count mode.
/// The body (0x7100a9a0a4) has not been decompiled yet; only its signature is known.
bool rupeeScreenAppear(s32 count);

/// Hides the rupee screen.
/// The body (0x7100a9a160) has not been decompiled yet; only its signature is known.
void rupeeScreenDisappear();

/// @return whether the shop's purchase-enemy-material screen is open.
/// The body (0x7100a983dc) has not been decompiled yet; only its signature is known.
bool isShopPurchaseEnemyMaterialOpen();
/// Opens the shop's purchase-enemy-material screen.
/// The body (0x7100a98394) has not been decompiled yet; only its signature is known.
void openShopPurchaseEnemyMaterial();
/// Resumes the shop screen.
/// The body (0x7100a9826c) has not been decompiled yet; only its signature is known.
void resumeShopScreen();
/// @return whether the current shop is sold out.
/// The body (0x7100a982a4) has not been decompiled yet; only its signature is known.
bool isCurrentShopSoldOut();
/// @return whether the shop's armor processing screen is open.
/// The body (0x7100a98498) has not been decompiled yet; only its signature is known.
bool isShopArmorProcessing();
/// Opens the shop's armor processing screen for the given rank.
/// The body (0x7100a98474) has not been decompiled yet; only its signature is known.
void openShopArmorProcessing(s32 rank);
/// @return whether the shop's sale-collected-item screen is open.
/// The body (0x7100a983b0) has not been decompiled yet; only its signature is known.
bool isShopSaleCollectedItemOpen();
/// Opens the shop's sale-collected-item screen for the given shop data.
/// The body (0x7100a98370) has not been decompiled yet; only its signature is known.
void openShopSaleCollectedItem(uking::act::NpcShopData* shop_data);
/// @return whether the shop's sale screen is open.
/// The body (0x7100a98304) has not been decompiled yet; only its signature is known.
bool isShopSaleOpen();
/// Opens the shop's sale screen for the given shop data.
/// The body (0x7100a982bc) has not been decompiled yet; only its signature is known.
void openShopSale(uking::act::NpcShopData* shop_data, bool is_select_purchase);
/// Opens the shop's sale-picture screen for the given shop data.
/// The body (0x7100a985b8) has not been decompiled yet; only its signature is known.
void openShopSalePicture(uking::act::NpcShopData* shop_data);
/// @return whether the shop's make-artifact screen is open.
/// The body (0x7100a9844c) has not been decompiled yet; only its signature is known.
bool isShopMakeArtifactOpen();
/// Opens the shop's make-artifact screen for the given shop data.
/// The body (0x7100a98428) has not been decompiled yet; only its signature is known.
void openShopMakeArtifact(uking::act::NpcShopData* shop_data);
/// Executes a shop trade using the current game data flags.
/// The body (0x7100a98340) has not been decompiled yet; only its signature is known.
void npcSellItemImpl();
/// Manufactures the item shown in the shop's placed-item state.
/// The body (0x7100a98408) has not been decompiled yet; only its signature is known.
void npcManufactItem(const sead::SafeString& item_name);
/// @return whether the dye shop screen is open.
/// The body (0x7100a98514) has not been decompiled yet; only its signature is known.
bool isDyeShopOpen();
/// Opens the dye shop screen for the given shop data.
/// The body (0x7100a984f0) has not been decompiled yet; only its signature is known.
void openDyeShop(uking::act::NpcShopData* shop_data);
/// @return whether the dye shop's material selection screen is open.
/// The body (0x7100a98558) has not been decompiled yet; only its signature is known.
bool isDyeShopSelectMaterialOpen();
/// Opens the dye shop's material selection screen.
/// The body (0x7100a9853c) has not been decompiled yet; only its signature is known.
void openDyeShopSelectMaterial();
/// Closes the dye shop's material selection screen.
/// The body (0x7100a98598) has not been decompiled yet; only its signature is known.
void closeDyeShopSelectMaterial();
/// @return whether the horse customisation shop screen is open.
/// The body (0x7100a990bc) has not been decompiled yet; only its signature is known.
bool isHorseCustomShopOpen();
/// Closes the horse customisation shop screen.
/// The body (0x7100a99104) has not been decompiled yet; only its signature is known.
void closeHorseCustomShop();
/// @return whether the shop's horse screen is open.
/// The body (0x7100a98fa8) has not been decompiled yet; only its signature is known.
bool isShopHorseScreenOpen();
/// Closes the shop's horse screen.
/// The body (0x7100a98ee4) has not been decompiled yet; only its signature is known.
void closeShopHorseScreen();

/// Toggles the display of the heart gauge and its extra-heart/demo variants.
/// The body (0x7100a94b40) has not been decompiled yet; only its signature is known.
void setDispHeartGauge(bool display, bool display_ex, bool get_demo);

/// Resets the heart gauge state.
/// The body (0x7100a94af0) has not been decompiled yet; only its signature is known.
void resetHeartGaugeState();

/// Fades out the slow-motion screen effect.
/// The body (0x7100a94f2c) has not been decompiled yet; only its signature is known.
void fadeSlowEffect();

/// Toggles the display of the stamina gauge and its extra-stamina variant.
/// The bodies (0x71009452a4, 0x71009452b4) have not been decompiled yet; only their signatures are
/// known.
void setStaminaGaugeDisplayFlag(bool display);
void setStaminaGaugeDisplayExFlag(bool display_ex);

/// Whether the stamina gauge is displayed. It is turned off while an event is playing.
KSYS_VISIBILITY_HIDDEN extern bool sStaminaGaugeDisplayFlag;
/// Whether the extra stamina gauge is displayed. It is turned off while an event is playing.
KSYS_VISIBILITY_HIDDEN extern bool sStaminaGaugeDisplayExFlag;

/// Sets the extra energy that will be displayed on the next gauge update.
/// The body (0x7100947444) has not been decompiled yet; only its signature is known.
void setPendingExtraEnergy(f32 energy);

/// Updates the values displayed by the stamina gauge.
/// The body (0x7100a9b4a4) has not been decompiled yet; only its signature is known.
void updateStaminaAndMax(f32 current_max, f32 max_stamina, f32 gauge_cap);

/// Initialises the player's pouch for the quest that is starting.
/// The body (0x7100a9f4c8) has not been decompiled yet; only its signature is known.
void initPouchForQuest();

/// @return the level (0-3) of the given weapon/armor bonus, or -1 if the bonus is unknown.
/// The body (0x7100aa6dd4) has not been decompiled yet; only its signature is known.
s32 getBonusLevel(s32 bonus_id);

/// Writes the icon frame for the given weapon/armor bonus to @a frame.
/// The body (0x7100aa4acc) has not been decompiled yet; only its signature is known.
bool getBonusIconFrame_0(s32 bonus_id, f32* frame);

/// Rebuilds the state of the memory-photo flags for the given number of obtained photos.
/// The body (0x71009d3aa0) has not been decompiled yet; only its signature is known.
void countObtainedMemoryPhotos(s32 count);

/// Selects the picture book entry with the given name.
/// The body (0x71009f70b0) has not been decompiled yet; only its signature is known.
void selectPictureBookEntryByName(const sead::SafeString& name);

/// Sets the open mode of the picture book screen.
/// The body (0x71009f8420) has not been decompiled yet; only its signature is known.
void setPictureBookOpenMode(s32 mode);

/// @return whether the picture album contains a photo of the named actor.
/// The body (0x7100a9e9ec) has not been decompiled yet; only its signature is known.
bool isActorNameInPictureAlbum(const sead::SafeString& actor_name);

/// The album name that the album open mode resets to.
/// The object lives at 0x71024beda8 in the original binary.
extern const sead::SafeString sAlbumOpenName;

/// Sets the open mode of the album screen with the given selection index and name.
/// The body (0x71009d3fb0) has not been decompiled yet; only its signature is known.
void setAlbumOpenMode(s32 mode, s32 index, const sead::SafeString& name);

/// Records that the guide with the given flag name has been seen and requests the pause menu to
/// focus the guide tab.
/// The body (0x7100a99188) has not been decompiled yet; only its signature is known.
void markGuideSeen();

/// @return whether the "get item" message screen is closed or not loaded.
/// The body (0x7100a9b278) has not been decompiled yet; only its signature is known.
bool isMessageGetClosed();

/// @return whether the "get item" message screen is currently open.
/// The body (0x7100a9b248) has not been decompiled yet; only its signature is known.
bool isOpenedMessageGet();

/// @return whether the weapon the player is holding is the One-Hit Obliterator.
/// The body (0x7100a9fa60) has not been decompiled yet; only its signature is known.
bool isPlayerWeaponOneHitObliterator();

// The functions below are registered as callbacks by uking::ui::Manager::init. Their bodies have
// not been decompiled yet; only the signatures needed to take their address are known.
void showRupeeCountScreen(bool show);
void requestRupeeScreenCountMode();
bool isRupeeScreenAddingRupee();
void triggerRupeeCountScreen();
void increasePouchNumImpl(const sead::SafeString& name, int count);
int checkVacancyItemImpl();
int getItemValueImpl(const sead::SafeString& name);
int getPorchNum(const sead::SafeString& name);
int getPorchNumImpl(const sead::SafeString& name);
void showQuestStarted(ksys::qst::Quest* quest);
void showQuestStepUpdated(ksys::qst::Quest* quest);
void showQuestCompleted(ksys::qst::Quest* quest);
bool isQuestNameOpening();
void setWasMenuEverOpened(bool value);
bool isUiMenuModeActive();

/// @return whether the UI manager's camera mode equals @a mode.
bool isCameraMode(s32 mode);
void requestPouchMenuOpen();
void requestItemMenuOpen();
void clearPouchCursor();
void openMenuTab();
bool checkSomeFlagImpl();

/// Advances the UI manager to the next frame.
void calcFrame();

/// Advances the UI manager's menu close transition.
void advanceMenuCloseState();

/// Creates and loads the screen with the given id if it is not loaded yet. @a arg is unused;
/// callers pass null.
void createAndLoadScreenIfNeededImpl(int screen, const void* arg);
bool isScreenInStageUnloadListImpl(int screen);
bool isResidentScreenImplMaybe(int screen);
void setPauseState(bool paused);
bool isUiManagerPaused();

/// Enables or disables the update of the four screens whose update the UI manager gates itself
/// (screen ids 3, 2, 0x2f and 6).
void setScreensUpdateEnabled(bool enabled);

/// Opens the mini-game screen and sets the key of the counter that holds the number of targets.
/// The body (0x7100a9991c) has not been decompiled yet; only its signature is known.
bool appearNumTargets(const sead::SafeString& key);

/// Opens the Divine Beast clear seal counter. @a count_up selects whether the counter counts up
/// (1) or is shown plain (0).
/// The body (0x7100a97250) has not been decompiled yet; only its signature is known.
bool appearNumDungeonClearSeal(bool count_up);

/// Opens the Korok seed counter. @a count_up selects whether the counter counts up (1) or is
/// shown plain (0).
/// The body (0x7100a96ddc) has not been decompiled yet; only its signature is known.
bool appearNumKorokNuts(bool count_up);

/// Opens the hero seal counter for the champion with the given relic pattern. @a mode is the
/// mode the screen is opened with.
/// The body (0x7100a976c4) has not been decompiled yet; only its signature is known.
bool appearNumHeroSeal(s32 relic_pattern, bool mode);

/// Closes the Divine Beast clear seal counter screen.
/// @return whether the screen was found.
/// The body (0x7100a97498) has not been decompiled yet; only its signature is known.
bool disappearNumDungeonClearSeal();

/// Closes the Korok seed counter screen.
/// @return whether the screen was found.
/// The body (0x7100a97024) has not been decompiled yet; only its signature is known.
bool disappearNumKorokNuts();

/// Closes the hero seal counter screen.
/// @return whether the screen was found.
/// The body (0x7100a97b14) has not been decompiled yet; only its signature is known.
bool disappearNumHeroSeal();

/// Closes the mini-game number-of-targets part.
/// @return whether the screen was found.
/// The body (0x7100a99a08) has not been decompiled yet; only its signature is known.
bool closeMiniGameNumTargetsPart();

/// Shows the "pouch is full" info overlay for the given porch item.
/// The body (0x7100a95b44) has not been decompiled yet; only its signature is known.
void appearFullPouchInfo(const sead::SafeString& item_name);

/// @return whether one of the other number counter screens is currently open.
bool isOtherCounterScreenOpenMaybe(s32 screenId);

/// Marks the flags of the horse the player owns as changed when the horse equipment edit is
/// finished; returns whether a horse was found.
/// The body (0x7100a990ec) has not been decompiled yet; only its signature is known.
bool checkHorseCustomizeEdit();

/// Reads the named game-data flag into @a value as a float and returns whether the flag was
/// copied.
/// The body (0x7100900ce0) has not been decompiled yet; only its signature is known.
bool getF32FlagIfCopied(f32* value, const sead::SafeString& name);

/// @return the decimal separator ("." or ",") selected by the given selector/flag value.
/// The body (0x7100aa37ec) has not been decompiled yet; only its signature is known.
const char* getDecimalSeparator(s32 selector);

/// @return how much the number counter should advance this frame while counting from @a current
/// towards @a target.
s32 getNumberCountUpStep(s32 current, s32 target);

/// Writes @a count to the number pane @a name of @a layout, rolling the digits from @a target.
void setCounterNumberStringWithRoll(eui::LayoutEx* layout, const sead::SafeString& name, s32 count,
                                    s32 target, s32 step);

bool getCookEffectItemNameMessage(const PouchItem* item, int cook_effect,
                                  sead::BufferedSafeString* out);

/// Resolves the name of the cooking effect of the item named @a name.
/// The effect and its level are read from the fields that follow the string.
/// @return whether a message was found.
bool getCookEffectItemNameMessageForTag(const sead::SafeString& name, eui::MessageString* message);
/// Resolves the description of the cooking effect of the item named @a name.
/// @return whether a message was found.
bool getCookEffectDescMessageForTag(const sead::SafeString& name, eui::MessageString* message);

/// Fills in the cooking effect shown for the given food item.
void fillCookEffectDisplayInfo(const PouchItem* item, CookEffectDisplayInfo* info);
/// Fills in the effect of the medicine that cures the given item's effect.
void getCureItemEffectInfo(const sead::SafeString& name, CookEffectDisplayInfo* info);
bool isDebugBoardInactiveMaybe();

/// Asks the UI manager to stop the event demo; the request is only honoured while the UI
/// manager is paused.
void stopEventDemo();

void encodeScreenshotJpeg();
void clearUiControllerInputMaybe();
void controllerDebugDisplay(void* screen, const sead::Vector2f* pos);

/// Selects the text type of the "OP text" screen (screen id 0x51).
void setOpTextScreenTextType(int text_type);

void closeFadeStatusScreenImpl();

/// Closes the fade screen and stops the event demo fade status.
void closeFadeStatus();

/// Sets whether the error viewer (the system error dialog) is being displayed.
void setErrorViewerOpen(bool open);

/// Plays the move animation of the minigame screen (e.g. when the clock starts running).
/// The body (0x7100a996c4) has not been decompiled yet; only its signature is known.
void minigameScreenMove();

void loadHorseLayoutAndColorInfoImpl(sead::Heap* heap);
bool loadHorseLayoutResImpl();
bool hasHorseLayoutLoadFailureImpl();
bool unloadHorseLayoutImpl();
bool isChallengeWinOpeningOrOpened();
bool isCameraRuneInUse();
void openOrCloseScreen83ImplMaybe(int screen);

/// Number of guide tips loaded from the static info.
extern s32 sNumGuideTips;

/// Read-only data used to prime the menu state. Its type has not been identified yet.
extern const u64 sMenuStateData[];

/// Copies the first word of the static menu state data into the UI manager's menu state.
void setMenuStateData0(const u64* data);
void setMenuStateData1(const u64* data);

/// Marks the Sheikah Slate app as unusable inside a Divine Beast, with the given cause.
void setDRCAppNoUseTag(s32 cause);

/// Unidentified object whose flag at 0x28 is reset when the UI manager starts.
class UiInitTarget;

extern UiInitTarget* sUiInitTarget;

/// @return whether the app map's Sheikah Sensor download animation has finished.
/// The body (0x7100a9a938) has not been decompiled yet; only its signature is known.
bool isAppMapShiekSensorDownloadDone(bool is_move_icon);

/// Starts the Sheikah Sensor Plus download demo.
/// The body (0x7100a9f27c) has not been decompiled yet; only its signature is known.
void startShiekSensorPlusDownloadDemo(bool is_player_close);

/// Updates the shop's trade item number and price for the "select all" toggle.
/// The body (0x7100a98284) has not been decompiled yet; only its signature is known.
void setShopFixedItemNum(bool is_select_all);

/// Opens the album on the memory photo with the given number.
/// The body (0x7100a9f048) has not been decompiled yet; only its signature is known.
void showMemoryPhoto(s32 photo_no);

/// Opens the album on the photo with the given name.
/// The body (0x7100a9f08c) has not been decompiled yet; only its signature is known.
void showPhoto(const sead::SafeString& name);

}  // namespace uking::ui
