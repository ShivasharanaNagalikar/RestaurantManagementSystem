# Restaurant Management System -- Architecture

## 1. Project Overview

The Restaurant Management System is a C++17 application developed using
Object-Oriented Programming principles.

The project currently has a working console application. Its business
and domain classes are being kept reusable so that a Windows desktop
interface built using MFC can be added without rewriting the core order
and menu logic.

### Technology Stack

  Area                        Technology
  --------------------------- -----------------------------------------
  Language                    C++17
  IDE                         Visual Studio
  Compiler                    MSVC
  Build                       Visual Studio project / CMake (planned)
  Version control             Git
  Repository                  GitHub
  Current interface           Console
  Planned desktop interface   MFC
  Planned testing             Google Test / Google Mock

## 2. Project Goals

-   Manage different restaurant types.
-   Maintain restaurant menus.
-   Support different categories of menu items.
-   Manage customer orders.
-   Calculate order totals and, in a later phase, complete bills.
-   Apply OOP principles and appropriate design practices.
-   Reuse business logic in a future MFC application.
-   Introduce database persistence in a later phase.
-   Maintain useful project documentation and Git history.

## 3. High-Level Architecture

The intended architecture separates presentation, business logic, and
data access.

``` text
              Presentation Layer
             (Console UI / MFC UI)
                      |
                      v
              Business Logic Layer
       (Menu, OrderManager, Order, OrderItem)
                      |
                      v
               Data Access Layer
          (Repository / Database Access)
                      |
                      v
                   Database
```

The current implementation has no database or data-access layer. The
diagram describes the intended direction, not a claim that persistence
has already been implemented.

### Layer Responsibilities

**Presentation Layer** - Displays information to users. - Accepts and
validates basic user input. - Invokes business operations. - Controls
the interaction flow. - Does not own the core business rules. - Current
implementation: `ConsoleUI`. - Planned implementation: MFC
views/dialogs.

**Business Logic and Domain Layer** - Manages menu items and orders. -
Applies domain validation and business rules. - Calculates order-item
and order totals. - Coordinates order creation and item selection. -
Must remain independent of console and MFC APIs.

**Data Access Layer -- Planned** - Handles persistence. - Reads and
writes application data. - Will be introduced when database integration
begins.

## 4. Current Class Structure

### Restaurant Hierarchy

``` text
                    Restaurant
                    (Abstract)
                   /          \
          MexicanRestaurant  IndianRestaurant
                   \          /
                    \        /
                  FusionRestaurant
```

`MexicanRestaurant` and `IndianRestaurant` virtually inherit from
`Restaurant`.

This ensures that `FusionRestaurant` contains only one shared
`Restaurant` base subobject.

### Restaurant Responsibilities

**Restaurant** - Stores restaurant ID. - Stores restaurant name. -
Stores restaurant address. - Defines the common restaurant interface. -
Declares `displayHotelDetails()` as a pure virtual function.

**MexicanRestaurant** - Inherits from `Restaurant` using virtual
inheritance. - Maintains Mexican speciality information. - Implements
restaurant details display.

**IndianRestaurant** - Inherits from `Restaurant` using virtual
inheritance. - Maintains Indian speciality information. - Implements
restaurant details display.

**FusionRestaurant** - Inherits from both Mexican and Indian restaurant
classes. - Maintains both specialities through its parent classes. -
Implements the combined restaurant details display.

## 5. Menu Management

The menu is designed as a separate entity rather than being part of the
restaurant inheritance hierarchy.

### Menu Item Hierarchy

``` text
                 MenuItem
                 (Abstract)
                /    |     \
               /     |      \
         Beverage  Snack  MainCourse
```

### MenuItem

Responsibilities: - Store item ID. - Store item name. - Store item
price. - Define a common `displayItem()` interface.

### Derived Menu Items

**Beverage** represents drinks.

**Snack** represents snack items.

**MainCourse** represents main-course dishes.

Each derived class provides its own `displayItem()` implementation.

### Menu

Responsibilities: - Own menu items. - Add new items. - Display menu
items. - Find items using their IDs. - Remove items. - Prevent duplicate
item IDs.

### Ownership Model

``` text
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

The `Menu` class owns its menu items through `std::unique_ptr`. This
provides automatic memory management and supports runtime polymorphism.

## 6. Order Management -- Implemented

Order management is implemented in the current console application.

### OrderItem

`OrderItem` represents one menu item included in an order.

Responsibilities: - Store the selected menu item's ID. - Store a
snapshot of its name. - Store a snapshot of its unit price. - Store the
requested quantity. - Calculate the line total. - Increase the quantity
when the same item is added again.

The item name and price are copied from the selected `MenuItem` when the
order item is created. This prevents later menu changes from changing an
existing order's recorded details.

### Order

`Order` represents a customer's order.

Responsibilities: - Store an order ID. - Own its `OrderItem` objects. -
Add order items. - Combine repeated additions of the same menu item by
increasing quantity. - Calculate the order total. - Display order
details.

The order owns its order items through `std::unique_ptr`.

### OrderManager

`OrderManager` coordinates order operations.

Responsibilities: - Hold a reference to the `Menu` used to look up
available items. - Create and own orders. - Assign order IDs. - Retrieve
an order by ID. - Add a menu item to an order. - Expose the collection
of orders for read-only listing.

Ownership and dependency model:

``` text
                 main()
                   |
          owns / composes objects
             /           \
            v             v
          Menu       OrderManager
                         |
                         | owns
                         v
             vector<unique_ptr<Order>>
                         |
                         | owns
                         v
             vector<unique_ptr<OrderItem>>

OrderManager ---- non-owning reference ----> Menu
ConsoleUI ------- non-owning references ---> Menu, OrderManager,
                                             Restaurant collection
```

`OrderManager` does not own the `Menu`; it uses a reference. Therefore,
the `Menu` must outlive the `OrderManager`.

Pointers returned by order lookup functions are borrowed pointers. They
provide access to an order but do not transfer ownership. The caller
must not delete them.

## 7. Console UI -- Implemented

`ConsoleUI` is the current presentation component.

Responsibilities: - Display the main menu. - Display restaurants. -
Display menu items. - Start the order-creation interaction. - Accept
item IDs and quantities. - Ask `OrderManager` to perform order
operations. - Display the current order and saved orders. - Handle
user-facing input and error messages.

`ConsoleUI` holds references to the objects it uses. It does not own the
menu, restaurant collection, or order manager.

The current console workflow is:

``` text
main()
  |
  +-- Create Menu and sample MenuItems
  |
  +-- Create Restaurant collection
  |
  +-- Create OrderManager(Menu&)
  |
  +-- Create ConsoleUI(Menu&, OrderManager&, Restaurants&)
          |
          +-- Display main menu
          |
          +-- View restaurants
          |
          +-- View menu
          |
          +-- Create order
          |      |
          |      +-- OrderManager creates Order
          |      +-- User selects MenuItem ID and quantity
          |      +-- OrderManager finds MenuItem and Order
          |      +-- Order stores OrderItem snapshot
          |      +-- Display order total
          |
          +-- View saved orders
          |
          +-- Exit
```

## 8. Application Composition and Object Lifetime

`main.cpp` is the composition root: it creates the long-lived objects
and connects their dependencies.

The intended construction order is important:

1.  Create `Menu`.
2.  Populate the menu.
3.  Create the restaurant collection.
4.  Create `OrderManager` with a reference to the existing menu.
5.  Create `ConsoleUI` with references to the required objects.
6.  Run the UI.

Objects must be destroyed in the reverse order of construction. This is
safe for the current dependency direction because `OrderManager` and
`ConsoleUI` are destroyed before the `Menu` and restaurant collection
they reference.

Do not move object ownership into `ConsoleUI` merely to make the UI
work. The composition root should continue to control the application
object's lifetime.

## 9. Billing -- Planned

A dedicated billing capability has not yet been implemented.

The future billing functionality may: - Calculate the final amount. -
Apply applicable discounts or taxes when introduced. - Generate a bill
summary.

Billing should use order information rather than depending directly on
menu implementation details. Avoid introducing a separate `Billing`
class until the requirements justify its responsibilities.

## 10. Planned Application Structure

The following is a logical organization. Physical Visual Studio filters
and folders may differ and can be adjusted as the project evolves.

``` text
RestaurantManagement/
|
|-- docs/
|   |-- CppConcepts.md
|   |-- Architecture.md
|   |-- DesignDecisions.md
|
|-- Restaurant/
|   |-- Restaurant.h / Restaurant.cpp
|   |-- MexicanRestaurant.h / .cpp
|   |-- IndianRestaurant.h / .cpp
|   |-- FusionRestaurant.h / .cpp
|
|-- Menu/
|   |-- Menu.h / Menu.cpp
|   |-- MenuItem.h / MenuItem.cpp
|   |-- Beverage.h / Beverage.cpp
|   |-- Snack.h / Snack.cpp
|   |-- MainCourse.h / MainCourse.cpp
|
|-- Order/
|   |-- OrderItem.h / OrderItem.cpp
|   |-- Order.h / Order.cpp
|   |-- OrderManager.h / OrderManager.cpp
|
|-- UI/
|   |-- ConsoleUI.h / ConsoleUI.cpp
|   |-- (future MFC application files)
|
|-- main.cpp
```

This is a logical target structure, not a requirement to reorganize all
files immediately. Keep the current working project stable while
preparing the MFC transition.

## 11. Future Enhancements

1.  Finish remaining console input validation and error-handling
    improvements.
2.  Review and test order-management edge cases.
3.  Update and publish the console milestone and documentation on
    GitHub.
4.  Create the MFC application foundation.
5.  Reuse the existing business/domain classes from the MFC interface.
6.  Add unit tests using Google Test and Google Mock.
7.  Introduce CMake and improve build organization.
8.  Design and integrate database persistence.
9.  Implement billing when requirements are defined.

## 12. Architecture Principles

-   Keep UI independent of business logic.
-   Prefer composition where it represents ownership or a has-a
    relationship.
-   Use inheritance when there is a genuine is-a relationship.
-   Prefer smart pointers for ownership management.
-   Use references for required non-owning dependencies where
    appropriate.
-   Treat returned raw pointers as non-owning/borrowed unless ownership
    is explicitly documented.
-   Keep data members private.
-   Use const correctness.
-   Keep domain and business classes free from MFC dependencies.
-   Avoid unnecessary abstractions and overengineering.
-   Keep classes focused on clear responsibilities.
-   Make object lifetime and ownership explicit.

**Document status:** Evolving. Update this document whenever the
implemented architecture changes. Distinguish implemented functionality
from planned functionality.
