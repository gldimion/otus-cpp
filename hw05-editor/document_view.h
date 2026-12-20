#pragma once

#include "canvas.h"
#include "document.h"

// view: draws the primitives of the document it shows on its canvas
class DocumentView {
public:
    DocumentView(const Document& document, Canvas& canvas) : document_(document), canvas_(canvas) {}

    void Draw() const {
        canvas_.Clear();
        for (const auto& entry : document_.Primitives()) {
            entry.primitive->Draw(canvas_);
        }
    }

private:
    const Document& document_;
    Canvas& canvas_;
};
