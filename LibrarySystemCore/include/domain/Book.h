
#pragma once

#include "Resource.h"
#include <string>

class Book : public Resource
{
private:
    std::string isbn;

public:
    Book(
        const std::string& id,
        const std::string& title,
        const std::string& author,
        int publicationYear,
        const std::string& description,
        const std::string& resourceUrl,
        const std::string& isbn
    );

    const std::string& getIsbn() const;

    std::string getResourceType() const override;
};
