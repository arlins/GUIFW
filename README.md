## 🎨 What is GUIFW

GUIFW is a lightweight DirectUI (windowless/logical-widget) UI framework for Windows, designed to help developers build custom skins and modern user interfaces for Windows desktop applications.

Unlike traditional HWND-heavy control hierarchies, GUIFW renders UI elements logically within a host window, making custom skinning, flexible layouts, and visual styling much easier to maintain. Based on its `core` foundation, you can extend custom widgets, dialogs, and XML-driven layouts into a complete UI and skinning library.

<img src="support-files/1.png" width="400"/>
<img src="support-files/2.png" width="400"/>
<img src="support-files/3.png" width="400"/>
<img src="support-files/4.png" width="400"/>

## 🏗️ Architecture Overview

The diagram below illustrates the GUIFW architecture. At the foundation is the `core` module, which provides essential infrastructure for upper layers and external callers. Built on top of `core`, various widgets, dialogs, and features can be extended into a full-featured skinning library[cite: 7].

<img src="support-files/5.png" height="360" />

1. **`xmlui`**: Implements dynamic UI creation (e.g., loading interface definitions from XML).
2. **`layout`**: Handles logical layout arrangement for all `GuiWidget` elements inside a `GuiFrameWindow`, supporting `HBox` (horizontal) and `VBox` (vertical) layouts.
3. **`application`**: Serves as the main entry point of the program; all messages pass through it and are dispatched to the corresponding windows.
4. **`skinmanager`**: Manages theme/skin switching and broadcasts skin-change notifications.
5. **`window`**: The base class for all windows (`GuiFrameWindow`), which manages `GuiWidget` instances and coordinates rendering and event dispatching.
6. **`widget`**: The basic visual/logical building block inside a window (`GuiWidget`). A window consists of multiple widgets, all controls inherit from it, and the UI hierarchy forms a tree of widget nodes.
7. **`painter`**: Associated with each window. During rendering, the window's painter is passed to widgets in the dirty/invalidated region. GUIFW uses GDI+ as its drawing engine—conceptually wrapping drawing operations onto a window-related bitmap so all widgets draw onto that bitmap and compose the final window image.
8. **`eventdispatcher`**: Dispatches events in two stages: from `application` to windows, and from windows to target `widget` instances.

## 🛠️ Build Instructions

1. Clone the repository.
2. Run `./make.bat`.
3. Open `./build/guifwapp.sln` and build/debug.

>Note: Set `app` as the startup project. Visual Studio 2008 or later is required.

## 📖 Learn More

http://blog.csdn.net/sllins/article/details/38354493

## 📜 License

[MIT](LICENSE)