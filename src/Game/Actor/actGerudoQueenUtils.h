#pragma once

namespace gsys {
class Model;
}

namespace ksys::act {
class BoneHandle;
}

namespace uking::act {

/// Sets the bone names of the Gerudo queen's crown and bangs on the three bone handles at
/// @a handles.
void initGerudoQueenBangsBoneHandles(ksys::act::BoneHandle* handles);

/// Shows or hides the Gerudo queen's crown and bangs on @a model and updates the transforms of
/// the bone handles at @a handles accordingly.
void setGerudoQueenCrownAndBangsVisible(gsys::Model* model, ksys::act::BoneHandle* handles,
                                        bool is_visible);

}  // namespace uking::act
