
#include "Book.h"

Book::Book(
    const std::string& id,
    const std::string& title,
    const std::string& author,
    int publicationYear,
    const std::string& description,
    const std::string& resourceUrl,
    const std::string& isbn
)
    : Resource(
        id,
        title,
        author,
        publicationYear,
        description,
        resourceUrl
    ),
    isbn(isbn)
{
}

const std::string& Book::getIsbn() const
{
    return isbn;
}

std::string Book::getResourceType() const
{
    return "Book";
}
