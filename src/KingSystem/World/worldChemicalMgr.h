#pragma once

#include "KingSystem/Chemical/chmWorld.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldJob.h"

namespace ksys::chm {
class Object;
}

namespace ksys::world {

// TODO
class ChemicalMgr : public Job {
public:
    ChemicalMgr();

    JobType getType() const override { return JobType::Chemical; }

    void initBeforeStageGen();
    void unload2();

    void updateChemicalFarObj();
    void updateChemicalInteractions();
    void resetChemicalObjects();

    /// Unknown; the body (0x71010cbdcc) has not been decompiled yet. It records the pair
    /// (@a object_a, @a object_b) together with its @a type in the manager's pair list, unless the
    /// same pair is already registered with that type. The callers pass the type as a literal.
    void addPair(ksys::chm::Object* object_a, ksys::chm::Object* object_b, u8 type);

    u8 _20[0xae8 - 0x20];
    chm::World* mChemicalWorld;  // 0xae8
    u8 _af0[0xdc0 - 0xaf0];
};
KSYS_CHECK_SIZE_NX150(ChemicalMgr, 0xdc0);

}  // namespace ksys::world
