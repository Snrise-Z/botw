#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A single bone binding entry: the bound actor plus two bone access keys.
class MultiBoneActorBindEntry {
public:
    MultiBoneActorBindEntry();

    /// Binds the entry to the bone named @a bone_a_name of @a actor_a's model and to the bone
    /// named @a bone_b_name of @a actor_b's model. The bodies have not been decompiled yet;
    /// only their signatures are known. (0x71012557ac)
    bool bind(Actor* actor_a, const sead::SafeString& bone_a_name, Actor* actor_b,
              const sead::SafeString& bone_b_name, const sead::Matrix34f& mtx, bool bound);

    /// Returns whether the entry's bones are ready to be bound. The body (0x7101255920) has not
    /// been decompiled yet; only its signature is known.
    bool isReady(Actor* actor);

    /// Releases the link and removes both bone keys, leaving the matrix and flags unchanged.
    void reset();

    enum class Flag : u8 {
        /// Set once the two bone keys have been searched for and the link acquired.
        IsBound = 1 << 0,
        /// No bone name was given for the first key, so the actor's own matrix is used.
        BoneAUnspecified = 1 << 1,
        /// No bone name was given for the second key.
        BoneBUnspecified = 1 << 2,
    };

    /* 0x00 */ BaseProcLink mLink;
    /* 0x10 */ gsys::BoneAccessKeyEx mKeyA;
    /* 0x48 */ gsys::BoneAccessKeyEx mKeyB;
    /* 0x80 */ sead::Matrix34f mMtx;
    /* 0xb0 */ sead::TypedBitFlag<Flag, u8> mFlags;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBindEntry, 0xb8);

/// Binds up to a fixed number of bones; the entries may be provided externally.
class MultiBoneActorBind : public ActorBind {
    SEAD_RTTI_OVERRIDE(MultiBoneActorBind, ActorBind)
public:
    MultiBoneActorBind(s32 numEntries, MultiBoneActorBindEntry* entries);
    virtual ~MultiBoneActorBind();

    /// Releases every entry's link and bone handles. The body (0x7101256354) has not been
    /// decompiled yet; only its signature is known.
    void reset();

    /// Binds the entries starting at @a first_entry to the bones of @a actor_b's model.
    /// The body (0x71012561e8) has not been decompiled yet; only its signature is known.
    void update(Actor* actor_a, Actor* actor_b, s32 first_entry, MultiBoneActorBindEntry* entries,
                bool bound);

    s32 getCount() const { return mCount; }
    MultiBoneActorBindEntry* getEntries() { return mEntries; }
    /// Requires non-empty entry storage. An out-of-range index selects the first entry.
    MultiBoneActorBindEntry& getEntry(u32 index) {
        if (index < u32(mCount))
            return mEntries[index];
        return mEntries[0];
    }

protected:
    /* 0x28 */ s32 mCount = 0;
    /// The entries to bind. The subclasses below point this at their embedded
    /// storage and clear it on destruction so it is not deleted here.
    /* 0x30 */ MultiBoneActorBindEntry* mEntries = nullptr;
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind, 0x38);

class MultiBoneActorBind12 : public MultiBoneActorBind {
public:
    MultiBoneActorBind12();
    virtual ~MultiBoneActorBind12();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[12];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind12, 0x8d8);

class MultiBoneActorBind16 : public MultiBoneActorBind {
public:
    MultiBoneActorBind16();
    virtual ~MultiBoneActorBind16();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[16];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind16, 0xbb8);

class MultiBoneActorBind20 : public MultiBoneActorBind {
public:
    MultiBoneActorBind20();
    virtual ~MultiBoneActorBind20();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[20];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind20, 0xe98);

class MultiBoneActorBind36 : public MultiBoneActorBind {
public:
    MultiBoneActorBind36();
    virtual ~MultiBoneActorBind36();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[36];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind36, 0x1a18);

}  // namespace ksys::act
