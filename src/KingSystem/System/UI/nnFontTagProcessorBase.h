#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Util.h>

// Declaration for the (not yet decompiled) nn::font tag processor base class that
// eui::TagProcessor derives from.

namespace nn::font {

template <typename T>
class PrintContext;
class Rectangle;

template <typename T>
class TagProcessorBase {
public:
    NN_RUNTIME_TYPEINFO_BASE()

    TagProcessorBase() = default;
    virtual ~TagProcessorBase() = default;

    virtual void Process(u32 code, PrintContext<T>* context);
    virtual void CalculateRect(Rectangle* rect, PrintContext<T>* context, u32 code);
    virtual void BeginPrint(PrintContext<T>* context);
    virtual void EndPrint(PrintContext<T>* context);
    virtual void BeginCalculateRect(PrintContext<T>* context);
    virtual void EndCalculateRect(PrintContext<T>* context);
};

}  // namespace nn::font
