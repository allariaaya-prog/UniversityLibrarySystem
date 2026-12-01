
#include "SearchEngine.h"

#include <algorithm>
#include <cctype>

namespace
{
    std::string normalizeText(const std::string& text)
    {
        std::string normalized = text;

        // Convert all characters to lowercase
        std::transform(
            normalized.begin(),
            normalized.end(),
            normalized.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            }
        );

        // Remove leading and trailing whitespace
        const size_t first = normalized.find_first_not_of(" \t\n\r");

        if (first == std::string::npos)
            return "";

        const size_t last = normalized.find_last_not_of(" \t\n\r");

        return normalized.substr(first, last - first + 1);
    }
}

std::vector<const Resource*> SearchEngine::search(
    const CatalogManager& catalog,
    const std::string& query
) const
{
    std::vector<const Resource*> results;

    const std::string normalizedQuery = normalizeText(query);

    // Reject empty or whitespace-only queries
    if (normalizedQuery.empty())
        return results;

    // Retrieve resources from the catalog
    const std::vector<const Resource*> resources =
        catalog.getAllResources();

    // Examine each resource
    for (const Resource* resource : resources)
    {
        if (resource == nullptr)
            continue;

        const std::string title =
            normalizeText(resource->getTitle());

        const std::string author =
            normalizeText(resource->getAuthor());

        const std::string description =
            normalizeText(resource->getDescription());

        // Check whether the query exists in any searchable field
        if (title.find(normalizedQuery) != std::string::npos ||
            author.find(normalizedQuery) != std::string::npos ||
            description.find(normalizedQuery) != std::string::npos)
        {
            results.push_back(resource);
        }
    }

    return results;
}
