
#pragma once

#include "LibraryService.h"

#include <string>
#include <vector>

class ConsoleUI
{
private:
    LibraryService libraryService;

    void displayMainMenu() const;
    int getMenuChoice() const;

    void handleSearch();
    void handleBrowse();
    void handleFilter();
    void handleSort();

    void displayResources(
        const std::vector<const Resource*>& resources
    ) const;

    void displayResourceDetails(const Resource* resource) const;

public:
    void run();
};
