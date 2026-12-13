#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"

namespace ksys::evt {

/// The list of pending event links, with its node storage embedded at the end of the object.
///
/// The links are stored the way sead::ObjList stores its elements: each node holds the link
/// followed by its intrusive list node, so sead::ObjList's offset calculation places that node at
/// 0x1c0.
class PendingEventList : public sead::ObjList<BaseProcLinkForEvent> {
public:
    PendingEventList() = default;

    void setBuffer(s32 max_num) { ObjList::setBuffer(max_num, mBuffer); }

private:
    u8 mBuffer[calculateWorkBufferSize(0x100)];
};

}  // namespace ksys::evt
