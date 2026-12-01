#pragma once


#ifndef CATALOG_MANAGER_H
#define CATALOG_MANAGER_H

#include <vector>
#include <memory>
#include <string>
#include <cstddef>

#include "Resource.h"

class CatalogManager {
private:

    // Stores all resources managed by the catalog
    std::vector<std::unique_ptr<Resource>> resources;

public:

    const Resource* getResourceById(const std::string& id) const;

    bool removeResource(const std::string& id);

    std::vector<const Resource*> getAllResources() const;

    // Adds a new resource to the catalog
    bool addResource(std::unique_ptr<Resource>&& resource);

    // Removes a resource using its ID
    bool removeResource(const std::string& id);

    // Retrieves a resource using its ID
    const Resource* getResourceById(const std::string& id) const;

    // Returns all resources as read-only references
    std::vector<const Resource*> getAllResources() const;

    // Returns the total number of resources
    std::size_t getResourceCount() const;
    bool addResource(std::unique_ptr<Resource>& resource);
};

#endif

