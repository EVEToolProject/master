# EVETool

Central integration repository for a modular desktop toolkit for EVE Online.

Project-wide instructions: [AGENTS.md](AGENTS.md). Intended design: [Architecture](docs/Architecture.md). Module contracts: [Module system](docs/ModuleSystem.md).

## Build and run

Use a C++20 compiler, CMake 3.20 or later, pkg-config, and the GTK4/gtkmm 4
development libraries on Linux or WSL.

```sh
git submodule update --init
cmake -S . -B build
cmake --build build
./build/bin/EVETool
```

EVETool registers its known runtime modules at startup and searches for their
libraries in the `modules/` directory next to its executable. Missing registered
modules remain visible and discovery is retried on Load.
Create an optional `modules.conf` next to the executable to add search
directories, one path per line. Relative paths start from the config file's
directory.

Select HelloWorld and click **Load**. Both the module's **Say hello from module**
button and the application's **Call HelloWorld from EVETool** button display a
message. Click **Unload** to remove the module widget. The application button
remains available and reports that HelloWorld is unavailable until it is loaded
again. If the library remains mapped after Unload, the UI reports an error and
blocks reopening until the old mapping disappears.

To try hot reload, change the module button's message in
`modules/HelloWorld/HelloWorld.cpp`, run
`cmake --build build --target HelloWorld` while EVETool is open, and click
**Reload**. Click the module button to see the new message.

Use `-DEVETOOL_BUILD_HELLOWORLD=OFF` in a fresh build directory to build only the
application and framework.
