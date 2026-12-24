# Restaurant Management System – Architecture

## 1. Project Overview

The Restaurant Management System is a C++17 application developed using Object-Oriented Programming principles.

The initial version is a console-based application. The business logic will later be reused in a Windows desktop application built using MFC.

### Technology Stack

| Area | Technology |
|---|---|
| Language | C++17 |
| IDE | Visual Studio |
| Compiler | MSVC |
| Build | Visual Studio project / CMake (planned) |
| Version control | Git |
| Repository | GitHub |

## 2. Project Goals

- Manage different restaurant types.
- Maintain restaurant menus.
- Support different categories of menu items.
- Manage customer orders.
- Calculate bills.
- Apply OOP principles and appropriate design practices.
- Reuse business logic in a future MFC application.
- Introduce database persistence in a later phase.

## 3. High-Level Architecture

The intended architecture separates presentation, business logic, and data access.

```text
              Presentation Layer
             (Console UI / MFC UI)
                      |
                      v
              Business Logic Layer
       (Restaurant, Menu, Order, Billing)
                      |
                      v
               Data Access Layer
          (Repository / Database Access)
                      |
                      v
                   Database
```

### Layer Responsibilities

**Presentation Layer**
- Displays information to users.
- Accepts user input.
- Invokes business operations.
- Does not contain core business rules.

**Business Logic Layer**
- Manages restaurants, menus, and orders.
- Applies validation and business rules.
- Calculates order totals and bills.
- Should remain independent of MFC.

**Data Access Layer**
- Handles persistence.
- Reads and writes application data.
- Will be introduced when database integration begins.

## 4. Current Class Structure

### Restaurant Hierarchy

```text
                    Restaurant
                    (Abstract)
                   /          \
          MexicanRestaurant  IndianRestaurant
                   \          /
                    \        /
                  FusionRestaurant
```

`MexicanRestaurant` and `IndianRestaurant` virtually inherit from `Restaurant`.

This ensures that `FusionRestaurant` contains only one shared `Restaurant` base subobject.

### Restaurant Responsibilities

**Restaurant**
- Stores restaurant ID.
- Stores restaurant name.
- Stores restaurant address.
- Defines the common restaurant interface.
- Declares `displayHotelDetails()` as a pure virtual function.

**MexicanRestaurant**
- Inherits from `Restaurant`.
- Maintains Mexican speciality information.
- Implements restaurant details display.

**IndianRestaurant**
- Inherits from `Restaurant`.
- Maintains Indian speciality information.
- Implements restaurant details display.

**FusionRestaurant**
- Inherits from both Mexican and Indian restaurant classes.
- Maintains both specialities through its parent classes.
- Implements the combined restaurant details display.

## 5. Menu Management

The menu is designed as a separate entity rather than being part of the restaurant inheritance hierarchy.

### Menu Item Hierarchy

```text
                 MenuItem
                 (Abstract)
                /    |     \
               /     |      \
         Beverage  Snack  MainCourse
```

### MenuItem

Responsibilities:
- Store item ID.
- Store item name.
- Store item price.
- Define a common `displayItem()` interface.

### Derived Menu Items

**Beverage**
- Represents drinks.

**Snack**
- Represents snack items.

**MainCourse**
- Represents main-course dishes.

Each derived class provides its own `displayItem()` implementation.

### Menu

Responsibilities:
- Own menu items.
- Add new items.
- Display menu items.
- Find items using their IDs.
- Remove items.
- Prevent duplicate item IDs.

### Ownership Model

```text
                 Menu
                  |
                  | owns
                  v
       vector<unique_ptr<MenuItem>>
                  |
          -------------------
          |        |        |
          v        v        v
       Beverage  Snack  MainCourse
```

The `Menu` class owns its menu items through `std::unique_ptr`.

This provides automatic memory management and supports runtime polymorphism.

## 6. Order Management – Planned

Order management is the next development phase.

### Proposed Classes

**Order**
- Represents a customer's order.
- Contains order items.
- Tracks order status.
- Calculates the order total through appropriate business operations.

**OrderItem**
- Represents an item included in an order.
- Stores the selected item information.
- Captures the item name and price at order time.

**OrderManager**
- Creates orders.
- Adds items to orders.
- Removes items from orders.
- Retrieves order information.

### Important Design Consideration

An order item should retain a snapshot of the selected menu item's name and price.

Changing a menu item's price later must not change the price of an existing order.

## 7. Billing – Planned

The `Billing` class will be responsible for:
- Calculating the final amount.
- Applying applicable discounts or taxes when introduced.
- Generating a bill summary.

Billing should use order information rather than directly depending on menu implementation details.

## 8. Planned Application Structure

The project will gradually move toward the following organization:

```text
RestaurantManagement/
|
|-- docs/
|   |-- CppConcepts.md
|   |-- Architecture.md
|   |-- DesignDecisions.md
|
|-- Restaurant/
|   |-- Restaurant.h
|   |-- Restaurant.cpp
|   |-- MexicanRestaurant.h
|   |-- MexicanRestaurant.cpp
|   |-- IndianRestaurant.h
|   |-- IndianRestaurant.cpp
|   |-- FusionRestaurant.h
|   |-- FusionRestaurant.cpp
|
|-- Menu/
|   |-- Menu.h
|   |-- Menu.cpp
|   |-- MenuItem.h
|   |-- MenuItem.cpp
|   |-- Beverage.h
|   |-- Beverage.cpp
|   |-- Snack.h
|   |-- Snack.cpp
|   |-- MainCourse.h
|   |-- MainCourse.cpp
|
|-- Order/                 (Planned)
|-- Billing/               (Planned)
|-- main.cpp
```

This is the intended logical organization. The physical Visual Studio project structure can be adjusted as implementation evolves.

## 9. Future Enhancements

1. Complete order management.
2. Implement billing.
3. Introduce input validation and error handling.
4. Add unit tests using Google Test.
5. Improve build organization using CMake.
6. Integrate database persistence.
7. Develop an MFC desktop interface.
8. Publish completed milestones and documentation on GitHub.

## 10. Architecture Principles

- Keep UI independent from business logic.
- Prefer composition where it represents ownership or a has-a relationship.
- Use inheritance when there is a genuine is-a relationship.
- Prefer smart pointers for ownership management.
- Keep data members private.
- Use const correctness.
- Avoid unnecessary abstractions and overengineering.
- Keep classes focused on clear responsibilities.

**Document status:** Evolving. Update this document whenever the architecture changes.