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
    void handleSavedResources();

    void displayResources(
        const std::vector<const Resource*>& resources
    );

    void displayResourceDetails(const Resource* resource);
    void handleExportSavedResources();

public:
    void run();
};
