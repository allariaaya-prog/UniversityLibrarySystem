#pragma once

#include <string>

class ExternalLinkOpener
{
public:
    bool open(const std::string& url) const;
};
