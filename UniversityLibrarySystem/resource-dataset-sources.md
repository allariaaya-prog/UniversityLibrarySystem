
# Resource Dataset Sources

## 1. Overview

The University Library Resource Discovery System uses a curated local dataset to demonstrate resource discovery, search, filtering, sorting, bookmarking, and external resource access.

The initial dataset contains seven academic resources:

- 4 books
- 3 research articles

The selected resources focus primarily on software engineering, software design, object-oriented programming, and requirements engineering.

This dataset is intended for development, demonstration, and functional testing. It does not represent the complete collection of Al al-Bayt University Library.

## 2. Book Sources

| ID | Title | Author | Year | ISBN |
|---|---|---|---|---|
| B001 | Clean Code: A Handbook of Agile Software Craftsmanship | Robert C. Martin | 2008 | 9780132350884 |
| B002 | Design Patterns: Elements of Reusable Object-Oriented Software | Erich Gamma et al. | 1994 | 9780201633610 |
| B003 | Head First Design Patterns | Eric Freeman et al. | 2020 | 9781492077992 |
| B004 | Refactoring: Improving the Design of Existing Code | Martin Fowler | 2018 | 9780134757599 |

### Publisher References

- B001: https://www.pearson.com/en-us/subject-catalog/p/clean-code-a-handbook-of-agile-software-craftsmanship/P200000009044/9780132350884
- B002: https://www.pearson.com/en-us/subject-catalog/p/design-patterns-elements-of-reusable-object-oriented-software/P200000009480/9780201633610
- B003: https://www.oreilly.com/library/view/head-first-design/9781492077992/
- B004: https://www.pearson.com/en-us/subject-catalog/p/refactoring-improving-the-design-of-existing-code/P200000000254/9780134757599

## 3. Research Article Sources

| ID | Title | Year | DOI |
|---|---|---|---|
| A001 | Requirements Engineering Tools: An Evaluation | 2021 | 10.1109/MS.2021.3058394 |
| A002 | Integration of Software Architecture in Requirements Elicitation for Rapid Software Development | 2022 | 10.1109/ACCESS.2022.3177659 |
| A003 | Requirements Engineering for Research Software: A Vision | 2024 | 10.1109/RE59067.2024.00050 |

### Publisher References

- A001: https://ieeexplore.ieee.org/abstract/document/9408308
- A002: https://ieeexplore.ieee.org/abstract/document/9780375
- A003: https://ieeexplore.ieee.org/document/10628474/

## 4. Data Scope and Limitations

The dataset is a manually curated collection of academic resource metadata.

The following limitations apply:

1. The dataset is not synchronized with the university library catalog.
2. Resource records do not represent confirmed university library holdings.
3. The system does not provide real-time availability, borrowing status, or subscription information.
4. External URLs direct users to publisher or publication pages. Access to full text may require a subscription or institutional authorization.
5. Resource IDs are internal identifiers used by this application. They are not official university catalog identifiers.

## 5. Data Format

Resource records are stored in a structured text file.

Each record contains:

- Resource type
- Resource ID
- Title
- Author
- Publication year
- Description
- External resource URL
- ISBN for books or DOI for research articles

The dataset follows the existing file format supported by the application's data loading and persistence components.

## 6. Maintenance

New resources can be added by following the established record format.

Each new record should be checked for:

- Valid resource type and unique ID.
- Accurate bibliographic information.
- Valid ISBN or DOI where applicable.
- A relevant external reference URL.
- A valid publication year.
