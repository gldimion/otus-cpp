#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "document.h"
#include "document_storage.h"
#include "primitives.h"

// controller: turns user actions into changes of the document
class EditorController {
public:
    explicit EditorController(Document& document) : document_(document) {}

    void NewDocument() {
        std::cout << "new document\n";
        document_ = Document{};
    }

    void ImportDocument(const DocumentStorage& storage, const std::string& path) {
        std::cout << "import document from " << path << '\n';
        document_ = storage.Load(path);
    }

    void ExportDocument(const DocumentStorage& storage, const std::string& path) const {
        std::cout << "export document to " << path << '\n';
        storage.Save(document_, path);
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

private:
    Document& document_;
};
