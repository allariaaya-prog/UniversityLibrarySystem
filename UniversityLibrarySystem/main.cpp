
#include <iostream>
#include <memory>
#include <vector>

#include "Book.h"
#include "Article.h"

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

    return 0;
}
