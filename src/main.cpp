#include <ModuleFramework/ModuleManager.hpp>
#include <optional>

#ifdef EVETOOL_WITH_HELLOWORLD
#include <HelloWorld/Interfaces.hpp>
#endif

#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/listbox.h>
#include <gtkmm/scrolledwindow.h>

namespace
{
enum class Action { Load, Unload, Reload };

#ifdef EVETOOL_WITH_HELLOWORLD
constexpr ModuleFramework::Version helloVersion{2, 0};
#endif

std::string moduleName(std::uint32_t id)
{
#ifdef EVETOOL_WITH_HELLOWORLD
    if (id == HelloWorld::moduleId)
        return "HelloWorld";
#endif
    return std::to_string(id);
}

class Window
{
public:
    explicit Window(const std::filesystem::path& directory)
        : manager(ModuleFramework::ModuleManager::instance())
    {
        this->manager.addSearchPath(directory / "modules");
        this->manager.addSearchPathsFromConfig(directory / "modules.conf");
#ifdef EVETOOL_WITH_HELLOWORLD
        this->manager.registerModules({HelloWorld::moduleId});
#endif
        this->window.set_title("EVETool");
        this->window.set_default_size(460, 320);
        this->content.set_margin(16);
        this->window.set_child(this->content);

        this->content.append(this->modules);
        this->modules.set_selection_mode(Gtk::SelectionMode::SINGLE);

        this->content.append(this->controls);
        this->controls.append(this->load);
        this->controls.append(this->unload);
        this->controls.append(this->reload);
        this->content.append(this->operationStatus);
        this->operationStatus.set_xalign(0);
        this->operationStatus.set_wrap(true);
        this->errorLog.set_xalign(0);
        this->errorLog.set_wrap(true);
        this->errorLog.set_selectable(true);
        this->logScroll.set_min_content_height(60);
        this->logScroll.set_child(this->errorLog);
        this->content.append(this->logScroll);

#ifdef EVETOOL_WITH_HELLOWORLD
        this->content.append(this->hostButton);
        this->content.append(this->hostStatus);
        this->content.append(this->panelBox);
        this->hostButton.signal_clicked().connect([this] {
            if (auto access = this->hello ? this->hello->greeting.acquire()
                                          : ModuleFramework::Export<HelloWorld::Greeting>::Access{})
            {
                std::string message;
                access.call<&HelloWorld::Greeting::message>(message);
                this->hostStatus.set_text(message);
            }
            else
                this->hostStatus.set_text("HelloWorld is unavailable.");
        });
#endif

        this->load.signal_clicked().connect([this] { this->operate(::Action::Load); });
        this->unload.signal_clicked().connect([this] { this->operate(::Action::Unload); });
        this->reload.signal_clicked().connect([this] { this->operate(::Action::Reload); });
        this->modules.signal_row_selected().connect([this](Gtk::ListBoxRow*) { this->updateControls(); });
        this->updateControls();
        if (this->moduleIds.empty())
            this->operationStatus.set_text("No modules registered.");
    }

    ~Window()
    {
        this->manager.shutdown();
    }

    void present(Gtk::Application& application)
    {
        application.add_window(this->window);
        this->window.present();
    }

private:
#ifdef EVETOOL_WITH_HELLOWORLD
    struct HelloExports
    {
        explicit HelloExports(::Window& owner)
            : greeting(owner.manager.acquire<HelloWorld::Greeting>(
                  HelloWorld::moduleId, ::helloVersion, &::Window::detachHelloWorld, &owner)),
              panel(owner.manager.acquire<HelloWorld::Panel>(
                  HelloWorld::moduleId, ::helloVersion, &::Window::detachHelloWorld, &owner))
        {
            this->panel.changeGroup(this->greeting);
        }

        ModuleFramework::Export<HelloWorld::Greeting> greeting;
        ModuleFramework::Export<HelloWorld::Panel> panel;
    };

    static void detachHelloWorld(void* context) noexcept
    {
        auto& owner = *static_cast<::Window*>(context);
        if (auto* widget = owner.panelBox.get_first_child())
            owner.panelBox.remove(*widget);
        owner.hello.reset();
        owner.hostStatus.set_text("");
    }

    void attachHelloWorld()
    {
        auto& exports = this->hello.emplace(*this);
        if (auto access = exports.panel.acquire())
            access.call<&HelloWorld::Panel::attach>(this->panelBox);
        this->hostStatus.set_text("");
    }
#endif

    void operate(::Action action)
    {
        const auto* selected = this->modules.get_selected_row();
        if (!selected)
            return;

        const auto id = this->moduleIds[selected->get_index()];
        std::optional<ModuleFramework::Version> required;
#ifdef EVETOOL_WITH_HELLOWORLD
        if (id == HelloWorld::moduleId)
            required = ::helloVersion;
#endif

        ModuleFramework::Result result;
        switch (action)
        {
            case ::Action::Load:
                result = this->manager.load(id, required);
                break;
            case ::Action::Unload:
                result = this->manager.unload(id);
                break;
            case ::Action::Reload:
                result = this->manager.reload(id, required);
                break;
        }

#ifdef EVETOOL_WITH_HELLOWORLD
        if (result.ok && action != ::Action::Unload && id == HelloWorld::moduleId)
            this->attachHelloWorld();
#endif
        this->operationStatus.set_text(result.message);
        if (!result.ok)
        {
            auto log = this->errorLog.get_text().raw();
            if (!log.empty())
                log += '\n';
            log += ::moduleName(id) + ": " + result.message;
            this->errorLog.set_text(log);
        }
        this->updateControls();
    }

    void updateControls()
    {
        if (this->updatingControls)
            return;
        this->updatingControls = true;

        const auto discovered = this->manager.modules();
        std::vector<std::uint32_t> ids;
        for (const auto& info : discovered)
            ids.push_back(info.id);

        if (ids != this->moduleIds)
        {
            std::optional<std::uint32_t> previous;
            if (const auto* selected = this->modules.get_selected_row())
                previous = this->moduleIds[selected->get_index()];

            while (auto* child = this->modules.get_first_child())
                this->modules.remove(*child);

            this->rows.clear();
            this->moduleIds = std::move(ids);
            Gtk::ListBoxRow* selection = nullptr;
            for (std::size_t index = 0; index < discovered.size(); ++index)
            {
                const auto& info = discovered[index];
                auto* label = Gtk::make_managed<Gtk::Label>(::moduleName(info.id));
                label->set_xalign(0);
                label->set_margin(6);
                this->modules.append(*label);
                this->rows.push_back(label);
                if (info.id == previous)
                    selection = this->modules.get_row_at_index(index);
            }
            if (!selection)
                selection = this->modules.get_row_at_index(0);
            if (selection)
                this->modules.select_row(*selection);
        }

        for (std::size_t index = 0; index < discovered.size(); ++index)
        {
            const auto& info = discovered[index];
            const bool loaded = this->manager.isLoaded(info.id);
            std::string description = ::moduleName(info.id);
            if (info.version)
                description += " " + std::to_string(info.version->major) + "." + std::to_string(info.version->minor);
            if (loaded)
                description += "   Loaded";
            else if (ModuleFramework::hasStatus(info.status, ModuleFramework::LibraryStatus::Opened))
                description += "   Handle still open";
            else if (!info.statusError.empty())
                description += "   Mapping check failed: " + info.statusError;
            else if (!ModuleFramework::hasStatus(info.status, ModuleFramework::LibraryStatus::NotMapped))
                description += "   Still mapped";
            else if (ModuleFramework::hasStatus(info.status, ModuleFramework::LibraryStatus::Found))
                description += "   Unloaded";
            else
                description += "   Not found";
            this->rows[index]->set_text(description);
        }

        const auto* selected = this->modules.get_selected_row();
        const bool loaded = selected && this->manager.isLoaded(this->moduleIds[selected->get_index()]);
        const bool opened = selected && ModuleFramework::hasStatus(
            discovered[selected->get_index()].status, ModuleFramework::LibraryStatus::Opened);
        const bool mappingNotConfirmedAbsent = selected
            && !ModuleFramework::hasStatus(discovered[selected->get_index()].status, ModuleFramework::LibraryStatus::NotMapped);
        this->load.set_sensitive(selected && !loaded);
        this->unload.set_sensitive(loaded || opened || mappingNotConfirmedAbsent);
        this->reload.set_sensitive(loaded);
        this->updatingControls = false;
    }

    Gtk::ApplicationWindow window;
    Gtk::Box content{Gtk::Orientation::VERTICAL, 10};
    Gtk::ListBox modules;
    std::vector<Gtk::Label*> rows;
    std::vector<std::uint32_t> moduleIds;
    bool updatingControls = false;
    Gtk::Box controls{Gtk::Orientation::HORIZONTAL, 6};
    Gtk::Button load{"Load"};
    Gtk::Button unload{"Unload"};
    Gtk::Button reload{"Reload"};
    Gtk::Label operationStatus;
    Gtk::Label errorLog;
    Gtk::ScrolledWindow logScroll;
#ifdef EVETOOL_WITH_HELLOWORLD
    Gtk::Button hostButton{"Call HelloWorld from EVETool"};
    Gtk::Label hostStatus;
    Gtk::Box panelBox{Gtk::Orientation::VERTICAL};
    std::optional<::Window::HelloExports> hello;
#endif
    ModuleFramework::ModuleManager& manager;
};
}

int main(int argc, char** argv)
{
    const auto application = Gtk::Application::create("io.github.evetoolproject.EVETool");
    std::unique_ptr<::Window> window;
    application->signal_activate().connect([&] {
        if (!window)
        {
            std::error_code error;
            auto executable = std::filesystem::read_symlink("/proc/self/exe", error);
            window = std::make_unique<::Window>(executable.parent_path());
        }
        window->present(*application);
    });
    return application->run(argc, argv);
}
