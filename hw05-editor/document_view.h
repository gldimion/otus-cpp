#pragma once

#include "document.h"

// view: draws the primitives of a document
class DocumentView {
public:
    void Draw(const Document& document) const {
        for (const auto& entry : document.Primitives()) {
            entry.primitive->Draw();
        }
    }
};
