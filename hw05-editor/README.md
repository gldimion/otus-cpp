# Editor

Skeleton of a simple vector graphic editor built on MVC and polymorphism.

- Model: `Document` owns its primitives and gives each one an id. `Primitive` is implemented by
  `Line`, `Rectangle` and `Circle`, each of them is built from basic operations of a `Canvas`.
- View: `DocumentView` draws the document it shows on a `Canvas`, `ConsoleCanvas` prints to the
  console.
- Controller: `EditorController` turns user actions into changes of the document. A file is
  imported and exported with a `DocumentStorage` chosen in the file dialog.
- GUI event handlers and `main`, which wires the model, the view and the controller, are in
  `main.cpp`.

New primitives, canvases and file formats are added as new classes without changing the rest.

```mermaid
classDiagram
    direction TB

    class GuiHandlers {
        <<main.cpp>>
        +OnNewDocument(controller)
        +OnImport(controller, storage, path)
        +OnExport(controller, storage, path)
        +OnCreateLine(controller, from, to)
        +OnCreateRectangle(controller, top_left, width, height)
        +OnCreateCircle(controller, center, radius)
        +OnDeletePrimitive(controller, id)
        +OnPaint(view)
    }

    class EditorController {
        +NewDocument()
        +ImportDocument(storage, path)
        +ExportDocument(storage, path)
        +CreatePrimitive(primitive) PrimitiveId
        +DeletePrimitive(id)
    }

    class Document {
        +Add(primitive) PrimitiveId
        +Remove(id)
        +Primitives() vector~Entry~
    }

    class Entry {
        <<struct>>
        +PrimitiveId id
        +unique_ptr~Primitive~ primitive
    }

    class DocumentView {
        +Draw()
    }

    class Primitive {
        <<interface>>
        +Draw(canvas)
    }

    class Line {
        +Line(from, to)
    }

    class Rectangle {
        +Rectangle(top_left, width, height)
    }

    class Circle {
        +Circle(center, radius)
    }

    class Canvas {
        <<interface>>
        +Clear()
        +DrawLine(from, to)
        +DrawPolygon(vertices)
        +DrawEllipse(center, radius_x, radius_y)
    }

    class ConsoleCanvas

    class DocumentStorage {
        <<interface>>
        +Save(document, path)
        +Load(path) Document
    }

    class TextFileStorage

    class Point {
        <<struct>>
        +int x
        +int y
    }

    GuiHandlers ..> EditorController : user actions
    GuiHandlers ..> DocumentView : repaint
    GuiHandlers ..> Primitive : creates

    EditorController --> Document : changes
    EditorController ..> DocumentStorage : import and export

    DocumentView --> Document : shows
    DocumentView --> Canvas : draws on

    Document *-- "0..*" Entry : owns
    Entry *-- "1" Primitive : owns

    Line ..|> Primitive
    Rectangle ..|> Primitive
    Circle ..|> Primitive
    Primitive ..> Canvas : draws on

    ConsoleCanvas ..|> Canvas
    TextFileStorage ..|> DocumentStorage
    DocumentStorage ..> Document : saves and loads

    Line *-- "2" Point
    Rectangle *-- "1" Point
    Circle *-- "1" Point
```
