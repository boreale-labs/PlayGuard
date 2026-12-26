// The diagnostic report's timings: none here.
#pragma once

namespace perf
{
struct Timed
{
    explicit Timed(const char*) {}
    ~Timed() {}
};
struct SystemApplet
{
    SystemApplet() {}
    ~SystemApplet() {}
};
}   // namespace perf
