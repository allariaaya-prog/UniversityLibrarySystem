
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
