#include "ResourceSorter.h"
#include <algorithm>
#include <cctype>

namespace
{
    // Converts text to lowercase for case-insensitive sorting
    std::string normalizeText(const std::string& text)
    {
        std::string normalized = text;

        std::transform(
            normalized.begin(),
            normalized.end(),
            normalized.begin(),
            [](unsigned char character)
            {
                return static_cast<char>(std::tolower(character));
            }
        );

        return normalized;
    }
}

std::vector<const Resource*> ResourceSorter::sort(
    const std::vector<const Resource*>& resources,
    SortField field,
    SortOrder order
) const
{
    // Create a copy to preserve the original list
    std::vector<const Resource*> sortedResources = resources;

    // Remove null pointers before sorting
    sortedResources.erase(
        std::remove(sortedResources.begin(), sortedResources.end(), nullptr),
        sortedResources.end()
    );

    std::sort(
        sortedResources.begin(),
        sortedResources.end(),
        [field, order](const Resource* left, const Resource* right)
        {
            if (field == SortField::Title)
            {
                const std::string leftTitle = normalizeText(left->getTitle());
                const std::string rightTitle = normalizeText(right->getTitle());

                return order == SortOrder::Ascending
                    ? leftTitle < rightTitle
                    : leftTitle > rightTitle;
            }

            if (field == SortField::PublicationYear)
            {
                return order == SortOrder::Ascending
                    ? left->getPublicationYear() < right->getPublicationYear()
                    : left->getPublicationYear() > right->getPublicationYear();
            }

            return false;
        }
    );

    return sortedResources;
}
