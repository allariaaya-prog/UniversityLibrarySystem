#include "ExternalLinkOpener.h"

#include <Windows.h>
#include <Shellapi.h>

#include <algorithm>
#include <cctype>
#include <cstdint>

#pragma comment(lib, "Shell32.lib")

bool ExternalLinkOpener::open(const std::string& url) const
{
    if (url.empty())
        return false;

    std::string normalizedUrl = url;

    std::transform(
        normalizedUrl.begin(),
        normalizedUrl.end(),
        normalizedUrl.begin(),
        [](unsigned char ch)
        {
            return static_cast<char>(std::tolower(ch));
        }
    );

    if (normalizedUrl.find("https://") != 0 &&
        normalizedUrl.find("http://") != 0)
    {
        return false;
    }

    HINSTANCE result = ShellExecuteA(
        nullptr,
        "open",
        url.c_str(),
        nullptr,
        nullptr,
        SW_SHOWNORMAL
    );

    return reinterpret_cast<std::intptr_t>(result) > 32;
}