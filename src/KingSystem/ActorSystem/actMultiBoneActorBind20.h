#pragma once

#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

class MultiBoneActorBind20 : public MultiBoneActorBind {
public:
    MultiBoneActorBind20();
    virtual ~MultiBoneActorBind20();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[20];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind20, 0xe98);

}  // namespace ksys::act
