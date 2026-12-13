#pragma once

#include <prim/seadEnum.h>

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

protected:
    /* 0x08 */ void* mDefinitions;
};
}  // namespace ksys::xlink
