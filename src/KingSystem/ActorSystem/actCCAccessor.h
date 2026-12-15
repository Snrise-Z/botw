#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {
class CharacterController;
};

namespace ksys::act {

class Actor;

// todo: move?
enum class MotionType {
    InAir = 1,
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
    MotionType mSavedMotionType{};
    u8 mSavedFlagMask{};
    u8 mSavedFlags{};
};

}  // namespace ksys::act
