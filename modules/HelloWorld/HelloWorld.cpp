#include <HelloWorld/Interfaces.hpp>
#include <ModuleFramework/Module.hpp>

#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <sigc++/connection.h>

#include <cstring>
#include <new>

namespace
{
constexpr ModuleFramework::Metadata metadata{HelloWorld::moduleId, {1, 0}};

class HelloWorldModule final : public ModuleFramework::Module, public HelloWorld::Greeting, public HelloWorld::Panel
{
public:
    HelloWorldModule()
    {
        this->view.append(this->button);
        this->view.append(this->status);
        this->click = this->button.signal_clicked().connect([this] {
            this->status.set_text("Hello from the module button!");
        });
    }

    ~HelloWorldModule() override
    {
        this->click.disconnect();
    }

    void* findExport(const char* interfaceId) noexcept override
    {
        if (std::strcmp(interfaceId, HelloWorld::Greeting::id) == 0)
            return static_cast<HelloWorld::Greeting*>(this);
        if (std::strcmp(interfaceId, HelloWorld::Panel::id) == 0)
            return static_cast<HelloWorld::Panel*>(this);
        return nullptr;
    }

    const char* message() const noexcept override
    {
        return "Hello from HelloWorld!";
    }

    Gtk::Widget& widget() noexcept override
    {
        return this->view;
    }

private:
    Gtk::Box view{Gtk::Orientation::VERTICAL, 6};
    Gtk::Button button{"Say hello from module"};
    Gtk::Label status;
    sigc::connection click;
};
}

extern "C" const ModuleFramework::Metadata* module_framework_metadata_v1() noexcept
{
    return &::metadata;
}

extern "C" ModuleFramework::Module* module_framework_create_v1() noexcept
{
    return new (std::nothrow) ::HelloWorldModule;
}

extern "C" void module_framework_destroy_v1(ModuleFramework::Module* module) noexcept
{
    delete module;
}
