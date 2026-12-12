#pragma once

namespace ksys::xlink {
class PropertyTable {
public:
    virtual ~PropertyTable();

protected:
    /* 0x08 */ void* mDefinitions;
};
}  // namespace ksys::xlink
