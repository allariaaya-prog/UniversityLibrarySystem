
# University Library Resource Discovery System (ULRDS)

A C++ console-based application for discovering, organizing, and accessing academic resource information.

ULRDS provides a unified interface for exploring books and research articles through resource search, filtering, sorting, saved lists, and CSV export.

This is an independent software engineering project developed to apply Systems Analysis and Design, Object-Oriented Programming, data structures, and software architecture concepts in a practical implementation.

## Project Overview

University libraries often provide access to physical and digital academic resources through different platforms.

The University Library Resource Discovery System explores a complementary approach to organizing resource discovery through a single application.

The project was developed with Al al-Bayt University's library environment as its investigation context. It is an independent prototype, not an official university system.

## Features

| Feature | Description |
|---|---|
| Resource Search | Search resources by title, author, and description. |
| Resource Browsing | Browse the available resource collection. |
| Filtering | Narrow results using supported resource attributes. |
| Sorting | Organize resources according to selected sorting criteria. |
| Resource Details | Display bibliographic information for a selected resource. |
| External Access | Open the external URL associated with a resource. |
| Saved Resources | Save and remove resources from a local saved list. |
| Data Persistence | Store and reload resource and saved-list data using local files. |
| CSV Export | Export saved resources into a CSV file. |

## Technology Stack

- **Language:** C++
- **Programming Paradigm:** Object-Oriented Programming
- **Standard Library:** C++ Standard Library (STL)
- **Data Storage:** Local text files
- **Export Format:** CSV
- **Development Environment:** Microsoft Visual Studio
- **Version Control:** Git and GitHub

## Architecture

The application follows a **Layered Modular Monolithic Architecture** organized around four logical layers.

### Presentation Layer
Provides the console interface, menu navigation, input handling, and output presentation.

### Application Layer
Coordinates the system's operations and use cases.

Main components include:
- LibraryService
- SearchEngine
- ResourceFilter
- ResourceSorter
- SavedResourceList

### Domain Layer
Represents the core concepts and resource model.

Main components include:
- Resource
- Book
- Article
- CatalogManager

The Resource class provides a common abstract interface for specialized resource types.

### Infrastructure Layer
Handles external technical concerns, including:
- Local file persistence through DataManager.
- External URL opening through ExternalLinkOpener.
- CSV export.

The architecture separates resource management and application operations from storage and operating-system-specific functionality.

## Data Model

The system currently supports two resource types:

- **Book:** Includes book-specific ISBN information.
- **Article:** Includes article-specific DOI information.

Both types inherit from the abstract Resource class and share common bibliographic attributes.

## Data Structures and Algorithms

The implementation uses data structures according to their role in the application:

- `std::vector<std::unique_ptr<Resource>>` manages resource ownership in the catalog.
- `std::vector<const Resource*>` provides non-owning views of resources for search, filtering, and sorting operations.
- `std::vector<std::string>` manages saved resource identifiers.

The system implements:
- Linear resource lookup.
- Case-insensitive substring-based searching.
- Filtering based on resource criteria.
- Sorting using the C++ Standard Library.

## Data Persistence

The application uses local text files to store resource records and saved resource identifiers.

The persistence logic is encapsulated in DataManager, keeping file operations separate from the main resource discovery operations.

Saved resources can also be exported to CSV format.

## Project Structure

The repository separates the console application from the reusable core library:

```text
UniversityLibrarySystem/
├── UniversityLibrarySystem/
│   ├── Source files
│   └── Application project
│
├── LibrarySystemCore/
│   ├── include/
│   │   ├── domain/
│   │   └── application/
│   └── src/
│       ├── domain/
│       └── application/
│
└── README.md
```

The Visual Studio solution contains the application project and the core library project.

## Project Scope and Limitations

ULRDS is an independent prototype that operates on a curated local dataset.

It:
- Does not replace the university's official library systems.
- Does not connect directly to university databases or subscribed academic databases.
- Does not perform borrowing or returning operations.
- Does not provide real-time library holdings or availability information.
- Does not represent the complete collection of Al al-Bayt University Library.

External links lead to publisher or publication pages. Full-text access may require institutional authorization or a subscription.

The current external-link implementation uses Windows Shell functionality; therefore, the application is currently intended for Windows environments.

## Documentation

The project documentation covers:

- Project identification and objectives.
- Preliminary investigation.
- Stakeholders and requirements.
- Use cases.
- System architecture.
- Class structure and data model.
- Data structures and algorithms.
- Persistence and testing approach.

The curated dataset and its source references are documented separately in `docs/resource-dataset-sources.md`.

## Development Objective

The objective of this project is not only to deliver a working application, but also to apply software engineering practices throughout the development process.

The project emphasizes modular design, separation of concerns, appropriate data structure selection, maintainability, and understanding the reasoning behind implementation decisions.

---

**Project:** University Library Resource Discovery System (ULRDS)  
**Language:** C++  
**Application Type:** Console Application  
**Architecture:** Layered Modular Monolith  
**Platform:** Windows
