#include "ConsoleUI.h"
#include "Book.h"
#include "Article.h"


#include <iostream>
#include <limits>

void ConsoleUI::displayMainMenu() const
{
    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "   UNIVERSITY LIBRARY RESOURCE\n";
    std::cout << "        DISCOVERY SYSTEM\n";
    std::cout << "========================================\n";

    std::cout << "1. Search Resources\n";
    std::cout << "2. Browse All Resources\n";
    std::cout << "3. Filter Resources\n";
    std::cout << "4. Sort Resources\n";
    std::cout << "5. View Saved Resources\n";
    std::cout << "0. Exit\n";
    std::cout << "6. Export Saved Resources to CSV\n";

    std::cout << "----------------------------------------\n";
}

void ConsoleUI::displayResources(
    const std::vector<const Resource*>& resources
)
{
    if (resources.empty())
    {
        std::cout << "\nNo resources found.\n";
        return;
    }

    std::cout << "\n========== LIBRARY RESOURCES ==========\n";

    for (const Resource* resource : resources)
    {
        if (resource == nullptr)
            continue;

        std::cout << "ID: " << resource->getId() << '\n';
        std::cout << "Title: " << resource->getTitle() << '\n';
        std::cout << "Author: " << resource->getAuthor() << '\n';
        std::cout << "Type: " << resource->getResourceType() << '\n';
        std::cout << "---------------------------------------\n";
    }

    std::string selectedId;

    std::cout << "\nEnter a Resource ID to view details, "
        << "or press Enter to return: ";

    std::getline(std::cin, selectedId);

    if (!selectedId.empty())
    {
        for (const Resource* resource : resources)
        {
            if (resource != nullptr &&
                resource->getId() == selectedId)
            {
                displayResourceDetails(resource);
                return;
            }
        }

        std::cout << "\nResource ID not found in the displayed results.\n";
    }
}

int ConsoleUI::getMenuChoice() const
{
    int choice;

    while (true)
    {
        std::cout << "Enter your choice: ";

        if (std::cin >> choice)
        {
            if (choice >= 0 && choice <= 6)
            {
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),
                    '\n'
                );

                return choice;
            }

            std::cout << "Invalid choice. Please select from 0 to 6.\n";
        }
        else
        {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );
        }
    }
}

void ConsoleUI::run()
{
    bool loaded = libraryService.loadResources("resources.txt");

    if (loaded)
        std::cout << "\nResources loaded successfully.\n";
    else
        std::cout << "\nWarning: Could not load resources file.\n";

    
    bool savedLoaded =
        libraryService.loadSavedResources("saved_resources.txt");

    if (savedLoaded)
        std::cout << "Saved resources loaded successfully.\n";
    else
        std::cout << "No saved resources file found or loading failed.\n";

    bool running = true;

    while (running)
    {
        displayMainMenu();
        int choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            handleSearch();
            break;

        case 2:
            handleBrowse();
            break;

        case 3:
            handleFilter();
            break;

        case 4:
            handleSort();
            break;

        case 5:
            handleSavedResources();
            break;

        case 6:
            handleExportSavedResources();
            break;

        case 0:
        {
            bool saved =
                libraryService.saveSavedResources("saved_resources.txt");

            if (saved)
                std::cout << "\nSaved resources stored successfully.\n";
            else
                std::cout << "\nWarning: Could not save saved resources.\n";

            std::cout << "\nThank you for using ULRDS. Goodbye!\n";
            running = false;
            break;
        }
        }
    }
}

void ConsoleUI::handleBrowse()
{
    std::vector<const Resource*> resources =
        libraryService.getAllResources();

    displayResources(resources);
}

void ConsoleUI::handleSearch()
{
    std::string query;

    std::cout << "\nEnter title, author, or keyword: ";
    std::getline(std::cin, query);

    std::vector<const Resource*> results =
        libraryService.searchResources(query);

    displayResources(results);
}

void ConsoleUI::handleFilter()
{
    FilterCriteria criteria;
    std::string input;

    std::cout << "\nEnter resource type (Book / Article), "
        << "or press Enter to skip: ";
    std::getline(std::cin, input);

    if (!input.empty())
        criteria.resourceType = input;

    std::cout << "Enter author name, or press Enter to skip: ";
    std::getline(std::cin, input);

    if (!input.empty())
        criteria.author = input;

    std::cout << "Enter minimum publication year, "
        << "or press Enter to skip: ";
    std::getline(std::cin, input);

    if (!input.empty())
    {
        try
        {
            criteria.minPublicationYear = std::stoi(input);
        }
        catch (...)
        {
            std::cout << "\nInvalid minimum year.\n";
            return;
        }
    }

    std::cout << "Enter maximum publication year, "
        << "or press Enter to skip: ";
    std::getline(std::cin, input);

    if (!input.empty())
    {
        try
        {
            criteria.maxPublicationYear = std::stoi(input);
        }
        catch (...)
        {
            std::cout << "\nInvalid maximum year.\n";
            return;
        }
    }

    std::vector<const Resource*> results =
        libraryService.filterResources(criteria);

    displayResources(results);
}

void ConsoleUI::handleSort()
{
    std::string input;
    int fieldChoice;
    int orderChoice;

    std::cout << "\nSort resources by:\n";
    std::cout << "1. Title\n";
    std::cout << "2. Publication Year\n";
    std::cout << "Enter your choice: ";

    std::getline(std::cin, input);

    try
    {
        fieldChoice = std::stoi(input);
    }
    catch (...)
    {
        std::cout << "\nInvalid choice.\n";
        return;
    }

    if (fieldChoice != 1 && fieldChoice != 2)
    {
        std::cout << "\nInvalid sorting field.\n";
        return;
    }

    std::cout << "\nSelect sorting order:\n";
    std::cout << "1. Ascending\n";
    std::cout << "2. Descending\n";
    std::cout << "Enter your choice: ";

    std::getline(std::cin, input);

    try
    {
        orderChoice = std::stoi(input);
    }
    catch (...)
    {
        std::cout << "\nInvalid choice.\n";
        return;
    }

    if (orderChoice != 1 && orderChoice != 2)
    {
        std::cout << "\nInvalid sorting order.\n";
        return;
    }

    SortField field = (fieldChoice == 1)
        ? SortField::Title
        : SortField::PublicationYear;

    SortOrder order = (orderChoice == 1)
        ? SortOrder::Ascending
        : SortOrder::Descending;

    std::vector<const Resource*> resources =
        libraryService.getAllResources();

    std::vector<const Resource*> sortedResources =
        libraryService.sortResources(resources, field, order);

    displayResources(sortedResources);
}

void ConsoleUI::displayResourceDetails(
    const Resource* resource
)
{
    if (resource == nullptr)
    {
        std::cout << "\nResource not found.\n";
        return;
    }

    std::cout << "\n========== RESOURCE DETAILS ==========\n";

    std::cout << "ID: " << resource->getId() << '\n';
    std::cout << "Title: " << resource->getTitle() << '\n';
    std::cout << "Author: " << resource->getAuthor() << '\n';
    std::cout << "Type: " << resource->getResourceType() << '\n';
    std::cout << "Publication Year: "
        << resource->getPublicationYear() << '\n';
    std::cout << "Description: "
        << resource->getDescription() << '\n';
    std::cout << "Resource URL: "
        << resource->getResourceUrl() << '\n';

    if (const Book* book = dynamic_cast<const Book*>(resource))
    {
        std::cout << "ISBN: " << book->getIsbn() << '\n';
    }
    else if (const Article* article =
        dynamic_cast<const Article*>(resource))
    {
        std::cout << "DOI: " << article->getDoi() << '\n';
    }

    std::cout << "=======================================\n";

    // Determine whether this resource is already in the saved list.
    const std::vector<const Resource*> savedResources =
        libraryService.getSavedResources();

    bool isSaved = false;

    for (const Resource* savedResource : savedResources)
    {
        if (savedResource != nullptr &&
            savedResource->getId() == resource->getId())
        {
            isSaved = true;
            break;
        }
    }

    std::cout << "\n1. Open Resource Link\n";

    if (isSaved)
        std::cout << "2. Remove from Saved List\n";
    else
        std::cout << "2. Save to Saved List\n";

    std::cout << "0. Return\n";
    std::cout << "Choose an option: ";

    int choice;

    if (!(std::cin >> choice))
    {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
        std::cout << "\nInvalid input.\n";
        return;
    }

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    if (choice == 1)
    {
        bool success =
            libraryService.openResourceLink(resource->getId());

        if (success)
            std::cout << "\nOpening resource link...\n";
        else
            std::cout << "\nUnable to open resource link. "
            << "Check whether the URL is valid.\n";
    }
    else if (choice == 2)
    {
        bool success = false;

        if (isSaved)
            success = libraryService.removeSavedResource(resource->getId());
        else
            success = libraryService.saveResource(resource->getId());

        if (success)
        {
            if (isSaved)
                std::cout << "\nResource removed from saved list.\n";
            else
                std::cout << "\nResource added to saved list.\n";
        }
        else
        {
            std::cout << "\nThe requested saved-list operation failed.\n";
        }
    }
    else if (choice != 0)
    {
        std::cout << "\nInvalid option.\n";
    }
}

void ConsoleUI::handleSavedResources()
{
    std::vector<const Resource*> savedResources =
        libraryService.getSavedResources();

    if (savedResources.empty())
    {
        std::cout << "\nNo saved resources found.\n";
        return;
    }

    std::cout << "\n========== SAVED RESOURCES ==========\n";
    displayResources(savedResources);

    std::cout << "\nOptions:\n";
    std::cout << "1. Remove a saved resource\n";
    std::cout << "0. Return\n";
    std::cout << "Enter your choice: ";

    int choice;
    std::string input;
    std::getline(std::cin, input);

    try
    {
        choice = std::stoi(input);
    }
    catch (...)
    {
        std::cout << "\nInvalid input.\n";
        return;
    }

    if (choice == 1)
    {
        std::cout << "Enter the Resource ID to remove: ";
        std::string resourceId;
        std::getline(std::cin, resourceId);

        if (libraryService.removeSavedResource(resourceId))
            std::cout << "\nResource removed from saved list.\n";
        else
            std::cout << "\nResource ID not found in saved resources.\n";
    }
    else if (choice != 0)
    {
        std::cout << "\nInvalid option.\n";
    }
}


void ConsoleUI::handleExportSavedResources()
{
    const std::vector<const Resource*> savedResources =
        libraryService.getSavedResources();

    if (savedResources.empty())
    {
        std::cout << "\nNo saved resources to export.\n";
        return;
    }

    const std::string filename = "saved_resources.csv";

    bool success =
        libraryService.exportSavedResources(filename);

    if (success)
        std::cout << "\nSaved resources exported successfully to "
        << filename << ".\n";
    else
        std::cout << "\nFailed to export saved resources.\n";
}
