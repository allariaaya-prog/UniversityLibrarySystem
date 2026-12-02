#include <iostream>
#include <memory>
#include <vector>
#include <filesystem>


#include "Book.h"
#include "Article.h"
#include "CatalogManager.h"
#include "SearchEngine.h"
#include "ResourceFilter.h"
#include "ResourceSorter.h"
#include "DataManager.h"


using namespace std;

int main()
{
    std::vector<std::unique_ptr<Resource>> resources;

    resources.push_back(std::make_unique<Book>(
        "B001",
        "Clean Code",
        "Robert C. Martin",
        2008,
        "A book about clean code.",
        "https://example.com/book",
        "9780132350884"
    ));

    resources.push_back(std::make_unique<Article>(
        "A001",
        "Software Engineering Research",
        "John Smith",
        2024,
        "An academic research article.",
        "https://example.com/article",
        "10.1234/example.2024"
    ));

    for (const auto& resource : resources)
    {
        std::cout << "Title: " << resource->getTitle() << '\n';
        std::cout << "Type: " << resource->getResourceType() << '\n';
        std::cout << "----------------------\n";
    }


    // CatalogManager Testing
    CatalogManager catalog;

    std::unique_ptr<Resource> book =
        std::make_unique<Book>(
            "B001",
            "Clean Code",
            "Robert C. Martin",
            2008,
            "A book about software craftsmanship",
            "https://example.com/book",
            "9780132350884"
        );

    std::unique_ptr<Resource> article =
        std::make_unique<Article>(
            "A001",
            "Software Engineering",
            "Ian Sommerville",
            2020,
            "An academic article about software engineering",
            "https://example.com/article",
            "10.1234/example"
        );

    std::cout << "\n--- CatalogManager Testing ---\n";

    std::cout << "Add Book: "
        << catalog.addResource(book) << endl;

    cout << "Add Article: "
        << catalog.addResource(article) << endl;

    cout << "Total Resources: "
        << catalog.getAllResources().size() << endl;


    cout << "\n--- SearchEngine Testing ---\n";

    SearchEngine searchEngine;

    // Test 1: Search by title
    auto titleResults = searchEngine.search(catalog, "Clean Code");

    cout << "\nSearch by Title: " << titleResults.size() << endl;

    // Test 2: Case-insensitive search
    auto caseResults = searchEngine.search(catalog, "clean code");

    cout << "Case-insensitive Search: "
        << caseResults.size() << endl;

    // Test 3: Search by author
    auto authorResults = searchEngine.search(catalog, "Robert C. Martin");

    cout << "Search by Author: "
        << authorResults.size() << endl;

    // Test 4: Search by description
    auto descriptionResults =
        searchEngine.search(catalog, "craftsmanship");

    cout << "Search by Description: "
        << descriptionResults.size() << endl;

    // Test 5: Search for non-existing resource
    auto noResults = searchEngine.search(catalog, "Artificial Intelligence");

    cout << "No Match Search: "
        << noResults.size() << endl;

    // Test 6: Empty query
    auto emptyResults = searchEngine.search(catalog, "");

    cout << "Empty Query: "
        << emptyResults.size() << endl;

    // Test 7: Whitespace-only query
    auto whitespaceResults = searchEngine.search(catalog, "   ");

    cout << "Whitespace Query: "
        << whitespaceResults.size() << endl;





    // ResourceFilter Tests

    ResourceFilter resourceFilter;

    // Test 1: Filter by resource type
    FilterCriteria typeCriteria;
    typeCriteria.resourceType = "Book";

    auto typeResults = resourceFilter.filter(
        catalog.getAllResources(),
        typeCriteria
    );

    cout << "\nFilter by type (Book): "
        << typeResults.size() << endl;


    // Test 2: Filter by author (partial, case-insensitive)
    FilterCriteria authorCriteria;
    authorCriteria.author = "martin";

    auto filterAuthorResults = resourceFilter.filter(
        catalog.getAllResources(),
        authorCriteria
    );

    cout << "Filter by author (martin): "
        << filterAuthorResults.size() << endl;


    // Test 3: Filter by publication year range
    FilterCriteria yearCriteria;
    yearCriteria.minPublicationYear = 1900;
    yearCriteria.maxPublicationYear = 2100;

    auto yearResults = resourceFilter.filter(
        catalog.getAllResources(),
        yearCriteria
    );

    cout << "Filter by year range: "
        << yearResults.size() << endl;


    // Test 4: Apply multiple conditions together
    FilterCriteria combinedCriteria;
    combinedCriteria.resourceType = "Book";
    combinedCriteria.author = "Martin";
    combinedCriteria.minPublicationYear = 1900;
    combinedCriteria.maxPublicationYear = 2100;

    auto combinedResults = resourceFilter.filter(
        catalog.getAllResources(),
        combinedCriteria
    );

    cout << "Combined filters: "
        << combinedResults.size() << endl;


    // Test 5: Invalid year range
    FilterCriteria invalidCriteria;
    invalidCriteria.minPublicationYear = 2030;
    invalidCriteria.maxPublicationYear = 2020;

    auto invalidResults = resourceFilter.filter(
        catalog.getAllResources(),
        invalidCriteria
    );

    cout << "Invalid year range: "
        << invalidResults.size() << endl;


    // Test 6: No filters
    FilterCriteria emptyCriteria;

    auto allResults = resourceFilter.filter(
        catalog.getAllResources(),
        emptyCriteria
    );

    cout << "No filters applied: "
        << allResults.size() << endl;



	// ResourceSorter Tests

    ResourceSorter resourceSorter;

    // Test 1: Sort by title (Ascending)
    auto titleAscending = resourceSorter.sort(
        catalog.getAllResources(),
        SortField::Title,
        SortOrder::Ascending
    );

    cout << "\nTitle - Ascending:" << endl;
    for (const Resource* resource : titleAscending)
    {
        cout << resource->getTitle() << endl;
    }

    // Test 2: Sort by title (Descending)
    auto titleDescending = resourceSorter.sort(
        catalog.getAllResources(),
        SortField::Title,
        SortOrder::Descending
    );

    cout << "\nTitle - Descending:" << endl;
    for (const Resource* resource : titleDescending)
    {
        cout << resource->getTitle() << endl;
    }

    // Test 3: Sort by publication year (Ascending)
    auto yearAscending = resourceSorter.sort(
        catalog.getAllResources(),
        SortField::PublicationYear,
        SortOrder::Ascending
    );

    cout << "\nYear - Ascending:" << endl;
    for (const Resource* resource : yearAscending)
    {
        cout << resource->getTitle() << " - "
            << resource->getPublicationYear() << endl;
    }

    // Test 4: Sort by publication year (Descending)
    auto yearDescending = resourceSorter.sort(
        catalog.getAllResources(),
        SortField::PublicationYear,
        SortOrder::Descending
    );

    cout << "\nYear - Descending:" << endl;
    for (const Resource* resource : yearDescending)
    {
        cout << resource->getTitle() << " - "
            << resource->getPublicationYear() << endl;
    }


    DataManager dataManager;

    bool saved = dataManager.saveToFile(catalog, "resources.txt");

    if (saved)
        std::cout << "Resources saved successfully.\n";
    else
        std::cout << "Failed to save resources.\n";

    std::cout << std::filesystem::current_path() << '\n';
}
