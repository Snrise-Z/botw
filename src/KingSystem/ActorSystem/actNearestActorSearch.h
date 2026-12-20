#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class BaseProc;

class NearestActorSearch {
public:
    NearestActorSearch(const char* name, Actor* self, BaseProc** result, const sead::Vector3f& pos);
    virtual ~NearestActorSearch();

    /// Checks @a proc and records it if it is closer than the current nearest candidate.
    void search(BaseProc* proc);

private:
    /* 0x08 */ sead::Vector3f mPosition{};
    /* 0x14 */ f32 mDistance = 0.0f;
    /// How many times search() has recorded a candidate (the nearest actor or an actor with the
    /// same unique name).
    /* 0x18 */ u32 mNumFound = 0;
    /* 0x20 */ sead::SafeString mSameGroupActorName{};
    /* 0x30 */ sead::SafeString mName{};
    /* 0x40 */ Actor* mSelf = nullptr;
    /* 0x48 */ BaseProc** mResult = nullptr;
};
KSYS_CHECK_SIZE_NX150(NearestActorSearch, 0x50);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef NEAREST_ACTOR_SEARCH_EMIT_OUT_OF_LINE_DTOR
inline NearestActorSearch::~NearestActorSearch() = default;
#endif

class NearestActorByUniqueNameSearch {
public:
    NearestActorByUniqueNameSearch(const sead::Vector3f& pos, const sead::SafeString& name);

private:
    /* 0x00 */ sead::Vector3f mPosition{};
    /* 0x10 */ sead::FixedSafeString<128> mName{};
    /* 0xa8 */ BaseProcLink mHandle;
    /* 0xb8 */ f32 mDistance = 0.0f;
};
KSYS_CHECK_SIZE_NX150(NearestActorByUniqueNameSearch, 0xc0);

}  // namespace ksys::act
