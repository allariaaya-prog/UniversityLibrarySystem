
#include "Resource.h"

Resource::Resource(
    const std::string& id,
    const std::string& title,
    const std::string& author,
    int publicationYear,
    const std::string& description,
    const std::string& resourceUrl
)
    : id(id),
    title(title),
    author(author),
    publicationYear(publicationYear),
    description(description),
    resourceUrl(resourceUrl)
{
}

Resource::~Resource() = default;

const std::string& Resource::getId() const
{
    return id;
}

const std::string& Resource::getTitle() const
{
    return title;
}

const std::string& Resource::getAuthor() const
{
    return author;
}

int Resource::getPublicationYear() const
{
    return publicationYear;
}

const std::string& Resource::getDescription() const
{
    return description;
}

const std::string& Resource::getResourceUrl() const
{
    return resourceUrl;
}
