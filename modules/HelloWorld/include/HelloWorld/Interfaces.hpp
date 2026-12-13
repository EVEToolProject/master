#pragma once

#include <cstdint>
#include <string>

namespace Gtk
{
class Box;
}

namespace HelloWorld
{
inline constexpr std::uint32_t moduleId = 1;

class Greeting
{
public:
    static constexpr char id[] = "HelloWorld.Greeting";

    virtual ~Greeting() = default;
    virtual void message(std::string& output) const noexcept = 0;
};

class Panel
{
public:
    static constexpr char id[] = "HelloWorld.Panel";

    virtual ~Panel() = default;
    virtual void attach(Gtk::Box& container) noexcept = 0;
};
}
