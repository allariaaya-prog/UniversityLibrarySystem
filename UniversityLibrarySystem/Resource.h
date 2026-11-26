
#pragma once

#include <string>

class Resource
{
private:
    std::string id;
    std::string title;
    std::string author;
    int publicationYear;
    std::string description;
    std::string resourceUrl;

public:
    Resource(
        const std::string& id,
        const std::string& title,
        const std::string& author,
        int publicationYear,
        const std::string& description,
        const std::string& resourceUrl
    );

    virtual ~Resource();

    const std::string& getId() const;
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getPublicationYear() const;
    const std::string& getDescription() const;
    const std::string& getResourceUrl() const;

    virtual std::string getResourceType() const = 0;
};
