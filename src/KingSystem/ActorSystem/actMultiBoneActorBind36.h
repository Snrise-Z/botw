#pragma once

#include "KingSystem/ActorSystem/actMultiBoneActorBind.h"

namespace ksys::act {

class MultiBoneActorBind36 : public MultiBoneActorBind {
public:
    MultiBoneActorBind36();
    virtual ~MultiBoneActorBind36();

private:
    /* 0x38 */ MultiBoneActorBindEntry mEntryStorage[36];
};
KSYS_CHECK_SIZE_NX150(MultiBoneActorBind36, 0x1a18);

}  // namespace ksys::act
