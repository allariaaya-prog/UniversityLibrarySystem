
#pragma once

#include "CatalogManager.h"
#include <string>

class DataManager
{
public:
    bool saveToFile(
        const CatalogManager& catalog,
        const std::string& filename
    ) const;

    bool loadFromFile(
        CatalogManager& catalog,
        const std::string& filename
    ) const;
};
