# GUI

Use GTK4/gtkmm with one host application/main loop.

- Use composition instead of GTK/gtkmm widget inheritance for new GUI classes and convert existing classes during module extraction. Ordinary C++ classes contain standard GTK widgets and expose a root widget accessor. Prefer signals, event controllers and draw callbacks over virtual overrides.
- Reloadable modules must not register custom GTypes referencing unloadable code. Exceptions require an explicitly approved lifetime design.
- The host detaches module UI and releases its references through consumer cleanup callbacks; module code cleans up its own callbacks and widgets. GUI cleanup runs on the GTK thread. ModuleFramework remains GTK-independent.
