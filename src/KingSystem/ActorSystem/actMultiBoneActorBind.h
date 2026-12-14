#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A single bone binding entry: the bound actor plus two bone access keys.
class MultiBoneActorBindEntry {
public:
    MultiBoneActorBindEntry();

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
