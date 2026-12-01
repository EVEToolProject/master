# GUI conventions

Existing UI uses GTK4/gtkmm (the source build currently requires gtkmm >= 4.10). Verify the current build requirements when changing dependencies. One application and GTK main loop are owned by the main GUI; GTK operations run on the GUI thread. Modules provide widgets and views rather than separate application loops.

## Reloadable GUI modules

Prefer composition over inheritance from GTK/gtkmm classes. Encapsulate a standard GTK root widget as a member of an ordinary C++ class and expose it through a suitable accessor (for example `GetWidget()`). Use standard signals and event controllers for events; use `Gtk::DrawingArea::set_draw_func()` for custom drawing when sufficient. Avoid registering custom GTypes in unloadable libraries. If a custom type is genuinely necessary, discuss how permanent GObject metadata will refer only to code/data in non-unloaded libraries, or use a documented non-reloadable component.

Rationale: GObject's static type registrations persist; arbitrary GType unregistration is not supported. Gtkmm's virtual-method trampolines may live in gtkmm itself, but this is not a general guarantee of safe plugin unloading. GTypeModule is not a dependable solution for physical code unloading on modern GLib. Do not assume a derived gtkmm class is safe merely because all instances were destroyed. Composition avoids unnecessary custom type registration but does not by itself guarantee safe unloading.

## Ownership and cleanup

Before unloading, consumers must detach module-provided GUI from the parent containers and release all references, including wrappers, underlying objects and retained event controllers, models and bindings as applicable. The module must clear signals, draw callbacks, sources/timers, asynchronous callbacks and worker activity; ensure no queued invocation or callback destructor can enter unmapped code. GUI cleanup must execute on the GTK thread. Do not create GTK objects at library static initialization time. Define member destruction order and ownership so callbacks do not outlive captured objects.

Framework is generic: widget-specific cleanup belongs in consumer callbacks and module code, not ModuleFramework. Standard widgets and shared GTK/gtkmm libraries remain available for the process lifetime. A host-side stable forwarding wrapper is an option only when needed, not a blanket requirement.

A preliminary review of existing pages suggested most subclassing is for encapsulation rather than overriding GTK behavior; verify every affected class before conversion. Prove repeated actual unload and fresh reload with a representative GUI module before broad migration. See [Module lifecycle](ModuleLifecycle.md).
