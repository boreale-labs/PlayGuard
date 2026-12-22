// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/log_privacy.hpp"

#include "util/klog.hpp"
#include "util/log_files.hpp"
#include "util/paths.hpp"
#include "util/privacy.hpp"

namespace log_privacy
{

namespace
{
bool clean_file(const std::string& path)
{
    std::string text;
    if (!paths::file_exists(path) || !paths::read_file(path, text)) return false;
    const std::string clean = privacy::hide(text);
    if (clean == text) return false;
    std::string why;
    if (paths::atomic_write(path, clean, &why)) return true;
    klog::warn("logs", "{} not cleaned: {}", path, why);
    return false;
}
}   // namespace

size_t clean_logs(const std::string& reports, const std::string& crashes, const std::string& sessions,
                  const std::string& current)
{
    size_t cleaned = 0;
    for (const std::string& name : log_files::list(reports, log_files::REPORT)) cleaned += clean_file(reports + "/" + name);
    for (const std::string& name : log_files::list(crashes, log_files::CRASH)) cleaned += clean_file(crashes + "/" + name);
    for (const std::string& name : log_files::list(sessions, log_files::SESSION)) {
        if (name == current) continue;
        cleaned += clean_file(sessions + "/" + name);
        for (unsigned part = 1; part <= log_files::MAX_PARTS; part++)
            cleaned += clean_file(sessions + "/" + name + "." + std::to_string(part));
    }
    return cleaned;
}

}   // namespace log_privacy
