/**
 * @file Bounding.h
 * @brief Bounding pane.
 */

#pragma once

#include <nn/ui2d/ui2d_Pane.h>

namespace nn::ui2d {

class ResBounding;

/// A pane that can be hit-tested against a bounding shape.
class Bounding : public Pane {
public:
    Bounding(const ResBounding*, const ResBounding*, const BuildArgSet&);
    Bounding(const Bounding&);
    ~Bounding() override;

    NN_RUNTIME_TYPEINFO(Pane)
};

}  // namespace nn::ui2d
