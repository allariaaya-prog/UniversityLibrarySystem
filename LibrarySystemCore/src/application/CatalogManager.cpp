#include "CatalogManager.h"
#include <utility>

bool CatalogManager::addResource(std::unique_ptr<Resource>& resource)
{
    // Check if the resource is valid
    if (resource == nullptr)
    {
        return false;
    }

    // Check for duplicate resource IDs
    for (const auto& existingResource : resources)
    {
        if (existingResource->getId() == resource->getId())
        {
            return false;
        }
    }

    // Transfer ownership to CatalogManager
    resources.push_back(std::move(resource));

    return true;
}

const Resource* CatalogManager::getResourceById(const std::string& id) const
{
    for (const auto& resource : resources)
    {
        if (resource->getId() == id)
        {
            return resource.get();
        }
    }

    return nullptr;
}

bool CatalogManager::removeResource(const std::string& id)
{
    for (auto it = resources.begin(); it != resources.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            resources.erase(it);
            return true;
        }
    }

    return false;
}

std::vector<const Resource*> CatalogManager::getAllResources() const
{
    std::vector<const Resource*> allResources;

    for (const auto& resource : resources)
    {
        allResources.push_back(resource.get());
    }

    return allResources;
}