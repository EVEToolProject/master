#pragma once

#include <cstdint>

namespace Gtk
{
class Widget;
}

namespace HelloWorld
{
inline constexpr std::uint32_t moduleId = 1;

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
