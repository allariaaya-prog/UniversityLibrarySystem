#pragma once

#include "Resource.h"

#include <string>
#include <vector>
#include <optional>

// Defines the filtering conditions
struct FilterCriteria
{
    std::optional<std::string> resourceType;
    std::optional<std::string> author;

    std::optional<int> minPublicationYear;
    std::optional<int> maxPublicationYear;
};

class ResourceFilter
{
public:
    std::vector<const Resource*> filter(
        const std::vector<const Resource*>& resources,
        const FilterCriteria& criteria
    ) const;
};
