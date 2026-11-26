
#include "Article.h"

Article::Article(
    const std::string& id,
    const std::string& title,
    const std::string& author,
    int publicationYear,
    const std::string& description,
    const std::string& resourceUrl,
    const std::string& doi
)
    : Resource(
        id,
        title,
        author,
        publicationYear,
        description,
        resourceUrl
    ),
    doi(doi)
{
}

const std::string& Article::getDoi() const
{
    return doi;
}

std::string Article::getResourceType() const
{
    return "Article";
}
