#pragma once

#include "Resource.h"
#include <vector>

// Defines the available sorting fields
enum class SortField
{
    Title,
    PublicationYear
};

// Defines the sorting order
enum class SortOrder
{
    Ascending,
    Descending
};

class ResourceSorter
{
public:
    std::vector<const Resource*> sort(
        const std::vector<const Resource*>& resources,
        SortField field,
        SortOrder order
    ) const;
};
