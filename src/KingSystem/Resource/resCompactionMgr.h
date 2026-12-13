#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// Manages compaction (defragmentation) of the resource heaps. The pause flag is mirrored by
/// GameResourceSystem so that callers can hold off compaction while a load is in flight.
class CompactionMgr {
public:
    CompactionMgr();
    virtual ~CompactionMgr();

    bool init(bool* arg);
    void stopCompactionIfTooLong(bool* arg);

private:
    u64 _08;   // 0x08
    u64 _10;   // 0x10
    bool _18;  // 0x18
};
KSYS_CHECK_SIZE_NX150(CompactionMgr, 0x20);

}  // namespace ksys::res
