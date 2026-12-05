
#pragma once

#include "CatalogManager.h"
#include "SearchEngine.h"
#include "ResourceFilter.h"
#include "ResourceSorter.h"
#include "DataManager.h"
#include "ExternalLinkOpener.h"
#include "SavedResourceList.h"

#include <memory>
#include <string>
#include <vector>

class LibraryService
{
private:
    CatalogManager catalog;
    SearchEngine searchEngine;
    ResourceFilter resourceFilter;
    ResourceSorter resourceSorter;
    DataManager dataManager;
    ExternalLinkOpener linkOpener;
    SavedResourceList savedResourceList;

public:
    bool addResource(std::unique_ptr<Resource>& resource);

    std::vector<const Resource*> searchResources(
        const std::string& query
    ) const;

    std::vector<const Resource*> getAllResources() const;

    std::vector<const Resource*> filterResources(
        const FilterCriteria& criteria
    ) const;

    std::vector<const Resource*> sortResources(
        const std::vector<const Resource*>& resources,
        SortField field,
        SortOrder order
    ) const;

    const Resource* getResourceById(const std::string& id) const;

    bool loadResources(const std::string& filename);
    bool saveResources(const std::string& filename) const;
    bool openResourceLink(const std::string& id) const;

    bool saveResource(const std::string& resourceId);

    bool removeSavedResource(const std::string& resourceId);

    std::vector<const Resource*> getSavedResources() const;

    bool loadSavedResources(const std::string& filename);

    bool saveSavedResources(const std::string& filename) const;

    bool exportSavedResources(const std::string& filename) const;
};
