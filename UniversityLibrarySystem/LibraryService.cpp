
#include "LibraryService.h"
#include "Resource.h"

bool LibraryService::addResource(std::unique_ptr<Resource>& resource)
{
    return catalog.addResource(resource);
}

std::vector<const Resource*> LibraryService::searchResources(
    const std::string& query
) const
{
    return searchEngine.search(catalog, query);
}

std::vector<const Resource*> LibraryService::getAllResources() const
{
    return catalog.getAllResources();
}

std::vector<const Resource*> LibraryService::filterResources(
    const FilterCriteria& criteria
) const
{
    return resourceFilter.filter(
        catalog.getAllResources(),
        criteria
    );
}

std::vector<const Resource*> LibraryService::sortResources(
    const std::vector<const Resource*>& resources,
    SortField field,
    SortOrder order
) const
{
    return resourceSorter.sort(resources, field, order);
}

const Resource* LibraryService::getResourceById(
    const std::string& id
) const
{
    return catalog.getResourceById(id);
}

bool LibraryService::loadResources(const std::string& filename)
{
    return dataManager.loadFromFile(catalog, filename);
}

bool LibraryService::saveResources(const std::string& filename) const
{
    return dataManager.saveToFile(catalog, filename);
}

bool LibraryService::openResourceLink(const std::string& id) const
{
    const Resource* resource = catalog.getResourceById(id);

    if (resource == nullptr)
        return false;

    return linkOpener.open(resource->getResourceUrl());
}

bool LibraryService::saveResource(const std::string& resourceId)
{
    // Verify that the resource exists in the catalog
    if (catalog.getResourceById(resourceId) == nullptr)
        return false;

    return savedResourceList.addResource(resourceId);
}


bool LibraryService::removeSavedResource(const std::string& resourceId)
{
    return savedResourceList.removeResource(resourceId);
}

std::vector<const Resource*> LibraryService::getSavedResources() const
{
    std::vector<const Resource*> savedResources;

    for (const std::string& id : savedResourceList.getSavedResourceIds())
    {
        const Resource* resource = catalog.getResourceById(id);

        if (resource != nullptr)
            savedResources.push_back(resource);
    }

    return savedResources;
}


bool LibraryService::loadSavedResources(const std::string& filename)
{
    return dataManager.loadSavedResources(
        savedResourceList,
        catalog,
        filename
    );
}

bool LibraryService::saveSavedResources(const std::string& filename) const
{
    return dataManager.saveSavedResources(
        savedResourceList,
        filename
    );
}

bool LibraryService::exportSavedResources(const std::string& filename) const
{
    return dataManager.exportSavedResourcesToCSV(
        savedResourceList,
        catalog,
        filename
    );
}