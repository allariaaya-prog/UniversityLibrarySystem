#pragma once


#include "CatalogManager.h"
#include <string>
#include <vector>

class SearchEngine
{
public:
    std::vector<const Resource*> search(
        const CatalogManager& catalog,
        const std::string& query
    ) const;
};

