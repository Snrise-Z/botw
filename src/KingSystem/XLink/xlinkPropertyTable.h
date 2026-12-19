#pragma once

#include <prim/seadEnum.h>

namespace xlink2 {
class PropertyDefinition;
}

namespace ksys::xlink {

/// The posture control modes of a vehicle (used by the xlink property table).
SEAD_ENUM(PostureControl,\
自立,\
転倒,\
ドリフト,\
ウィリー)

class PropertyTable {
public:
    virtual ~PropertyTable();

    /// Returns the raw property definitions of the table.
    virtual void* getDefinitions() const;
    /// Returns the property definitions the table exposes to xlink2.
    virtual xlink2::PropertyDefinition** getPropertyDefinitions() const;
    /// Returns how many property definitions the table exposes to xlink2.
    virtual s32 getNumPropertyDefinitions() const;

protected:
    /* 0x08 */ void* mDefinitions;
};
}  // namespace ksys::xlink
