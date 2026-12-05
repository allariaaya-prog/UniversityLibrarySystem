# University Library Resource Discovery System (ULRDS)

A C++17 console application that lets students and staff **discover academic
resources (books and articles) from one place**: search by keyword, filter,
sort, read details, follow the original access link, keep a personal saved list
and export it to CSV.

> **Scope note.** ULRDS is a discovery layer prototype. It does **not** replace
> the university's library systems and does **not** connect to them. Resource
> records come from a local catalog file; the bundled `data/catalog.txt` mixes a
> few real well-known books (verify them before relying on them) with clearly
> marked `[SAMPLE]` demo records.

## Features (MVP)

| ID    | Feature (numbering follows the project documentation) |
|-------|---------|
| FR-01 | Resource search: keywords over title, author and description (case-insensitive) |
| FR-02 | Unified results: one consistent result list for every resource type |
| FR-03 | Result filtering: type, author, publication-year range (plus sorting by title / year) |
| FR-04 | Resource details (title, type, author, year, ID, ISBN/DOI, description) |
| FR-05 | External access: the original access link, when the catalog has one |
| FR-06 | Bookmarks / saved list, persisted between runs |
| FR-07 | Export the saved list to CSV (opens correctly in Excel, Arabic included) |

Not modelled: the "availability information" mentioned in FR-04 (the catalog has
no verified availability data source).

## Build and run

Requirements: a C++17 compiler and CMake 3.16+ (Windows: Visual Studio 2019+
or MinGW; Linux: GCC 9+ / Clang).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure     # run the automated tests

# run (the build copies data/ next to the executable)
./build/ulrds                  # Linux / macOS
build\Debug\ulrds.exe          # Windows (Visual Studio generator)
```

Visual Studio: *File > Open > Folder...* and select this folder; CMake is
detected automatically. Use a different catalog with `ulrds path/to/catalog.txt`.

## Architecture

Four layers; arrows point to what a layer is allowed to depend on.

```
Presentation  (ConsoleUI, MenuController)
      |
Application   (SearchService, ResourceService, SavedListService,
      |        SearchEngine, ResourceFilter, ResourceSorter)
      |
Domain        (Resource, Book, Article, CatalogManager, SavedList,
      ^        + interfaces IResourceRepository, ISavedListRepository,
      |          IResourceExporter)
Infrastructure (FileResourceRepository, FileSavedListRepository,
               CsvResourceExporter)   -- implements the Domain interfaces
```

`src/main.cpp` is the only place that knows every concrete class and wires
them together. Full design, data formats, decisions and limitations:
see the project documentation (v2).

```
src/
  domain/          entities, rules, storage interfaces
  application/     use cases (search, filter, sort, saved list)
  infrastructure/  files, CSV
  presentation/    console UI
tests/             automated tests (no external framework needed)
data/catalog.txt   sample catalog (format described in the file header)
```

## Catalog file format

One resource per line, UTF-8:

```
BOOK    "id" "title" "author" year "description" "url" "isbn"
ARTICLE "id" "title" "author" year "description" "url" "doi"
```

Lines starting with `#` and blank lines are ignored. Invalid lines are skipped
and reported at start-up with their line number.
