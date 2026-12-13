#pragma once

#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

class MultiBoneActorBind16 : public MultiBoneActorBind {
public:
    MultiBoneActorBind16();
    virtual ~MultiBoneActorBind16();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[16];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind16, 0xbb8);

}  // namespace ksys::act
