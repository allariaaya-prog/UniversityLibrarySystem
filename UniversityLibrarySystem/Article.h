#pragma once


#pragma once

#include "Resource.h"
#include <string>

class Article : public Resource
{
private:
    std::string doi;

public:
    Article(
        const std::string& id,
        const std::string& title,
        const std::string& author,
        int publicationYear,
        const std::string& description,
        const std::string& resourceUrl,
        const std::string& doi
    );

    const std::string& getDoi() const;

    std::string getResourceType() const override;
};

