#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {
class CharacterController;
};

namespace ksys::act {

class Actor;

// todo: move?
/// Character controller motion type. The type is 64-bit: the character controller's state getter
/// and setter both pass it in a 64-bit register.
enum class MotionType : u64 {
    /// Normal ground motion.
    Normal = 0,
    InAir = 1,
    /// Hovering/flying motion.
    Hover = 3,
};

class CCAccessor {
public:
    CCAccessor();
    ~CCAccessor();

    void changeMotionType(phys::CharacterController* cc, MotionType motion_type);
    void saveMotionType(phys::CharacterController* cc);
    /// Returns @a actor's character controller, or null if @a actor is null.
    phys::CharacterController* getCharacterController(Actor* actor);
    void resetRigidBodyMotion(Actor* actor);
    void resetMotionType(phys::CharacterController* cc);
    void saveFlags(phys::CharacterController* cc);
    void restoreSavedFlags(phys::CharacterController* cc);

private:
    /// Saved motion type; saveMotionType/restoreMotionType only load and store 32 bits of it.
    u32 mSavedMotionType{};
    u8 mSavedFlagMask{};
    u8 mSavedFlags{};
};

}  // namespace ksys::act
