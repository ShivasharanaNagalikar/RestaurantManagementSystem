# Restaurant Management System -- Design Decisions

This document records important technical and architectural decisions
made during development.

The objective is to understand not only what we implemented, but also
why we selected a particular approach. Existing decisions are retained
as the project evolves; their status or explanation may be extended when
implementation progresses.

------------------------------------------------------------------------

## 1. Use C++17

**Decision:** Use C++17 as the project language standard.

**Reason:** - Provides modern C++ language features. - Supports
`std::make_unique`. - Offers improved standard library capabilities. -
Provides a suitable foundation for learning modern C++ development.

------------------------------------------------------------------------

## 2. Use an Abstract Restaurant Base Class

**Decision:** Create an abstract `Restaurant` class.

**Reason:** - Different restaurant types share common properties. -
Common information should not be duplicated. - Derived classes should
implement restaurant-specific behaviour.

**Common properties:** - Restaurant ID - Restaurant name - Address

**Common interface:** - `displayHotelDetails()`

**Alternative considered:** Implement each restaurant independently.

**Why rejected:** This would duplicate common fields and behaviour.

------------------------------------------------------------------------

## 3. Use Virtual Inheritance for the Diamond Problem

**Decision:** `MexicanRestaurant` and `IndianRestaurant` virtually
inherit from `Restaurant`.

``` cpp
class MexicanRestaurant : virtual public Restaurant
{
};

class IndianRestaurant : virtual public Restaurant
{
};
```

**Reason:**

`FusionRestaurant` inherits from both intermediate classes. Without
virtual inheritance, it would contain two separate `Restaurant` base
subobjects.

Virtual inheritance ensures one shared `Restaurant` base subobject.

**Important:** The most-derived class, `FusionRestaurant`, is
responsible for initializing the virtual `Restaurant` base.

------------------------------------------------------------------------

## 4. Keep Restaurant Specialities in Their Respective Classes

**Decision:** - `MexicanRestaurant` owns its Mexican speciality. -
`IndianRestaurant` owns its Indian speciality. - `FusionRestaurant`
accesses both through getters.

**Reason:** - Avoids duplicating speciality data. - Maintains
encapsulation. - Keeps responsibility with the appropriate class.

**Alternative considered:** Store both specialities again inside
`FusionRestaurant`.

**Why rejected:** This would duplicate data already maintained by the
parent classes.

------------------------------------------------------------------------

## 5. Separate Menu from Restaurant

**Decision:** Implement `Menu` as a separate class rather than making it
part of the restaurant inheritance hierarchy.

**Reason:** - A restaurant has a menu. - A menu contains menu items. -
Menu management is a separate responsibility from restaurant identity
and speciality.

This is a composition relationship.

------------------------------------------------------------------------

## 6. Use an Abstract MenuItem Base Class

**Decision:** Create an abstract `MenuItem` class.

**Reason:** - All menu items share ID, name, and price. - Different item
categories need different display behaviour. - Common operations should
be available through one interface.

Derived classes: - `Beverage` - `Snack` - `MainCourse`

The `displayItem()` method is pure virtual to enforce category-specific
implementation.

------------------------------------------------------------------------

## 7. Use `std::vector<std::unique_ptr<MenuItem>>`

**Decision:** The `Menu` class stores menu items using:

``` cpp
std::vector<std::unique_ptr<MenuItem>> items;
```

**Reason:** - The menu owns the items. - Menu items have different
derived types. - Runtime polymorphism is required. - Automatic memory
cleanup is important. - Ownership should be explicit.

**Alternative 1:** `std::vector<MenuItem*>`

Rejected because raw pointers do not automatically manage the lifetime
of pointed-to objects.

**Alternative 2:** `std::vector<MenuItem>`

Rejected because storing abstract base objects directly is not possible,
and storing derived objects through base values would cause object
slicing.

**Selected approach:** `unique_ptr` provides exclusive ownership and
supports polymorphic objects.

------------------------------------------------------------------------

## 8. Use a Virtual Destructor in Polymorphic Base Classes

**Decision:** Declare virtual destructors in polymorphic base classes.

``` cpp
virtual ~Restaurant() = default;
virtual ~MenuItem() = default;
```

**Reason:**

Derived objects may be destroyed through base-class pointers.

A virtual destructor ensures the appropriate derived destructor is
called when deleting through a base pointer.

------------------------------------------------------------------------

## 9. Use Globally Unique Menu Item IDs

**Decision:** Menu item IDs should be unique across the entire menu,
regardless of category.

Original example:

  Item ID   Category     Item
  --------- ------------ --------------
  101       Beverage     Coca Cola
  201       Snack        French Fries
  301       MainCourse   Veg Biryani

Current console sample data uses:

  Item ID   Category     Item
  --------- ------------ --------------
  1         MainCourse   Veg Biriyani
  2         Snack        French Fries
  3         Beverage     Coca Cola

**Reason:** - Simplifies item lookup. - Prevents ambiguity in
`findItem(int itemId)`. - Makes removal and order selection easier.

**Alternative considered:** Allow the same ID in different categories.

**Why rejected:** A lookup using only the item ID would become
ambiguous.

The example IDs are illustrative; the rule is uniqueness within the
menu, not a fixed numbering scheme.

------------------------------------------------------------------------

## 10. Keep Menu Ownership Inside the Menu Class

**Decision:** `Menu` owns its menu items.

**Reason:** - The menu controls item addition and removal. - Removing an
item releases its owned object. - Destroying the menu releases all
remaining items. - Ownership is clear and predictable.

The application should not manually delete objects owned by
`unique_ptr`.

------------------------------------------------------------------------

## 11. Use Const Correctness

**Decision:** Use const member functions for methods that do not modify
object state.

Example:

``` cpp
const std::string& getRestaurantName() const;
```

**Reason:** - Prevents unintended modification. - Avoids unnecessary
copying. - Makes interfaces safer. - Communicates the intended behaviour
of methods.

------------------------------------------------------------------------

## 12. Keep Business Logic Independent of the UI

**Decision:** The business logic should not depend on console-specific
or MFC-specific code.

**Reason:** - The same business logic should support multiple
interfaces. - The current console application is a starting point. - A
future MFC application should reuse the existing classes.

**Architecture direction:**

``` text
Console UI ----\\
                \\
                 Business / Domain Logic
                /
MFC UI --------/
                     |
                     v
                Data Access (planned)
                     |
                     v
                  Database (planned)
```

The current console application uses `ConsoleUI` as the presentation
component. The future MFC application should call the same
business/domain operations.

**Boundary:** Do not introduce MFC headers, window classes, or message
handling into `Menu`, `Order`, `OrderItem`, or `OrderManager`.

------------------------------------------------------------------------

## 13. Capture Order Item Price at Order Time

**Decision:** An order item stores a snapshot of the selected menu
item's ID, name, and price.

**Reason:**

Consider this scenario:

1.  A customer orders an item priced at ₹200.
2.  The menu price changes to ₹250.
3.  The existing order should still reflect ₹200.

The order represents a transaction made at a particular point in time.
It should not depend on subsequent menu changes.

**Status:** Implemented in `OrderItem`. The order item copies the menu
item's identifying and pricing information when it is created rather
than retaining a dependency on the menu item for its price.

------------------------------------------------------------------------

## 14. Avoid Unnecessary Abstractions

**Decision:** Introduce additional service, factory, or repository
classes only when there is a genuine need.

**Reason:** - Avoid unnecessary complexity. - Keep the code
understandable. - Introduce design patterns when they solve an actual
problem. - Prefer straightforward solutions over premature abstraction.

This is also why a separate generic application manager has not been
introduced. `main.cpp` composes the application objects, while
`OrderManager` has the focused responsibility of coordinating order
operations.

------------------------------------------------------------------------

## 15. Git and Version Control

**Decision:** Maintain the project in Git from the beginning.

**Reason:** - Track implementation milestones. - Preserve working
versions. - Review changes. - Maintain project history. - Publish the
completed core project on GitHub.

Each meaningful sprint should have a separate commit. Once the MFC
foundation is available, feature work can be developed in focused
branches and merged through reviewed changes.

------------------------------------------------------------------------

## 16. Future Decisions -- Pending

Record decisions here as the project evolves:

-   Order status management.
-   Billing and tax calculation.
-   Database selection and persistence strategy.
-   Repository design, if justified by persistence requirements.
-   Exception handling strategy beyond the current invalid-quantity
    validation.
-   Logging strategy.
-   Unit testing approach and test coverage.
-   MFC integration details and UI-to-business-layer communication.
-   Application configuration.
-   Whether and how orders should be edited or cancelled.
-   Input-validation policy for the console and future MFC interface.

**Status note:** Order ownership and the current order lifecycle have
been implemented: `OrderManager` owns orders, and each `Order` owns its
order items. The remaining decisions above are still pending.

**Document status:** Evolving. Decisions may be revised when new
requirements or technical constraints justify a change.
