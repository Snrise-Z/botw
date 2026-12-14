#pragma once

#include <Havok/AI/Character/hkaiCharacterController.h>
#include <Havok/Common/Base/Memory/Router/hkMemoryRouter.h>
#include <Havok/Common/Base/Object/hkReferencedObject.h>

/// Partial stub. Only the parts used by the game's NavMeshCharacter are modelled.
class hkaiCharacter : public hkReferencedObject {
private:
    u8 _c[0x60];  // 0x0c
public:
    /// The speed the character tries to move at.
    f32 mDesiredSpeed;  // 0x6c

private:
    u8 _70[0x30];  // 0x70
public:
    hkaiCharacterController* mController;  // 0xa0
};
