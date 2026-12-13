#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include "KingSystem/Physics/RigidBody/Shape/physShape.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace ksys::phys {

CharacterFormSet::CharacterFormSet(f32 scale) : mScale(scale) {}

CharacterFormSet::~CharacterFormSet() {
    for (int i = 0; i < mForms.size(); ++i) {
        if (Shape* shape = mForms[i].shape) {
            delete shape;
            mForms[i].shape = nullptr;
        }
    }

    mForms.freeBuffer();
}

}  // namespace ksys::phys
