#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace al {
class ByamlIter;
}

namespace ksys::eco {
enum class AreaItemType;

/// Looks up the ecosystem actor name to create for the given actor name and position.
bool getEcosystemActorName(sead::SafeString* name, const sead::SafeString& actor_name,
                           const sead::Vector3f& pos);
}  // namespace ksys::eco

namespace ksys::map {
class Object;
}

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
class ActorParts;
class AttClient;
class BaseProcAccessor;
class BaseProcLink;

enum class ArrowType {
    /// Wooden arrows.
    Normal = 0,
    /// Bomb arrows.
    Bomb = 1,
    /// Ancient arrows.
    Ancient = 2,
    /// Fire arrows.
    Fire = 3,
    /// Ice arrows.
    Ice = 4,
    /// Shock arrows.
    Electric = 5,

    Invalid = -1,
};

/// Compendium type (図鑑 type).
enum class ZukanType {
    Animal = 0,
    Enemy = 1,
    /// Materials (素材).
    Sozai = 2,
    Weapon = 3,
    Other = 4,
    Invalid = 5,
};

bool hasTag(Actor* actor, const sead::SafeString& tag);
bool hasTag(BaseProcLink* link, const sead::SafeString& tag);
bool hasTag(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tag);
bool hasTag(const sead::SafeString& actor, const sead::SafeString& tag);

bool hasTag(Actor* actor, u32 tag);
bool hasTag(BaseProcLink* link, u32 tag);
bool hasTag(const ActorLinkConstDataAccess& accessor, u32 tag);
bool hasTag(const sead::SafeString& actor, u32 tag);

/// Checks whether the actor has at least one of the specified tags.
/// @param tags A comma separated list of tags.
bool hasOneTagAtLeast(Actor* actor, const sead::SafeString& tags);
bool hasOneTagAtLeast(BaseProcLink* link, const sead::SafeString& tags);
bool hasOneTagAtLeast(const ActorLinkConstDataAccess& accessor, const sead::SafeString& tags);

bool shouldSkipSpawnWhenRaining(map::Object* obj);
bool shouldSkipSpawnIfGodForestOff(map::Object* obj);
bool shouldSkipSpawnGodForestActor(map::Object* obj);
bool shouldSkipSpawnFairy(map::Object* obj);
bool shouldSkipSpawnFairy(const sead::SafeString& actor);

/// Must be called before using any of the "should skip" functions above.
void initSpawnConditionGameDataFlags();

bool hasAnyRevivalTag(const sead::SafeString& actor);

bool hasStopTimerMiddleTag(Actor* actor);
bool hasStopTimerShortTag(Actor* actor);
bool canBeStasised(Actor* actor, bool force);

void highlightStasisableActors(bool on);

const char* arrowTypeToString(ArrowType idx);
ArrowType arrowTypeFromString(const sead::SafeString& name);

ZukanType getZukanType(al::ByamlIter* iter);
ZukanType getZukanType(Actor* actor);

bool isPlayerProfile(const ActorLinkConstDataAccess& accessor);
bool isPlayerProfile(Actor* actor);
bool isPlayerProfile(BaseProcLink* link);

bool isCameraProfile(Actor* actor);

bool isNPCProfile(const ActorLinkConstDataAccess& accessor);
bool isNPCProfile(Actor* actor);
bool isNPCProfile(BaseProcLink* link);
bool isNPCOffPodFromWeapon(Actor* actor);

bool isDemoNPCProfile(Actor* actor);

bool isEnemyProfile(const ActorLinkConstDataAccess& accessor);
bool isEnemyProfile(Actor* actor);
bool isEnemyProfile(BaseProcLink* link);

bool isGuardianProfile(BaseProcLink* link);

bool isLargeEnemy(const ActorLinkConstDataAccess& accessor);
bool isLargeEnemy(Actor* actor);

bool isGanonBeast(const ActorLinkConstDataAccess& accessor);
bool isGanonBeast(BaseProcLink* link);

bool isNotLivingCreature(Actor* actor);
bool isNotLivingCreature(const ActorLinkConstDataAccess& accessor);
bool isNotLivingCreature(BaseProcLink* link);

bool isWeaponProfile(const ActorLinkConstDataAccess& accessor);
bool isWeaponProfile(const sead::SafeString& actor);
bool isWeaponProfile(Actor* actor);
bool isWeaponProfile(BaseProcLink* link);

bool isWeaponOrArmor(const ActorLinkConstDataAccess& accessor);
bool isWeaponOrArmor(Actor* actor);

bool isBulletProfile(const ActorLinkConstDataAccess& accessor);
bool isBulletProfile(Actor* actor);
bool isBulletProfile(BaseProcLink* link);

bool isHorseProfile(const ActorLinkConstDataAccess& accessor);
bool isHorseProfile(Actor* actor);
bool isHorseProfile(BaseProcLink* link);

bool isAttClientEnabled(Actor* actor, const sead::SafeString& client);
bool isGrabAttClientEnabled(void* x, BaseProcLink* link);

bool isStalfosParts(BaseProcLink* link);

/// Returns whether the actor morphs into another actor when it burns out.
bool isMetamorBurnout(Actor* actor);

/// Returns the "ThrownMass" parameter of the actor's Liftable parameters, or 1 if the actor has
/// no Liftable parameters.
/// The body (0x7100edd218) has not been decompiled yet; only its signature is known.
s32 getThrownMass(Actor* actor);

bool isDoor(const ActorLinkConstDataAccess& accessor);
bool isDoor(BaseProcLink* link);

bool isPreyOrSwarm(const ActorLinkConstDataAccess& accessor);
bool isPreyOrSwarm(Actor* actor);
bool isPreyOrSwarm(BaseProcLink* link);

bool isWolfOrBear(const ActorLinkConstDataAccess& accessor);
bool isWolfOrBear(Actor* actor);
bool isWolfOrBear(BaseProcLink* link);

bool isRope(Actor* actor);
bool isRope(BaseProcLink* link);

/// Returns whether the current weather is rain, snow or a thunderstorm.
/// @param include_snow whether snowing should count as bad weather too.
bool isRainingOrSnowingOrThunderStorm(bool include_snow);

/// Signature of the handlers installed with setCheckWeaponFreeSlotHandlerA/B.
using CheckWeaponFreeSlotHandler = bool (*)(const sead::SafeString& weapon_name, s32 count);

/// Installs the handler used to check whether a weapon can be added to a free slot.
void setCheckWeaponFreeSlotHandlerA(CheckWeaponFreeSlotHandler handler);
void setCheckWeaponFreeSlotHandlerB(CheckWeaponFreeSlotHandler handler);

/// Returns whether a weapon can be added to the given equipment slot.
bool callCheckWeaponFreeSlotHandler(const sead::SafeString& weapon_name, s32 count);

bool isTreeOrScaffoldOrSignboard(Actor* actor);

bool isAlive(BaseProcLink* link);

/// Returns whether the actor referenced by `link` currently has more than zero life.
bool actorIsAlive(BaseProcLink* link);

/// Returns whether the accessed actor's LOD state has its flag bit 7 set.
/// The body (0x7100d13f38) has not been decompiled yet; only its signature is known.
bool isActorLodFar(const ActorLinkConstDataAccess& accessor);

bool isAirOctaPlatform(const sead::SafeString& name);
bool isAirOctaWoodPlatformDlc(const sead::SafeString& name);

const sead::SafeString& getDefaultDropActor();

/// Returns the "Atk" physics body group name.
const sead::SafeString& getStr_Atk();

/// Returns the "Tgt" physics body group name.
const sead::SafeString& getStr_Tgt();

/// Returns the "Body" physics body group name.
const sead::SafeString& getStr_Body();

/// Returns the "Chemical" physics body group name.
const sead::SafeString& getStr_Chemical();

/// Returns the "EntitySensor" physics body group name.
/// The body (0x7100ee52f4) has not been decompiled yet; only its signature is known.
const sead::SafeString& getStr_EntitySensor();

/// Returns the "GeneralSensor" physics body group name.
const sead::SafeString& getStr_GeneralSensor();

/// Returns the actor's chemical rigid body, or null if the actor has no chemical body.
/// The body (0x7100ee5fe4) has not been decompiled yet; only its signature is known.
phys::RigidBody* getChemicalBody(Actor* actor);

/// Adds every rigid body of the actor's "Body" group to the physics world.
/// The body (0x7100ee544c) has not been decompiled yet; only its signature is known.
void addRigidBodiesToWorld(Actor* actor);

/// Removes every rigid body of the actor's "Body" group from the physics world.
/// The body (0x7100ee5624) has not been decompiled yet; only its signature is known.
void removeRigidBodiesFromWorld(Actor* actor);

/// Returns the AI tree variable key used to carry an actor's save data index.
const sead::SafeString& getStr_AtvKeyActorSaveDataIndex();

void getRevivalGridPosition(const sead::Vector3f& pos, int* col1, int* row1, int* col2, int* row2);

bool getSameGroupActorName(sead::SafeString* name, BaseProcLink* link);
bool getSameGroupActorName(sead::SafeString* name, Actor* actor);
bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& default_value,
                           al::ByamlIter* actor_info);
bool getSameGroupActorName(sead::SafeString* name, const sead::SafeString& actor_name);

/// Returns the "IsGet_" flag for the actor's same-group name.
bool checkIsGet(Actor* actor, bool debug);
/// Returns the "IsGet_" flag for the given same-group name.
bool checkIsGet_0(const sead::SafeString& name, bool debug);

s32 getSelectedChoiceIdx(s32 max, const char* query_name);

/// Enables every attention client of @a actor.
void enableAllAttClients(Actor* actor);

/// Disables every attention client of @a actor.
void disableAllAttClients(Actor* actor);

/// Enables the attention client named @a client on @a actor.
bool enableAttClient(Actor* actor, const sead::SafeString& client);

/// Disables the attention client named @a client on @a actor.
bool disableAttClient(Actor* actor, const sead::SafeString& client);

/// Returns the attention client named @a client on @a actor, or nullptr if there is none.
AttClient* getAttClientByName(Actor* actor, const sead::SafeString& client);

/// Returns whether the attention system is currently pointing at @a actor.
bool isAttentionTargetActor(Actor* actor);

/// Returns whether the attention system is currently pointing at @a actor through the
/// "current attention" slot. The body (0x7100ee3d24) has not been decompiled yet; only its
/// signature is known.
bool attentionStuff(Actor* actor);

/// Enables or disables the "Talk" and "LockOn" attention clients of @a actor.
void setEnabledTalkAndLockOn(Actor* actor, bool enabled);

/// Signature of the handler installed with setGetDemoHandler.
using GetDemoHandler = void (*)(Actor* shop_actor, Actor* actor, const sead::SafeString& name);

/// Installs the handler used to give items to the player during a demo.
void setGetDemoHandler(GetDemoHandler handler);

/// Calls the installed get-demo handler with @a actor as the shop and receiving actor.
void callGetDemoHandler(Actor* actor, const sead::SafeString& name);

/// Calls the installed get-demo handler.
void callGetDemoHandler2(Actor* shop_actor, Actor* actor, const sead::SafeString& name);

bool getRandomAreaItem(sead::SafeString* item, const eco::AreaItemType& type,
                       const sead::Vector3f& pos);

/// Returns whether the actor's placement object has a "ForSale" link.
bool itemIsForSale(Actor* actor);

/// Looks up the "Anchor" map object linked to @a actor under @a name and writes its position and
/// rotation to @a pos and @a rot. Either output may be null. Returns whether such an object exists.
bool getAnchorPos(sead::Vector3f* pos, sead::Vector3f* rot, Actor* actor,
                  const sead::SafeString& name);

/// Counts the placed item actors that belong to @a actor's placement group.
/// @param out receives the total number of placed item actors that belong to the group.
/// @param use_prev_pos whether the placed item actors must be close to the actor's position.
/// @return the number of placed item actors that are still valid (i.e. not skipped).
s32 getPlacedItemStockNum(Actor* actor, ActorLinkConstDataAccess* accessor, s32* out,
                          bool use_prev_pos);

/// Returns the placed item count state of @a actor's placement group.
/// @param mask an optional bit mask of the placed item actors that were already counted.
/// The body (0x7100ee2f2c) has not been decompiled yet; only its signature is known.
s32 getPlacedItemCountState(Actor* actor, ActorLinkConstDataAccess* accessor, u32* mask);

/// Refreshes the grouping display flags of the actors that are placed together with @a actor.
/// The body (0x7100ee2850) has not been decompiled yet; only its signature is known.
bool updateGroupingDisplayItem(Actor* actor, ActorLinkConstDataAccess* accessor, bool x,
                               BaseProcAccessor* out, void* mask);

bool isInSatoriMountainArea(const sead::Vector3f& pos);

/// Returns the "ThrownMass" field of the actor's "Liftable" GParamList object, or 1 if the actor
/// has no GParamList or no Liftable parameter object.
/// The body (0x7100edd218) has not been decompiled yet; only its signature and behaviour have been
/// inferred from its disassembly and its callers.
s32 getLiftableThrownMass(Actor* actor);

/// Computes the world matrix of a placement object, including its field body group transform.
/// The body (at 0x7100ee7168) has not been decompiled yet; only its signature is known.
bool getMapObjectMtx(map::Object* object, sead::Matrix34f* out);

/// Writes the placement name and unique name of the map object accessed by @a accessor to
/// @a name and @a unique_name. The body (at 0x7100ee7854) has not been decompiled yet; only its
/// signature is known.
void getPlacementNameAndUniqueName(const ActorLinkConstDataAccess& accessor,
                                   sead::BufferedSafeString* name,
                                   sead::BufferedSafeString* unique_name);

/// Adds @a actor's physics (its character controller, or its main rigid body if the actor has no
/// character controller) back to the physics world.
/// The body (0x7100ee53c4) has not been decompiled yet; only its signature is known.
void addActorPhysicsToWorld(Actor* actor);

/// Removes @a actor's physics (its character controller, or its main rigid body if the actor has
/// no character controller) from the physics world.
/// The body (0x7100ee5408) has not been decompiled yet; only its signature is known.
void removeActorPhysicsFromWorld(Actor* actor);

}  // namespace ksys::act
