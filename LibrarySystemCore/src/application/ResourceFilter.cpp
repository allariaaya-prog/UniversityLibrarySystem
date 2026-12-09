#include "ResourceFilter.h"

#include <algorithm>
#include <cctype>

namespace
{
    // Normalize text for case-insensitive comparison
    std::string normalizeText(const std::string& text)
    {
        std::string normalized = text;

        std::transform(
            normalized.begin(),
            normalized.end(),
            normalized.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(
                    std::tolower(character)
                    );
            }
        );

        return normalized;
    }
}

std::vector<const Resource*> ResourceFilter::filter(
    const std::vector<const Resource*>& resources,
    const FilterCriteria& criteria
) const
{
    std::vector<const Resource*> results;

    // Reject an invalid publication year range
    if (criteria.minPublicationYear &&
        criteria.maxPublicationYear &&
        *criteria.minPublicationYear > *criteria.maxPublicationYear)
    {
        return results;
    }

    for (const Resource* resource : resources)
    {
        if (resource == nullptr)
            continue;

        bool matches = true;

        // Filter by resource type
        if (criteria.resourceType)
        {
            if (normalizeText(resource->getResourceType()) !=
                normalizeText(*criteria.resourceType))
            {
                matches = false;
            }
        }

        // Filter by author
        if (matches && criteria.author)
        {
            const std::string resourceAuthor =
                normalizeText(resource->getAuthor());

            const std::string requestedAuthor =
                normalizeText(*criteria.author);

            if (resourceAuthor.find(requestedAuthor) ==
                std::string::npos)
            {
                matches = false;
            }
        }

        // Filter by minimum publication year
        if (matches && criteria.minPublicationYear)
        {
            if (resource->getPublicationYear() <
                *criteria.minPublicationYear)
            {
                matches = false;
            }
        }

        // Filter by maximum publication year
        if (matches && criteria.maxPublicationYear)
        {
            if (resource->getPublicationYear() >
                *criteria.maxPublicationYear)
            {
                matches = false;
            }
        }

        // Keep resources that satisfy all conditions
        if (matches)
        {
            results.push_back(resource);
        }
    }

    return results;
}
