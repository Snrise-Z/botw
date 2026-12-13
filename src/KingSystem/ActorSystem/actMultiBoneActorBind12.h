#pragma once

#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

class MultiBoneActorBind12 : public MultiBoneActorBind {
public:
    MultiBoneActorBind12();
    virtual ~MultiBoneActorBind12();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[12];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind12, 0x8d8);

}  // namespace ksys::act
