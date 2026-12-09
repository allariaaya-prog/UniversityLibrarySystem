
#pragma once

#include "Resource.h"
#include <vector>
#include <memory>
#include <string>

class CatalogManager
{
private:
    std::vector<std::unique_ptr<Resource>> resources;

public:
    bool addResource(std::unique_ptr<Resource>& resource);

    const Resource* getResourceById(
        const std::string& id
    ) const;

    bool removeResource(const std::string& id);

    std::vector<const Resource*> getAllResources() const;
};
