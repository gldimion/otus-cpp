#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "document.h"
#include "document_storage.h"
#include "document_view.h"
#include "primitives.h"

// controller: turns user actions into changes of the document
class EditorController {
public:
    explicit EditorController(std::unique_ptr<DocumentStorage> storage)
        : storage_(std::move(storage)) {}

    void NewDocument() {
        std::cout << "new document\n";
        document_ = Document{};
    }

    void ImportDocument(const std::string& path) {
        std::cout << "import document from " << path << '\n';
        document_ = storage_->Load(path);
    }

    void ExportDocument(const std::string& path) const {
        std::cout << "export document to " << path << '\n';
        storage_->Save(document_, path);
    }

    PrimitiveId CreatePrimitive(std::unique_ptr<Primitive> primitive) {
        PrimitiveId id = document_.Add(std::move(primitive));
        std::cout << "create primitive " << id << '\n';
        return id;
    }

    void DeletePrimitive(PrimitiveId id) {
        std::cout << "delete primitive " << id << '\n';
        document_.Remove(id);
    }

    // called when the GUI asks to repaint the window
    void Paint() const {
        std::cout << "paint\n";
        view_.Draw(document_);
    }

private:
    std::unique_ptr<DocumentStorage> storage_;
    Document document_;
    DocumentView view_;
};
