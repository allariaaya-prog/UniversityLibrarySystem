
#include "DataManager.h"
#include "Book.h"
#include "Article.h"
#include "Resource.h"

#include <fstream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include <ctime>
#include <unordered_set>
#include <utility>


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


bool DataManager::loadFromFile(
    CatalogManager& catalog,
    const std::string& filename
) const
{
    std::ifstream file(filename);

    if (!file.is_open())
        return false;

    // Store parsed resources temporarily before modifying the catalog.
    std::vector<std::unique_ptr<Resource>> loadedResources;
    std::unordered_set<std::string> loadedIds;

    std::string resourceType;

    // Get the current year once before processing records.
    std::time_t now = std::time(nullptr);
    std::tm localTime{};

    if (localtime_s(&localTime, &now) != 0)
        return false;

    const int currentYear = localTime.tm_year + 1900;

    // Check whether a required string field is empty.
    auto isEmpty = [](const std::string& value)
        {
            return value.find_first_not_of(" \t\n\r") == std::string::npos;
        };

    // Read and validate all records before adding them to the catalog.
    while (file >> resourceType)
    {
        std::string id;
        std::string title;
        std::string author;
        int publicationYear{};
        std::string description;
        std::string resourceUrl;
        std::string specificField;

        if (!(file >> std::quoted(id)
            >> std::quoted(title)
            >> std::quoted(author)
            >> publicationYear
            >> std::quoted(description)
            >> std::quoted(resourceUrl)
            >> std::quoted(specificField)))
        {
            return false;
        }

        // Validate required fields and publication year.
        if (isEmpty(id) ||
            isEmpty(title) ||
            isEmpty(author) ||
            publicationYear < 1 ||
            publicationYear > currentYear)
        {
            return false;
        }

        // Reject IDs that already exist in the catalog.
        if (catalog.getResourceById(id) != nullptr)
            return false;

        // Reject duplicate IDs within the loaded file.
        if (!loadedIds.insert(id).second)
            return false;

        std::unique_ptr<Resource> resource;

        if (resourceType == "BOOK")
        {
            resource = std::make_unique<Book>(
                id,
                title,
                author,
                publicationYear,
                description,
                resourceUrl,
                specificField
            );
        }
        else if (resourceType == "ARTICLE")
        {
            resource = std::make_unique<Article>(
                id,
                title,
                author,
                publicationYear,
                description,
                resourceUrl,
                specificField
            );
        }
        else
        {
            return false;
        }

        loadedResources.push_back(std::move(resource));
    }

    // Reject file reading errors.
    if (!file.eof())
        return false;

    // Commit the loaded resources only after successful validation.
    for (auto& resource : loadedResources)
    {
        if (!catalog.addResource(resource))
            return false;
    }

    return true;
}

bool DataManager::saveSavedResources(
    const SavedResourceList& savedList,
    const std::string& filename
) const
{
    std::ofstream file(filename);

    if (!file.is_open())
        return false;

    for (const std::string& id : savedList.getSavedResourceIds())
    {
        file << std::quoted(id) << '\n';
    }

    return file.good();
}


bool DataManager::loadSavedResources(
    SavedResourceList& savedList,
    const CatalogManager& catalog,
    const std::string& filename
) const
{
    std::ifstream file(filename);

    if (!file.is_open())
        return false;

    SavedResourceList loadedList;
    std::string id;

    while (file >> std::quoted(id))
    {
        // Ignore IDs that do not exist in the catalog
        if (catalog.getResourceById(id) != nullptr)
        {
            loadedList.addResource(id);
        }
    }

    if (!file.eof())
        return false;

    savedList = loadedList;

    return true;
}

bool DataManager::exportSavedResourcesToCSV(
    const SavedResourceList& savedList,
    const CatalogManager& catalog,
    const std::string& filename
) const
{
    std::ofstream file(filename);

    if (!file.is_open())
        return false;

    // Write CSV header
    file << "ID,Type,Title,Author,PublicationYear,"
        << "Description,ResourceURL,ISBN,DOI\n";

    // Write a CSV field safely
    auto writeField = [&file](const std::string& value)
        {
            file << '"';

            for (char ch : value)
            {
                if (ch == '"')
                    file << "\"\"";
                else
                    file << ch;
            }

            file << '"';
        };

    for (const std::string& id : savedList.getSavedResourceIds())
    {
        const Resource* resource = catalog.getResourceById(id);

        if (resource == nullptr)
            continue;

        std::string type;
        std::string isbn;
        std::string doi;

        if (const Book* book = dynamic_cast<const Book*>(resource))
        {
            type = "Book";
            isbn = book->getIsbn();
        }
        else if (const Article* article = dynamic_cast<const Article*>(resource))
        {
            type = "Article";
            doi = article->getDoi();
        }

        writeField(resource->getId());
        file << ',';

        writeField(type);
        file << ',';

        writeField(resource->getTitle());
        file << ',';

        writeField(resource->getAuthor());
        file << ',';

        file << resource->getPublicationYear() << ',';

        writeField(resource->getDescription());
        file << ',';

        writeField(resource->getResourceUrl());
        file << ',';

        writeField(isbn);
        file << ',';

        writeField(doi);
        file << '\n';
    }

    return file.good();
}