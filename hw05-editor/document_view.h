#pragma once

#include <iostream>

#include "document.h"

// view: draws the primitives of the document it shows
class DocumentView {
public:
    explicit DocumentView(const Document& document) : document_(document) {}

    void Draw() const {
        std::cout << "paint\n";
        for (const auto& entry : document_.Primitives()) {
            entry.primitive->Draw();
        }
    }

private:
    const Document& document_;
};
