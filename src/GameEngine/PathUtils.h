#ifndef PATHUTILS_H
#define PATHUTILS_H

#include <filesystem>
#include <string>

namespace PathUtils
{
    inline std::string ResolveDataPath(const std::string& path)
    {
        namespace fs = std::filesystem;

        const fs::path direct(path);
        if (fs::exists(direct))
            return direct.string();

        const fs::path fromBuild = fs::path("build") / "src" / path;
        if (fs::exists(fromBuild))
            return fromBuild.string();

        const fs::path fromSource = fs::path("src") / path;
        if (fs::exists(fromSource))
            return fromSource.string();

        return path;
    }
}

#endif //PATHUTILS_H
