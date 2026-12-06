# Vet Clinic Management System

**Course project, topic 38:** *Разработване на C++ система за управление на ветеринарна клиника*

A console application in standard C++17 that runs the day-to-day work of a veterinary clinic:
registering owners and their pets, recording visits (diagnosis, services, treatment, price), searching
by owner name or microchip, filtering visits by date, and producing a financial report. All data is
stored in CSV files and survives between sessions.

## Contents

1. [Quick start](#1-quick-start)
2. [Features](#2-features)
3. [Example session](#3-example-session)
4. [UML class diagram](#4-uml-class-diagram)
5. [How each requirement is met](#5-how-each-requirement-is-met)
6. [Architecture](#6-architecture)
7. [Classes](#7-classes)
8. [Design decisions](#8-design-decisions)
9. [Validation rules](#9-validation-rules)
10. [Data files](#10-data-files)

---

## 1. Quick start

Requirements: a C++17 compiler (Visual Studio 2019+, g++ 9+ or clang 10+) and CMake 3.20+.
No external libraries.

### macOS / Linux

```
cmake -S . -B build
cmake --build build
./build/vetclinic
```

### Windows (Visual Studio)

Open the project folder with **File > Open > Folder**. Visual Studio detects `CMakeLists.txt`
automatically. Select `vetclinic.exe` as the startup item and run it. From a terminal:

```
cmake -S . -B build
cmake --build build --config Release
build\Release\vetclinic.exe
```

Run the program **from the project folder**: it reads and writes its data in `data/` relative to the
current directory.

### Data

`data/` already contains demo data: 4 owners, 7 pets and 12 visits. A clean copy is kept in
`data/sample/`. To reset the demo data:

```
cp data/sample/*.csv data/            (macOS / Linux)
copy data\sample\*.csv data\          (Windows)
```

To start with an empty clinic, delete the files in `data/`. They are created again on the first save.

### Running the tests

```
ctest --test-dir build --output-on-failure
```

or run `./build/vetclinic_tests` directly.

---

## 2. Features

| Menu option | What it does |
|---|---|
| 1. Register owner | name, phone and address; the owner gets the next free id |
| 2. Register pet | name, species, breed, age and a unique 15-digit microchip, attached to an owner |
| 3. Record visit | date, diagnosis, services, treatment and price, added to the pet's medical history |
| 4. List all owners | every owner with their pets |
| 5. Search owners by name | partial, case-insensitive (`iva` finds "Ivan Petrov" and "Maria Ivanova") |
| 6. Find pet by microchip | the full pet card with its complete medical history and the owner's contact |
| 7. List all pets | sorted by name or by age |
| 8. Visits in a date range | every visit between two dates, both included; enter the same date twice for a single day |
| 9. Financial report | number of visits, total revenue and average price, for all time or a period |
| 0. Exit | |

Every change is saved to disk immediately. Invalid input never crashes the program: it explains what
is wrong and asks again.

---

## 3. Example session

Sample output with the demo data.

**Option 6, find pet by microchip** (the pet card and medical sheets, printed with `operator<<`):

```
Microchip (15 digits): 100000000000001

=== Pet card ===
Name:      Rex
Species:   Dog
Breed:     German Shepherd
Age:       5
Microchip: 100000000000001
Owner id:  1
--- Medical history (3 visits) ---
Date:      2026-09-03
Diagnosis: Healthy
Services:  Annual check-up, rabies vaccination
Treatment:
Price:     55.00 EUR

Date:      2026-11-10
Diagnosis: Otitis externa
Services:  Exam, ear cleaning
Treatment: Ear drops twice daily for 7 days
Price:     65.00 EUR
...
Owner: Ivan Petrov, +359888123456
```

**Option 5, search owners by name:**

```
Name or part of a name: iva
2 owner(s) found:

Owner #1: Ivan Petrov
Phone:   +359888123456
Address: 12 Vitosha Blvd, Sofia
Pets:    Rex (Dog)  Mia (Cat)

Owner #2: Maria Ivanova
Phone:   0877111222
Address: 5 Rakovski St, Plovdiv
Pets:    Bella (Dog)  Kiki (Bird)
```

**Option 9, financial report:**

```
=== Financial report ===
Period:         all time
Visits:         12
Total revenue:  869.00 EUR
Average price:  72.42 EUR
```

**Invalid input is rejected and asked again:**

```
Microchip (15 digits): 123
The microchip must be exactly 15 digits. Please try again.
```

---

## 4. UML class diagram

![UML class diagram](uml.png)

- `Clinic`, `Owner`, `Pet` and `Visit` form a chain of strict composition (filled diamond): each part
  is stored inside its whole's `std::vector` and is destroyed with it.
- `Menu` holds references to `Clinic`, `ClinicRepository` and `ConsoleInput` (associations).
- `ClinicRepository` and `FinancialReport` use the model only temporarily (dependencies).

<details>
<summary>Diagram source (Mermaid)</summary>

```mermaid
classDiagram
    direction TB

    class Clinic {
        -vector~Owner~ m_owners
        -int m_nextOwnerId
        +Clinic()
        +Clinic(owners)
        +addOwner(name, phone, address) int
        +addOwner(owner) void
        +addPet(ownerId, pet) void
        +addVisit(microchip, visit) void
        +findOwnerById(id) const Owner#42;
        +findOwnersByName(query) vector~Owner~
        +findPetByMicrochip(microchip) const Pet#42;
        +microchipExists(microchip) bool
        +getPetsSortedByName() vector~Pet~
        +getPetsSortedByAge() vector~Pet~
        +getAllVisits() vector~Visit~
        +visitsBetween(from, to) vector~Visit~
    }

    class Owner {
        -int m_id
        -string m_name
        -string m_phone
        -string m_address
        -vector~Pet~ m_pets
        +Owner()
        +Owner(id, name, phone, address)
        +getX() and setX(value) for every field
        +addPet(pet) void
        +findPet(microchip) Pet#42;
        +isValidPhone(phone)$ bool
        +operator#lt;#lt;(out, owner) ostream&
    }

    class Pet {
        -string m_name
        -string m_species
        -string m_breed
        -int m_age
        -string m_microchip
        -int m_ownerId
        -vector~Visit~ m_history
        +Pet()
        +Pet(name, species, breed, age, microchip, ownerId)
        +getX() and setX(value) for every field
        +addVisit(visit) void
        +getHistory() vector~Visit~
        +isValidMicrochip(microchip)$ bool
        +operator#lt;(other) bool
        +operator#lt;#lt;(out, pet) ostream&
    }

    class Visit {
        -Date m_date
        -string m_diagnosis
        -string m_services
        -double m_price
        -string m_treatment
        -string m_petMicrochip
        +Visit()
        +Visit(date, diagnosis, services, price, treatment, petMicrochip)
        +getX() and setX(value) for every field
        +operator#lt;#lt;(out, visit) ostream&
    }

    class Date {
        -int m_day
        -int m_month
        -int m_year
        +Date()
        +Date(day, month, year)
        +getDay() int
        +getMonth() int
        +getYear() int
        +setDate(day, month, year) void
        +toString() string
        +isValid(day, month, year)$ bool
        +isLeapYear(year)$ bool
        +daysInMonth(month, year)$ int
        +parse(text)$ Date
        +operator#lt;(other) bool
        +operator#lt;=(other) bool
        +operator==(other) bool
    }

    class FinancialReport {
        -bool m_allTime
        -Date m_from
        -Date m_to
        -size_t m_visitCount
        -double m_totalRevenue
        +FinancialReport()
        +FinancialReport(visits)
        +FinancialReport(visits, from, to)
        +getVisitCount() size_t
        +getTotalRevenue() double
        +getAveragePrice() double
    }

    class ClinicRepository {
        -string m_directory
        +ClinicRepository()
        +ClinicRepository(directory)
        +load(warnings) Clinic
        +save(clinic) void
    }

    class ConsoleInput {
        -istream& m_in
        -ostream& m_out
        +ConsoleInput()
        +ConsoleInput(in, out)
        +readText(prompt) string
        +readInt(prompt, min, max) int
        +readPrice(prompt) double
        +readDate(prompt) Date
        +readMatching(prompt, isValid, error) string
    }

    class Menu {
        -Clinic& m_clinic
        -ClinicRepository& m_repository
        -ConsoleInput& m_input
        +Menu(clinic, repository, input)
        +Menu(clinic, repository, input, out)
        +run() void
    }

    Clinic "1" *-- "0..*" Owner : owns
    Owner "1" *-- "0..*" Pet : owns
    Pet "1" *-- "0..*" Visit : medical history
    Visit *-- "1" Date
    FinancialReport ..> Visit : sums up
    ClinicRepository ..> Clinic : loads and saves
    Menu --> Clinic
    Menu --> ClinicRepository
    Menu --> ConsoleInput
    Menu ..> FinancialReport : creates
```

</details>

---

## 5. How each requirement is met

| Requirement | Where and how |
|---|---|
| **Owner**: name, phone, address, list of pets | `src/model/Owner`: `std::vector<Pet>` |
| **Pet**: name, species, breed, age, microchip, medical history, owner | `src/model/Pet`: `std::vector<Visit>` history, `ownerId` |
| **Visit**: date, diagnosis, services, price, treatment, pet | `src/model/Visit`: `Date`, `petMicrochip` |
| Register owners and pets, record visits | `Clinic::addOwner`, `addPet`, `addVisit`; menu options 1–3 |
| Fast search by owner name or microchip | `Clinic::findOwnersByName` (partial, case-insensitive), `Clinic::findPetByMicrochip`; options 5–6 |
| Filter visits by period or date | `Clinic::visitsBetween(from, to)`, both ends included; option 8 |
| Financial report on total revenue | `FinancialReport`: visit count, total, average, for all time or a period; option 9 |
| **Strict composition** Owner → Pet → Visit | each part lives inside its whole's `std::vector` and is destroyed with it; parts refer back only by value (see [Design decisions](#8-design-decisions)) |
| All members `private`, public getters/setters | every class |
| **At least two constructors for every class** | all classes, including `Clinic`, `FinancialReport` (three), `ClinicRepository`, `ConsoleInput`, `Menu` and `InputClosed` |
| Collections in `std::vector` | owners in `Clinic`, pets in `Owner`, visits in `Pet` |
| `operator<<` for the pet card and the medical sheet | `Pet.cpp`, `Visit.cpp` (also `Owner`, `Date`, `FinancialReport`) |
| `operator<` for sorting pets by name or age | `Pet::operator<` sorts by name (age breaks ties); sorting by age passes a lambda to `std::sort` |
| `std::sort` and `std::find_if` | `Clinic::getPetsSortedByName/ByAge` use `std::sort`; `Owner::findPet` and `Clinic::findOwnerById` use `std::find_if` |
| Validation: calendar dates, positive prices, age, unique microchip | `Date::isValid` (leap years included), `Visit::setPrice`, `Pet::setAge`, `Clinic::addPet` |
| Protection against invalid user input | `ConsoleInput` re-asks until the input is valid; every menu action runs inside `try/catch` |
| Persistent CSV storage | `ClinicRepository` with `owners.csv`, `pets.csv`, `visits.csv` |
| UML class diagram | [section 4](#4-uml-class-diagram), image in `uml.png` |

---

## 6. Architecture

Layered. Dependencies only point downwards: the model knows nothing about the console or files, so
either could be replaced without touching it.

```
app/main.cpp          loads the data, runs the menu
src/ui/               Menu, ConsoleInput: the only code that talks to the user
src/persistence/      ClinicRepository, CsvUtils: the only code that touches files
src/service/          Clinic, FinancialReport: operations across the whole clinic
src/model/            Date, Visit, Pet, Owner: the data and its rules
src/util/             StringUtils: small shared text helpers
```

`src/` is built as a static library (`vetclinic_core`), which both the program and the tests link to.

### Project structure

```
cpp-course-project/
├── CMakeLists.txt
├── README.md
├── uml.png
├── app/main.cpp
├── src/
│   ├── model/        Date, Visit, Pet, Owner
│   ├── service/      Clinic, FinancialReport
│   ├── persistence/  ClinicRepository, CsvUtils
│   ├── ui/           Menu, ConsoleInput
│   └── util/         StringUtils
├── tests/            one test file per class, Check.h test helper
└── data/             owners.csv, pets.csv, visits.csv (+ sample/ with clean demo data)
```

---

## 7. Classes

| Class | Responsibility | Key rules and methods |
|---|---|---|
| `Date` | a calendar date | real date incl. leap years, years 1900–2100; `parse("YYYY-MM-DD")`, `<`, `<=`, `==`, `<<` |
| `Visit` | one medical sheet | price > 0 and finite; diagnosis and services required; `<<` prints the sheet |
| `Pet` | pet card + medical history | age 0–100; 15-digit microchip; `addVisit`; `<` by name; `<<` prints the card with full history |
| `Owner` | owner + their pets | phone 7–15 digits, optional `+`; `addPet`; `findPet` via `std::find_if`; `<<` |
| `Clinic` | all owners; operations across the clinic | unique microchip clinic-wide, owner must exist; search, sort, date filter |
| `FinancialReport` | revenue summary | visit count, total revenue, average price; for all time or a period |
| `ClinicRepository` | CSV load and save | skips bad lines with a warning, backs up the file, saves safely |
| `ConsoleInput` | reading user input | `readInt(min, max)`, `readPrice`, `readDate`, … re-ask until valid |
| `Menu` | the main menu | one method per option; catches errors so the program never crashes |

---

## 8. Design decisions

**Back-references by value.** A `Pet` lives inside its owner's `std::vector<Pet>`, and a pointer to a
vector element becomes invalid when the vector reallocates. `Pet` therefore stores `ownerId` and
`Visit` stores `petMicrochip`, which can never dangle.

**Sorting.** `Pet::operator<` compares names, with age as a tie-break, so
`std::sort(pets.begin(), pets.end())` sorts by name. A single `operator<` defines a single ordering,
so sorting by age passes a lambda comparator to `std::sort`.

**Constructors delegate to setters.** Each validation rule exists in one place. Invalid values throw
`std::invalid_argument`, so an invalid object cannot be created.

**No plain setters on `Clinic` and `FinancialReport`.** `Clinic` changes only through `addOwner`,
`addPet` and `addVisit`, which enforce the clinic-wide rules (the owner exists, the microchip is
unique); a `setOwners` would bypass them. `FinancialReport` is a calculated result, so its totals are
read-only. The model classes (`Owner`, `Pet`, `Visit`, `Date`) have full setters.

**`Date::setDate(day, month, year)`.** The three parts are validated together. Separate setters would
pass through invalid intermediate dates, such as 31 February when moving from 31 January.

**Immediate, safe saving.** Every change is written to disk at once, so closing the program never
loses data. Each file is written to a temporary file and then renamed, so an interrupted save never
leaves a half-written file.

**Line-based input.** Input is read with `std::getline` and converted strictly, so `"12abc"` is
rejected instead of being read as `12`, and invalid input never leaves the stream in a failed state.

---

## 9. Validation rules

| Field | Rule |
|---|---|
| Date | real calendar date between 1900-01-01 and 2100-12-31, format `YYYY-MM-DD` |
| Price | positive, at most 2 decimals |
| Pet age | 0 to 100 years |
| Microchip | exactly 15 digits (ISO 11784), unique in the whole clinic |
| Phone | 7 to 15 digits, optionally starting with `+` |
| Names, species, diagnosis, services, address | required |
| Breed, treatment | optional |
| Any text | must not contain `;` (the CSV separator) |
| Date range | the start date must not be after the end date |

Validation happens at two levels:

1. **The classes protect themselves:** setters throw `std::invalid_argument`; `Clinic` throws on a
   duplicate microchip or an unknown owner.
2. **User input:** `ConsoleInput` asks again until the input is valid, and closed input
   (Ctrl+D / Ctrl+Z) exits cleanly.

---

## 10. Data files

Stored in `data/`, `;`-separated, one header row per file:

```
owners.csv   id;name;phone;address
pets.csv     microchip;ownerId;name;species;breed;age
visits.csv   microchip;date;diagnosis;services;price;treatment
```

- Load order: owners, then pets (attached by `ownerId`), then visits (attached by `microchip`).
  Loading goes through the same `Clinic` methods as the menu, so the same rules apply.
- A line with invalid data is skipped with a warning naming the file and line. The rest still loads,
  and the original file is backed up as `*.bak`, so nothing is lost.
- Missing files mean an empty clinic (first run).
