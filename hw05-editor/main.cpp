#include <memory>
#include <string>

#include "canvas.h"
#include "document.h"
#include "document_storage.h"
#include "document_view.h"
#include "editor_controller.h"
#include "primitives.h"

// GUI event handlers

void OnNewDocument(EditorController& controller) { controller.NewDocument(); }

// storage for the format chosen in the file dialog
void OnImport(EditorController& controller, const DocumentStorage& storage,
              const std::string& path) {
    controller.ImportDocument(storage, path);
}

// storage for the format chosen in the file dialog
void OnExport(const EditorController& controller, const DocumentStorage& storage,
              const std::string& path) {
    controller.ExportDocument(storage, path);
}

void OnCreateLine(EditorController& controller, Point from, Point to) {
    controller.CreatePrimitive(std::make_unique<Line>(from, to));
}

void OnCreateRectangle(EditorController& controller, Point top_left, int width, int height) {
    controller.CreatePrimitive(std::make_unique<Rectangle>(top_left, width, height));
}

void OnCreateCircle(EditorController& controller, Point center, int radius) {
    controller.CreatePrimitive(std::make_unique<Circle>(center, radius));
}

// id of the primitive selected in the GUI
void OnDeletePrimitive(EditorController& controller, PrimitiveId id) {
    controller.DeletePrimitive(id);
}

// called when the GUI asks to repaint the window
void OnPaint(const DocumentView& view) { view.Draw(); }

int main() {
    ConsoleCanvas canvas;
    TextFileStorage text_storage;

    Document document;                      // model
    DocumentView view(document, canvas);    // view
    EditorController controller(document);  // controller

    OnNewDocument(controller);
    OnCreateLine(controller, {0, 0}, {10, 10});
    OnCreateRectangle(controller, {5, 5}, 20, 10);
    OnCreateCircle(controller, {15, 15}, 7);
    OnPaint(view);
    OnDeletePrimitive(controller, 2);
    OnPaint(view);
    OnExport(controller, text_storage, "drawing.txt");
    OnImport(controller, text_storage, "drawing.txt");
    return 0;
}
