
#include "ConsoleUI.h"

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
    std::cout << "0. Exit\n";

    std::cout << "----------------------------------------\n";
}


void ConsoleUI::displayResources(
    const std::vector<const Resource*>& resources
) const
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
}

int ConsoleUI::getMenuChoice() const
{
    int choice;

    while (true)
    {
        std::cout << "Enter your choice: ";

        if (std::cin >> choice)
        {
            if (choice >= 0 && choice <= 4)
            {
                return choice;
            }

            std::cout << "Invalid choice. Please select from 0 to 4.\n";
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
    bool running = true;

    while (running)
    {
        displayMainMenu();

        int choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            std::cout << "\nSearch feature is not implemented yet.\n";
            break;

        case 2:
            handleBrowse();
            break;

        case 3:
            std::cout << "\nFilter feature is not implemented yet.\n";
            break;

        case 4:
            std::cout << "\nSort feature is not implemented yet.\n";
            break;

        case 0:
            std::cout << "\nThank you for using ULRDS. Goodbye!\n";
            running = false;
            break;
        }
    }
}



void ConsoleUI::handleBrowse()
{
    std::vector<const Resource*> resources =
        libraryService.getAllResources();

    displayResources(resources);
}


