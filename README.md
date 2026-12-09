# University Library Resource Discovery System (ULRDS)

A C++ console application designed to provide a unified and organized way to discover academic resources, including books and research articles.

ULRDS aims to simplify resource discovery by allowing users to search, explore, filter, and organize academic resources through a single interface.

The project is an independent software engineering project developed as a practical application of Systems Analysis and Design, Object-Oriented Programming, data structures, and software architecture principles.

---

## Project Overview

University libraries often provide access to different types of academic resources through separate platforms and services.

At Al al-Bayt University, for example, students use different platforms to discover physical and digital resources.

The University Library Resource Discovery System explores a complementary approach to organizing resource discovery through a unified interface.

The application is designed to complement existing library platforms rather than replace them.

## Project Scope

ULRDS is an independent prototype that operates using locally stored resource records.

**Important boundaries:**

- It does not replace the university's official library management systems.
- It does not connect directly to university databases or subscribed academic databases.
- It does not perform borrowing or returning operations.
- It does not provide verified real-time availability information.
- Resource records are managed independently within the application.

The initial implementation focuses on books and academic articles, with an architecture that can support additional resource types in the future.

## Core Features (MVP)

The following features define the target scope of the Minimum Viable Product (MVP):

| ID | Feature | Description |
|---|---|---|
| FR-01 | Resource Search | Search resources by keywords across titles, authors, and descriptions. |
| FR-02 | Unified Results | Display different resource types through a consistent results interface. |
| FR-03 | Filtering and Sorting | Filter resources by type, author, and publication year, and sort results by title or year. |
| FR-04 | Resource Details | Display detailed bibliographic information about selected resources. |
| FR-05 | External Access | Provide original resource links when available. |
| FR-06 | Saved Resources | Allow users to save resources locally for future reference. |
| FR-07 | Data Export | Export saved resources into CSV format. |

*These requirements describe the intended MVP functionality. Implementation is ongoing, and individual features will be marked complete as they are developed and tested.*

## System Architecture

The application follows a **Layered Modular Monolithic Architecture** consisting of four primary layers.

### 1. Presentation Layer
Responsible for user interaction through the console interface.

Responsibilities:
- Displaying menus and results.
- Receiving user input.
- Validating input.
- Presenting resource information.

### 2. Application Layer
Coordinates application operations and implements the main use cases.

Planned components include:
- SearchService
- ResourceService
- SavedListService
- SearchEngine
- ResourceFilter
- ResourceSorter

### 3. Domain Layer
Contains the core entities, business rules, and abstractions of the system.

Planned components include:
- Resource
- Book
- Article
- CatalogManager
- SavedList
- Repository and exporter interfaces.

### 4. Infrastructure Layer
Handles technical implementation details, particularly file operations and data persistence.

Planned components include:
- FileResourceRepository
- FileSavedListRepository
- CsvResourceExporter

Infrastructure components implement the abstractions defined by the core system.

The architecture aims to maintain separation of concerns, low coupling, high cohesion, and maintainability.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++ | Core application development |
| Object-Oriented Programming | Modeling resources and system components |
| STL | Data management and algorithm implementation |
| File Handling | Local data persistence |
| Visual Studio | Development environment |
| Git & GitHub | Version control and project documentation |

## Data Structures and Algorithms

The project applies appropriate data structures and algorithms based on system requirements.

Potential applications include:

- `std::vector` for managing resource collections.
- `std::unordered_map` for efficient key-based lookup.
- `std::map` for ordered data access where appropriate.
- Linear search for initial resource retrieval.
- Filtering algorithms for narrowing search results.
- Sorting algorithms for organizing resources.

The selection of each structure and algorithm is guided by its actual purpose and complexity rather than introducing unnecessary technical complexity.

## Project Structure

The project is organized into separate directories to maintain modularity and separation of responsibilities.

```text
LibrarySystem/
│
├── include/
│   └── Domain and component declarations
│
├── src/
│   └── Source file implementations
│
├── docs/
│   └── Project documentation and design
│
├── tests/
│   └── Test files
│
└── README.md
```

The directory structure may evolve as additional components are introduced.

## Development Approach

Development follows a structured Systems Analysis and Design approach.

The project progresses through the following stages:

1. **Preliminary Investigation:** Examining the existing university library environment and identifying opportunities for improvement.
2. **Requirements Analysis:** Defining functional and non-functional requirements and identifying system use cases.
3. **System Design:** Establishing the architecture, class structure, component responsibilities, and data management approach.
4. **Implementation:** Translating the approved design into modular C++ components.
5. **Testing:** Verifying individual components and system functionality.
6. **Documentation:** Recording design decisions, implementation details, and project progress.

## Current Development Status

<badge>In Progress</badge>

The project is under active development.

Implementation is carried out incrementally, with individual components developed, understood, and tested before moving to dependent components.

The documented architecture and MVP requirements serve as the foundation for implementation.

## Project Documentation

The detailed project documentation covers:

- Project identification and background.
- Preliminary investigation of existing library systems.
- Functional and non-functional requirements.
- Use cases.
- System architecture and design decisions.
- Class structure and data model.
- Data structures and algorithms.
- Development roadmap.

## Project Objective

The primary objective is to develop a functional and maintainable software system while applying software engineering principles in practice.

Beyond delivering the application, the project emphasizes understanding architectural decisions, implementing appropriate abstractions, managing dependencies, and developing software through a structured engineering process.

---

**Project:** University Library Resource Discovery System (ULRDS)  
**Language:** C++  
**Application Type:** Console Application  
**Development:** Independent Software Engineering Project
