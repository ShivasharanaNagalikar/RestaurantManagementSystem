# C++ Concepts -- Restaurant Management System

This document captures the C++ concepts learned and applied while
developing the Restaurant Management System.

It is an evolving learning reference. New concepts, implementation
decisions, and debugging lessons will be added as the project
progresses.

------------------------------------------------------------------------

## 1. C++ Project Structure

### Header files (`.h` / `.hpp`)

-   Declare classes, member variables, and function signatures.
-   Provide the interface other files can use.
-   Use `#pragma once` or include guards to prevent multiple inclusion.
-   Avoid putting `using namespace std;` in header files.

### Source files (`.cpp`)

-   Contain method definitions and implementation logic.
-   Include the corresponding header file.
-   Use the scope resolution operator (`::`) to define class methods
    outside the class.

Example:

``` cpp
// Menu.h
#pragma once

class Menu
{
public:
    void displayMenu() const;
};
```

``` cpp
// Menu.cpp
#include "Menu.h"
#include <iostream>

void Menu::displayMenu() const
{
    std::cout << "Displaying menu\\n";
}
```

**Important:** If a method is declared but not defined, or its `.cpp`
file is not included in the build, the linker may report an unresolved
external symbol.

### Declaration vs Definition

-   Declaration tells the compiler that a function exists.
-   Definition provides the actual implementation.
-   The declaration and definition must have matching signatures.

------------------------------------------------------------------------

## 2. Object-Oriented Programming

### Encapsulation

Encapsulation combines data and related operations inside a class.

Use private data members and expose only the required operations through
public methods.

``` cpp
class MenuItem
{
private:
    int itemID;
    double itemPrice;

public:
    int getItemID() const;
    double getItemPrice() const;
};
```

Benefits: - Protects internal data. - Controls how data is accessed or
modified. - Reduces unwanted dependencies.

### Abstraction

Abstraction exposes what an object does while hiding implementation
details.

In C++, abstract classes and pure virtual functions are commonly used.

``` cpp
class Restaurant
{
public:
    virtual void displayHotelDetails() const = 0;
    virtual ~Restaurant() = default;
};
```

A class containing at least one pure virtual function is abstract and
cannot be instantiated directly.

### Inheritance

Inheritance allows a derived class to reuse and extend a base class.

``` cpp
class Restaurant
{
public:
    void display();
};

class IndianRestaurant : public Restaurant
{
};
```

Common inheritance types: - Single inheritance - Multilevel
inheritance - Multiple inheritance - Hierarchical inheritance - Hybrid
inheritance

### Polymorphism

Polymorphism allows the same interface to produce different behaviour
depending on the actual object.

Two common forms: - Compile-time polymorphism: function overloading and
operator overloading. - Runtime polymorphism: virtual functions and
overriding.

------------------------------------------------------------------------

## 3. Constructors and Initialization

### Constructor

A constructor initializes an object when it is created.

``` cpp
class MenuItem
{
private:
    int itemID;

public:
    MenuItem(int id) : itemID(id) {}
};
```

### Member Initializer List

The initializer list initializes members before the constructor body
executes.

``` cpp
MenuItem(int id, std::string name, double price)
    : itemID(id), itemName(name), itemPrice(price)
{
}
```

It is preferred for: - Initializing data members. - Initializing base
classes. - Initializing `const` members and references. - Avoiding
unnecessary default construction followed by assignment.

### Base Class Constructor

A derived class should initialize its base class through the initializer
list.

``` cpp
IndianRestaurant(int id, const std::string& name)
    : Restaurant(id, name)
{
}
```

A derived class cannot directly initialize private members belonging to
its base class.

### Constructor Execution Order

For an ordinary derived object: 1. Virtual base classes are initialized
first. 2. Non-virtual base classes are initialized. 3. Data members are
initialized in their declaration order. 4. Constructor body executes.

Destruction happens in reverse order.

------------------------------------------------------------------------

## 4. Inheritance and the Diamond Problem

### Multiple Inheritance

A class can inherit from more than one base class.

``` cpp
class FusionRestaurant :
    public MexicanRestaurant,
    public IndianRestaurant
{
};
```

### Diamond Problem

``` text
          Restaurant
          /        \\
   Mexican          Indian
          \\        /
       FusionRestaurant
```

Without virtual inheritance, `FusionRestaurant` would contain two
separate `Restaurant` base subobjects.

This can create ambiguity when accessing base-class members.

### Virtual Inheritance

``` cpp
class MexicanRestaurant : virtual public Restaurant
{
};

class IndianRestaurant : virtual public Restaurant
{
};
```

This ensures that the final derived class shares one `Restaurant` base
subobject.

### Most-Derived Class Responsibility

When constructing a `FusionRestaurant`, the most-derived class
initializes the virtual base.

``` cpp
FusionRestaurant(...)
    : Restaurant(id, name, address),
      MexicanRestaurant(...),
      IndianRestaurant(...)
{
}
```

The `Restaurant` initializers inside the intermediate constructors are
ignored when the object is a `FusionRestaurant`.

------------------------------------------------------------------------

## 5. Virtual Functions and Runtime Polymorphism

### Pure Virtual Function

``` cpp
virtual void displayHotelDetails() const = 0;
```

-   Makes the class abstract.
-   Requires concrete derived classes to provide an implementation.
-   Defines a common interface.

### Override

``` cpp
void displayHotelDetails() const override;
```

`override` tells the compiler that the function is intended to override
a virtual base-class function.

It helps detect signature mismatches, such as accidentally omitting
`const`.

### Virtual Dispatch

``` cpp
Restaurant* restaurant = /* address of an IndianRestaurant object */;
restaurant->displayHotelDetails();
```

Because the function is virtual, the derived implementation is called.

The call is resolved at runtime based on the actual object type.

### Vptr and Vtable

A typical C++ implementation uses: - **Vtable:** A compiler-generated
table containing virtual function dispatch information. - **Vptr:** A
pointer commonly stored in a polymorphic object to locate the relevant
virtual table.

These are common implementation techniques, not mechanisms explicitly
mandated by the C++ standard.

### Virtual Destructor

``` cpp
virtual ~Restaurant() = default;
```

A virtual destructor is important when objects may be deleted through a
base-class pointer.

Without a virtual base destructor, deleting a derived object through a
base pointer results in undefined behaviour.

------------------------------------------------------------------------

## 6. Pointers and Memory Management

### Stack and Heap

-   Local automatic objects have automatic storage duration and are
    commonly stored on the stack.
-   Dynamically allocated objects have dynamic storage duration and are
    commonly stored on the heap.

``` cpp
Menu menu; // Automatic object
```

### Raw Pointers

A raw pointer stores an address.

``` cpp
int value = 10;
int* ptr = &value;
```

A raw pointer does not automatically manage the lifetime of the object
it points to.

Potential problems: - Memory leaks. - Dangling pointers. - Double
deletion. - Unclear ownership.

### Dangling Pointer

A pointer that refers to an object whose lifetime has ended is a
dangling pointer.

### RAII

Resource Acquisition Is Initialization (RAII) ties resource lifetime to
object lifetime.

Resources are acquired during construction and released during
destruction.

This is a foundation of safe C++ resource management.

------------------------------------------------------------------------

## 7. Smart Pointers

### `std::unique_ptr`

Represents exclusive ownership of a dynamically allocated object.

``` cpp
auto item = std::make_unique<Beverage>(101, "Coffee", 80.0);
```

Key points: - Only one `unique_ptr` owns an object at a time. - Cannot
be copied. - Can be moved. - Automatically destroys its object when
ownership ends.

### `std::move`

Transfers ownership from one `unique_ptr` to another.

``` cpp
std::unique_ptr<MenuItem> item =
    std::make_unique<Beverage>(101, "Coffee", 80.0);

std::unique_ptr<MenuItem> another = std::move(item);
```

After the move, `item` is empty.

### Upcasting with `unique_ptr`

A `unique_ptr<Derived>` can be moved into a compatible
`unique_ptr<Base>`.

``` cpp
std::unique_ptr<Restaurant> restaurant =
    std::make_unique<IndianRestaurant>(/* constructor arguments */);
```

The actual object remains an `IndianRestaurant`. The pointer exposes it
through the `Restaurant` interface.

### `std::shared_ptr`

Allows multiple smart pointers to share ownership of an object.

The object is destroyed when the last owning `shared_ptr` is released.

Use shared ownership only when multiple owners genuinely need to manage
the same object's lifetime.

### `std::weak_ptr`

Observes an object managed by `shared_ptr` without increasing its
reference count. It is useful for avoiding ownership cycles.

------------------------------------------------------------------------

## 8. STL -- Vector and Iterators

### `std::vector`

A dynamic array that manages its elements automatically.

``` cpp
std::vector<int> numbers;
numbers.push_back(10);
numbers.push_back(20);
```

Important properties: - Elements are stored contiguously. - Size changes
dynamically. - Capacity represents allocated storage. - Reallocation may
occur when capacity is insufficient.

### Size vs Capacity

-   `size()` returns the number of elements.
-   `capacity()` returns the number of elements that can currently fit
    without reallocation.

`reserve()` can request capacity in advance.

``` cpp
numbers.reserve(100);
```

The exact growth strategy of a vector is implementation-dependent.

### Iterators

An iterator provides a way to traverse a container.

``` cpp
auto it = numbers.begin();

while (it != numbers.end())
{
    ++it;
}
```

-   `begin()` points to the first element.
-   `end()` represents the position after the last element.
-   `end()` is not a valid element to dereference.

### Finding an Element

``` cpp
auto it = std::find(numbers.begin(), numbers.end(), 20);

if (it != numbers.end())
{
    // Element found
}
```

### Erasing an Element

``` cpp
if (it != numbers.end())
{
    numbers.erase(it);
}
```

Always validate an iterator before dereferencing or erasing it.

### Vector with Raw Pointers vs Smart Pointers

`std::vector<MenuItem*>`: - Stores raw pointer values. - Does not own or
automatically delete the pointed-to objects. - Requires an explicit
ownership and cleanup strategy.

`std::vector<std::unique_ptr<MenuItem>>`: - Owns the pointed-to
objects. - Automatically releases them when removed or when the vector
is destroyed. - Supports polymorphic objects through base-class
pointers.

Vector reallocation moves its stored pointer or smart-pointer elements;
it does not move the separately allocated objects managed by
`unique_ptr`.

------------------------------------------------------------------------

## 9. References and Const Correctness

### Reference

A reference is an alias for an existing object.

``` cpp
int value = 10;
int& ref = value;
```

### Const Reference

``` cpp
const std::string& getRestaurantName() const;
```

This signature has three important parts:

1.  `const std::string&`: Returns a reference without copying and
    prevents modification through that reference.
2.  `&`: Avoids copying the string.
3.  Trailing `const`: Guarantees that the member function does not
    modify the object's observable state.

Returning a reference is safe only while the referenced object remains
alive.

### Const Member Functions

``` cpp
int getRestaurantID() const;
```

A const member function cannot modify ordinary non-mutable data members.

Use const correctness consistently for getters and methods that only
inspect an object.

### Non-Owning References in the Application

The current design uses references for required dependencies: -
`OrderManager` stores a `Menu&`. - `ConsoleUI` stores references to the
menu, order manager, and restaurant collection.

A reference does not transfer ownership. The referenced object must
outlive the object that stores the reference.

------------------------------------------------------------------------

## 10. Function Pointers and Callbacks

### Function Pointer

A function pointer stores the address of a function.

``` cpp
void display()
{
    std::cout << "Hello\\n";
}

void (*funcPtr)() = &display;
funcPtr();
```

Why use function pointers? - Pass behaviour as an argument. - Select a
function dynamically. - Implement callback mechanisms.

### Callback

A callback is a function passed to another function or component so that
it can be invoked later.

A callback is not recursion.

-   Recursion: A function calls itself.
-   Callback: A function is passed to another function and invoked by
    that function.

Modern C++ also provides callable abstractions such as lambdas,
`std::function`, and function objects.

------------------------------------------------------------------------

## 11. Debugging and Common Errors

### Unresolved External Symbol

Usually means the linker cannot find a required function or variable
definition.

Check: - Is the method implemented? - Does the definition match the
declaration? - Is the `.cpp` file included in the project? - Is the
correct constructor defined?

### Declaration and Definition Mismatch

For example, these do not match:

``` cpp
std::string& getAddress() const;
const std::string& getAddress() const;
```

The return type differs, so the declaration and definition are
inconsistent.

### Override Signature Mismatch

If the base declares:

``` cpp
virtual void display() const;
```

The derived class must use a matching signature:

``` cpp
void display() const override;
```

Omitting the trailing `const` creates a different function rather than
an override.

### Iterator Errors

-   Do not dereference `end()`.
-   Do not erase `end()`.
-   Be aware that vector modifications can invalidate iterators.

### Git Repository Location

Git commands operate on the current repository, which Git identifies by
searching the current directory and its parents.

Initialize a repository once in the intended project root. Do not run
`git init` repeatedly in subdirectories.

------------------------------------------------------------------------

## 12. Order Management Concepts

### Composition and Ownership

`Order` owns its `OrderItem` objects through:

``` cpp
std::vector<std::unique_ptr<OrderItem>> items;
```

This expresses a clear lifetime relationship: an order item belongs to
an order and is destroyed when it is removed or when its order is
destroyed.

`OrderManager` owns orders through:

``` cpp
std::vector<std::unique_ptr<Order>> orders;
```

The manager is responsible for the lifetime of the orders it creates.

### `std::make_unique`

Use `std::make_unique` to create an object and immediately place it
under smart-pointer ownership.

``` cpp
auto order = std::make_unique<Order>(orderID);
```

This is preferred to manually calling `new` and then assigning the raw
pointer to a smart pointer.

### Borrowed Pointers

A lookup method can return a pointer to an object owned elsewhere:

``` cpp
Order* getOrder(int orderID);
const Order* getOrder(int orderID) const;
```

The returned pointer is non-owning: - It does not delete the object. -
It can be `nullptr` when no matching order exists. - It must not be used
after the owning order is destroyed. - The caller must not call `delete`
on it.

A raw pointer is not automatically wrong; the important point is to make
ownership and lifetime explicit.

### Const Overloads

A class can provide const and non-const overloads:

``` cpp
Order* getOrder(int orderID);
const Order* getOrder(int orderID) const;
```

The non-const overload permits modification of the returned order. The
const overload provides read-only access when called on a const
`OrderManager`.

### Snapshotting Transaction Data

`OrderItem` stores the menu item's ID, name, and unit price when the
item is added to the order.

This is a value snapshot, not a long-lived pointer back to the menu
item. It protects the order's recorded price from later menu price
changes.

### Quantity and Line Total

An order item stores a quantity and calculates its line total from its
captured unit price:

``` text
line total = captured unit price × quantity
```

The order total is the sum of its order-item line totals.

### Exception Handling at the UI Boundary

The domain layer can report invalid quantity using
`std::invalid_argument`. The UI catches that exception and presents a
user-friendly message.

This keeps the validation rule close to the relevant business operation
while leaving presentation of the error to the UI.

------------------------------------------------------------------------

## 13. Application Structure Concepts

### Composition Root

The application's `main()` function acts as the composition root. It
creates the long-lived objects and connects their dependencies.

For example, it creates `Menu` before `OrderManager`, because
`OrderManager` stores a reference to the menu.

### Separation of Responsibilities

-   `ConsoleUI`: input, output, and interaction flow.
-   `OrderManager`: coordinates order creation and menu-item selection.
-   `Order`: owns order items and calculates the order total.
-   `OrderItem`: stores a selected item's transaction snapshot and
    quantity.
-   `Menu`: owns and provides access to menu items.

The UI should request operations from the business layer rather than
becoming the owner of domain objects.

### Reusing Business Logic in MFC

The future MFC interface should call the same menu and order operations
used by the console interface.

Avoid including MFC headers or using MFC window classes in `Menu`,
`Order`, `OrderItem`, or `OrderManager`. The presentation layer should
adapt user actions to calls into the existing business layer.

------------------------------------------------------------------------

## 14. Learning Notes -- To Be Expanded

Add new topics here as they are introduced:

-   Rule of 3, Rule of 5, and Rule of 0.
-   Copy constructors and copy assignment.
-   Move constructors and move assignment.
-   `std::shared_ptr` ownership cycles.
-   Templates and STL algorithms.
-   Exception handling.
-   SOLID principles.
-   Unit testing with Google Test and Google Mock.
-   CMake and build configuration.
-   Multithreading and synchronization.
-   MFC message maps and event handling.
-   UI-to-business-layer communication.

------------------------------------------------------------------------

## 15. Project Implementation References

Concepts in this notebook are applied in the following project areas:

  -----------------------------------------------------------------------
  Concept                             Project implementation
  ----------------------------------- -----------------------------------
  Abstraction                         `Restaurant`, `MenuItem`

  Inheritance                         `MexicanRestaurant`,
                                      `IndianRestaurant`

  Multiple inheritance                `FusionRestaurant`

  Virtual inheritance                 Shared `Restaurant` base

  Runtime polymorphism                `displayHotelDetails()`,
                                      `displayItem()`

  Composition                         `Menu` owns menu items; `Order`
                                      owns order items

  Smart pointers                      `std::unique_ptr`

  STL                                 `std::vector`

  RAII                                Automatic cleanup of owned menu
                                      items, order items, and orders

  Const correctness                   Getter methods and const lookup
                                      overloads

  Non-owning references               `OrderManager` and `ConsoleUI`
                                      dependencies

  Borrowed pointers                   Order lookup methods

  Exception handling                  Invalid order quantity

  Composition root                    `main.cpp`

  Separation of concerns              `ConsoleUI` and business/domain
                                      classes
  -----------------------------------------------------------------------

**Maintenance rule:** Keep this document focused on reusable C++
concepts. Put project-specific class relationships in `Architecture.md`
and the reasons behind design choices in `DesignDecisions.md`.
