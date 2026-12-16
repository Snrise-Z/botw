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

    /// Sets up the base class' vtable; the original defines this out of line.
    TagProcessorBase();
    virtual ~TagProcessorBase();

    virtual void Process(u32 code, PrintContext<T>* context);
    virtual void CalculateRect(Rectangle* rect, PrintContext<T>* context, u32 code);
    virtual void BeginPrint(PrintContext<T>* context);
    virtual void EndPrint(PrintContext<T>* context);
    virtual void BeginCalculateRect(PrintContext<T>* context);
    virtual void EndCalculateRect(PrintContext<T>* context);
    /// Writes the tag-replaced text to out and reports its length and line count.
    virtual s32 Preprocess(T* out, u32* out_length, u32* line_count, u32 out_capacity, const T* str,
                           u32 length, s32 arg, s32 max_line_count, bool flag, void* context);
};

}  // namespace nn::font
