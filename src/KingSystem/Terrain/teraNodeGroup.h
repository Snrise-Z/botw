#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Terrain/teraNodeGroupData.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

// An entry in a Scene's node group buffer. The actual node group object lives
// elsewhere and is pointed to by mData.
class NodeGroup {
public:
    NodeGroupData* mData;  // 0x0

private:
    u8 _8[0x88];
};
KSYS_CHECK_SIZE_NX150(NodeGroup, 0x90);

}  // namespace ksys::tera
