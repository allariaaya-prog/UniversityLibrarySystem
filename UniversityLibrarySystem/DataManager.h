
#pragma once

#include "CatalogManager.h"
#include "SavedResourceList.h"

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

    bool saveSavedResources(
        const SavedResourceList& savedList,
        const std::string& filename
    ) const;

    bool loadSavedResources(
        SavedResourceList& savedList,
        const CatalogManager& catalog,
        const std::string& filename
    ) const;

    bool exportSavedResourcesToCSV(
        const SavedResourceList& savedList,
        const CatalogManager& catalog,
        const std::string& filename
    ) const;
};
