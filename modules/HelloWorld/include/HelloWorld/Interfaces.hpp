#pragma once

namespace Gtk
{
class Widget;
}

namespace HelloWorld
{
inline constexpr char moduleId[] = "HelloWorld";

class Greeting
{
public:
    static constexpr char id[] = "HelloWorld.Greeting";

    virtual ~Greeting() = default;
    virtual const char* message() const noexcept = 0;
};

class Panel
{
public:
    static constexpr char id[] = "HelloWorld.Panel";

    virtual ~Panel() = default;
    virtual Gtk::Widget& widget() noexcept = 0;
};
}
