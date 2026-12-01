
#include "DataManager.h"
#include "Book.h"
#include "Article.h"

#include <fstream>
#include <iomanip>


bool DataManager::saveToFile(
    const CatalogManager& catalog,
    const std::string& filename
) const
{
    std::ofstream file(filename);

    if (!file.is_open())
        return false;

    const std::vector<const Resource*> resources =
        catalog.getAllResources();

    for (const Resource* resource : resources)
    {
        if (resource == nullptr)
            continue;

        if (const Book* book = dynamic_cast<const Book*>(resource))
        {
            file << "BOOK "
                << std::quoted(book->getId()) << " "
                << std::quoted(book->getTitle()) << " "
                << std::quoted(book->getAuthor()) << " "
                << book->getPublicationYear() << " "
                << std::quoted(book->getDescription()) << " "
                << std::quoted(book->getResourceUrl()) << " "
                << std::quoted(book->getIsbn())
                << '\n';
        }
        else if (const Article* article =
            dynamic_cast<const Article*>(resource))
        {
            file << "ARTICLE "
                << std::quoted(article->getId()) << " "
                << std::quoted(article->getTitle()) << " "
                << std::quoted(article->getAuthor()) << " "
                << article->getPublicationYear() << " "
                << std::quoted(article->getDescription()) << " "
                << std::quoted(article->getResourceUrl()) << " "
                << std::quoted(article->getDoi())
                << '\n';
        }
    }

    return file.good();
}
