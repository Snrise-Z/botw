#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {

class NavMeshCharacter;

/// Optional object that filters the nav mesh faces a character may use. The class has not been
/// decompiled yet; only the interface the character calls is modelled.
class NavMeshFaceFilter {
public:
    virtual ~NavMeshFaceFilter() = default;
    /// Called before the filter is used to run a query.
    virtual void onQueryStart();
    /// Called after the query has finished.
    virtual void onQueryEnd();
    /// Returns whether the face described by @a type is usable for @a character.
    virtual bool checkFace(NavMeshCharacter* character, u16 type, bool penetration, void* out);
};

}  // namespace ksys::phys
