#include <memory>
#include <string>

#include "document.h"
#include "document_storage.h"
#include "editor_controller.h"
#include "primitives.h"

// GUI event handlers

void OnNewDocument(EditorController& controller) { controller.NewDocument(); }

void OnImport(EditorController& controller, const std::string& path) {
    controller.ImportDocument(path);
}

void OnExport(const EditorController& controller, const std::string& path) {
    controller.ExportDocument(path);
}

void OnCreateLine(EditorController& controller, Point from, Point to) {
    controller.CreatePrimitive(std::make_unique<Line>(from, to));
}

void OnCreateRectangle(EditorController& controller, Point corner, int width, int height) {
    controller.CreatePrimitive(std::make_unique<Rectangle>(corner, width, height));
}

void OnCreateCircle(EditorController& controller, Point center, int radius) {
    controller.CreatePrimitive(std::make_unique<Circle>(center, radius));
}

// id of the primitive selected in the GUI
void OnDeletePrimitive(EditorController& controller, PrimitiveId id) {
    controller.DeletePrimitive(id);
}

void OnPaint(const EditorController& controller) { controller.Paint(); }

int main() {
    EditorController controller(std::make_unique<TextFileStorage>());

    OnNewDocument(controller);
    OnCreateLine(controller, {0, 0}, {10, 10});
    OnCreateRectangle(controller, {5, 5}, 20, 10);
    OnCreateCircle(controller, {15, 15}, 7);
    OnPaint(controller);
    OnDeletePrimitive(controller, 2);
    OnPaint(controller);
    OnExport(controller, "drawing.txt");
    OnImport(controller, "drawing.txt");
    return 0;
}
