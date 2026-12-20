#pragma once

#include <iostream>
#include <string>

#include "document.h"

// saves and loads documents, the file format is up to an implementation
class DocumentStorage {
public:
    virtual ~DocumentStorage() = default;
    virtual void Save(const Document& document, const std::string& path) const = 0;
    [[nodiscard]] virtual Document Load(const std::string& path) const = 0;
};

// stub of a storage in a text file
class TextFileStorage : public DocumentStorage {
public:
    void Save(const Document& document, const std::string& path) const override {
        std::cout << "save " << document.Primitives().size() << " primitives to " << path << '\n';
    }

    [[nodiscard]] Document Load(const std::string& path) const override {
        std::cout << "load document from " << path << '\n';
        return Document{};
    }
};
