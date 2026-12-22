# C++ LLD Notes & Progress Tracker

---

## Phase 1: Foundations

### C++ OOPs Mechanics for LLD
- [x] **01. Virtual Functions & Runtime Polymorphism** (`01_virtual_and_polymorphism.cpp`)
- [x] **02. Interfaces & Abstract Base Classes** (`02_interfaces_and_abstract_classes.cpp`)
- [x] **03. Composition vs. Inheritance** (`03_composition_vs_inheritance.cpp`)
- [x] **04. Smart Pointers for LLD** (`04_smart_pointers_for_lld.cpp`)

### SOLID Principles
- [x] **05. Single Responsibility Principle (SRP)** (`05_solid_srp.cpp`)
- [x] **06. Open/Closed Principle (OCP)** (`06_solid_ocp.cpp`)
- [x] **07. Liskov Substitution Principle (LSP)** (`07_solid_lsp.cpp`)
- [x] **08. Interface Segregation Principle (ISP)** (`08_solid_isp.cpp`)
- [x] **09. Dependency Inversion Principle (DIP)** (`09_solid_dip.cpp`)

---

## Phase 2: Core Design Patterns
- [x] **10. Strategy Pattern** (`10_pattern_strategy.cpp`)
- [x] **11. Factory Pattern** (`11_pattern_factory.cpp`)
- [x] **12. Singleton Pattern** (`12_pattern_singleton.cpp`)
- [ ] **13. Observer Pattern** (`13_pattern_observer.cpp`)
- [ ] **14. Decorator Pattern** (`14_pattern_decorator.cpp`)

---

## Phase 3: Guided System Builds
- [ ] **15. Parking Lot** (`15_system_parking_lot.cpp`)
- [ ] **16. Rate Limiter** (`16_system_rate_limiter.cpp`)
- [ ] **17. LRU Cache** (`17_system_lru_cache.cpp`)
- [ ] **18. Splitwise** (`18_system_splitwise.cpp`)
- [ ] **19. Elevator System** (`19_system_elevator.cpp`)


---

## Topic 01: Virtual Functions & Runtime Polymorphism

- **Static Binding (default in C++):** Without `virtual`, calling a method via a base-class pointer (`Base*`) checks the **pointer's type at compile time** and calls the base method—even if it points to a derived object.
- **Dynamic Binding / Runtime Polymorphism (`virtual` + `override`):**
  - Mark the base-class method `virtual` so C++ inspects the **actual object at runtime** (via a hidden **vtable** lookup).
  - Always mark derived-class methods with `override` at the **end** of the signature (`void send(const string& msg) override`) so the compiler catches typos or mismatched signatures instead of silently creating a new method.
- **Golden Rule — Virtual Destructor:** Any base class with `virtual` functions **must** declare a virtual destructor:
  ```cpp
  virtual ~Base() = default;
  ```
  Otherwise, `delete basePtr;` skips the derived destructor, leaking resources (undefined behavior).
- **Object Slicing:** Runtime polymorphism **only** works via pointers (`Base*`) or references (`Base&`). Passing or storing a derived object **by value** (`Base obj = derived;` or `vector<Base>`) slices off the derived parts and turns it into a plain `Base`.
- **C++ Hygiene Reminders:**
  - Use modern C++ headers without `.h` (`#include <iostream>`, `<string>`, `<vector>`).
  - `class` members are `private` by default—don't forget `public:` in derived classes.
  - Always use `int main()` with `return 0;`.


---

## Topic 02: Interfaces & Abstract Base Classes

- **Pure Virtual Function (`= 0`):** Declares a contract without an implementation (`virtual void pay(double amount) = 0;`). Every concrete derived class **must** override it.
- **Abstract Class:** Any class with at least one pure virtual function.
  - You **cannot instantiate** it directly (`IPaymentMethod p;` → compile error).
  - You **can** still use pointers (`IPaymentMethod*`) and references (`IPaymentMethod&`) for runtime polymorphism.
  - If a derived class forgets to override *every* pure virtual function, the derived class is **also abstract** and cannot be instantiated.
- **Interface in C++:** C++ has no `interface` keyword. By convention, an interface is an abstract class (often prefixed with `I`, e.g., `IPaymentMethod`) containing **only pure virtual functions**, **no data members**, and a **`virtual` destructor** (`virtual ~IPaymentMethod() = default;`).
- **Interface vs. Abstract Base Class (Interview Rule):**
  - Use an **Interface** when classes only share a **capability / contract** with no common data (e.g., `IPaymentMethod`, `IReportExporter`).
  - Use an **Abstract Base Class** when classes share **common data members or helper methods** *and* have at least one `= 0` method that varies per child (e.g., `Employee` sharing `id`/`name` + `calculateSalary() = 0`).
- **Why It Matters in LLD:** Functions like `checkout(IPaymentMethod& method, double amount)` depend only on the interface—so adding new implementations (`WalletPayment`, `CryptoPayment`) requires **zero changes** to `checkout()`.


---

## Topic 03: Composition vs. Inheritance

- **Inheritance (`is-a`):** `class PetrolEngine : public IEngine` — child extends parent. Fixed at compile time.
- **Composition (`has-a`):** Storing another object or interface pointer as a member variable (`class Car { IEngine* engine; };`) and **delegating** work to it (`engine->start()`).
- **Why Overusing Inheritance Fails:**
  1. **Unwanted methods** inherited by subclasses that don't need them.
  2. **Class explosion** when combining multiple behaviors (e.g., `UPIEmailOrderService`, `CardSMSOrderService`, ...).
  3. **Locked at compile time** — cannot swap behavior at runtime.
- **Golden LLD Rule — "Favor Composition over Inheritance":**
  - Use **Inheritance** to implement an **interface** (`PetrolEngine : public IEngine`) or for a true, permanent `is-a` relationship (`Car : public Vehicle`).
  - Use **Composition** for `has-a` relationships and any behavior that varies or may be swapped at runtime (`Car` has `IEngine*`, `OrderService` has `IPaymentMethod*` + `INotification*`).
- **Quick C++ Pointer Cheat Sheet:**
  - Have an **object** (`ee1`), need a **pointer** (`IEngine*`) → use **`&ee1`** (address-of).
  - Have an **object** (`pe1`) → call methods with **`.`** (`pe1.start()`).
  - Have a **pointer** (`engine`) → call methods with **`->`** (`engine->start()`).


---

## Topic 04: Smart Pointers for LLD

- **Why Smart Pointers (`#include <memory>`):** Raw `new`/`delete` pointers easily cause memory leaks, double-deletes, or dangling pointers. Smart pointers wrap heap pointers and **automatically call `delete`** when they go out of scope. You still call methods using `->`.
- **`unique_ptr<T>` (Exclusive / Sole Ownership):**
  - Create with `make_unique<Derived>(...)` (no `new`/`delete` needed).
  - **Cannot be copied** (`unique_ptr<T> p2 = p1;` → compile error).
  - **Transfer ownership** with `move(p1)` — after moving, `p1` becomes empty (`nullptr`); dereferencing `p1->...` causes a **runtime crash**.
  - Reassigning (`engine = move(eng);`) automatically deletes the old owned object.
- **`shared_ptr<T>` (Shared Ownership / Reference Counting):**
  - Create with `make_shared<Derived>(...)`.
  - **Can be copied** (`s2 = s1;`) — increments the reference count (`s1.use_count()`).
  - When each `shared_ptr` goes out of scope, the count decreases by 1; when it reaches **0**, the object is automatically deleted.
- **LLD Rule of Thumb:**
  - Default to **`unique_ptr`** when **one** class owns the object (`Car` owns its `IEngine`).
  - Use **`shared_ptr`** when **multiple** classes share the same object (`User` shared by `Group` and `Expense`).
- **Don't Forget:** Even with smart pointers, base interfaces (`IEngine`) **still need `virtual ~IEngine() = default;`** so the derived destructor runs when the smart pointer deletes the object!


---

## Topic 05: Single Responsibility Principle (SRP)

- **Definition:** *A class should have **only one reason to change**.*
- **Common Misconception:** SRP does **not** mean "only one method per class." It means all methods/data in a class should serve **one cohesive job**.
- **Bad vs. Good Example:**
  - **Bad:** A single `Invoice` class that calculates totals, prints receipts, *and* saves to SQL (3 unrelated reasons to change).
  - **Good:** Split into `Invoice` (data & billing math), `InvoicePrinter` (formatting/printing), and `InvoiceRepository` (database persistence).
- **Why It Matters:** Changing how receipts are printed or where data is stored never risks breaking billing math.
- **C++ Tip (`const` Methods):** When passing `const Invoice& inv`, C++ only allows calling methods marked `const` at the end (e.g., `double getTotal() const`), which guarantees the method won't modify the object.


---

## Topic 06: Open/Closed Principle (OCP)

- **Definition:** *Classes should be **open for extension**, but **closed for modification**.*
- **Plain English:** Add new behavior by creating **new classes**, not by editing existing tested classes with more `if / else if` branches.
- **Bad vs. Good Example:**
  - **Bad:** `DiscountCalculator` with `if (type == "REGULAR") ... else if (type == "VIP") ...` — adding `"STUDENT"` forces editing `DiscountCalculator`.
  - **Good:** `IDiscount` interface (`virtual double calculate(double amount) const = 0;`) + separate classes (`RegularDiscount`, `VIPDiscount`, `StudentDiscount`) + `PriceCalculator::getFinalPrice(double amount, const IDiscount& discount)`. Adding a new discount requires **zero edits** to `PriceCalculator`.
- **C++ Call-Site Reminder:**
  - Parameter is a **pointer** (`IDiscount*`) → pass `&r1`.
  - Parameter is a **reference** (`const IDiscount&`) → pass `r1` directly (never repeat the type at the call site).
  - Overriding a `const` virtual method uses `const override` at the end.


---

## Topic 07: Liskov Substitution Principle (LSP)

- **Definition:** *Anywhere code expects a **Base** class, you must be able to substitute **any Derived (child)** class without breaking behavior or causing unexpected errors.*
- **How to Spot an LSP Violation:** If a child class has to throw an exception (`"Not supported!"`), crash, or leave an inherited method empty/broken, the inheritance hierarchy violates LSP.
- **Classic Examples:**
  - **Bad:** `Bird` has `fly()`, and `Penguin : public Bird` throws an error inside `fly()`.
  - **Good:** `Bird` (`eat()`) → `FlyingBird : public Bird` (`fly()`). `Sparrow : public FlyingBird`, `Penguin : public Bird`. Now `makeBirdFly(FlyingBird& b)` catches invalid substitutions at **compile time**!
  - **Interview Classic:** `BankAccount` (`deposit()`, `withdraw()`) broken by `FixedDepositAccount` → split into `Account` (`deposit()`) and `WithdrawableAccount : public Account` (`withdraw()`).


---

## Topic 08: Interface Segregation Principle (ISP)

- **Definition:** *No class should be forced to implement methods it does **not** use.*
- **Plain English:** Many small, focused interfaces are better than one giant ("fat") interface.
- **How ISP & LSP Connect:** Fat interfaces often *cause* LSP violations because classes are forced to write dummy or error-throwing methods for unsupported features.
- **Bad vs. Good Example:**
  - **Bad:** One fat `IMachine` (`print()`, `scan()`, `fax()`) forces `SimplePrinter` to implement `scan()` and `fax()` with errors.
  - **Good:** Split into `IPrinter`, `IScanner`, `IFax`. `SimplePrinter` inherits only `IPrinter`; `AllInOnePrinter` inherits all three (`class AllInOnePrinter : public IPrinter, public IScanner, public IFax`).
- **C++ Note:** Multiple inheritance of **pure interfaces** (no data members) is completely safe, clean, and standard in C++ LLD.


---

## Topic 09: Dependency Inversion Principle (DIP)

- **Definition:** *High-level modules (business logic) should **not** depend directly on low-level concrete classes (implementation details). **Both** should depend on an **interface (abstraction)**.*
- **Why "Inversion"?** Instead of `OrderService --> MySQLDatabase`, both point to `IDatabase`: `OrderService --> IDatabase <-- MySQLDatabase`.
- **Dependency Injection (DI):** Passing the `IDatabase` dependency into `OrderService`'s constructor (`OrderService(unique_ptr<IDatabase> database)`) instead of creating `MySQLDatabase` inside `OrderService`. Makes swapping implementations or plugging in a `FakeDatabase` for unit tests effortless.

### Quick SOLID Cheat Sheet (Phase 1 Summary)
- **S (SRP):** One class = one responsibility / one reason to change.
- **O (OCP):** Open for extension (new classes), closed for modification (don't edit tested `if/else` chains).
- **L (LSP):** Any child class must safely substitute for its parent without throwing errors or breaking behavior.
- **I (ISP):** Prefer many small, focused interfaces over one fat interface.
- **D (DIP):** High-level logic and low-level details both depend on interfaces (wired via Dependency Injection).


---

## Topic 10: Strategy Pattern

- **Intent:** Define a family of interchangeable **algorithms (behaviors)**, put each in its own class behind one **interface**, and let a **Context** class swap between them at runtime.
- **The 3 Roles:**
  1. **Strategy Interface** (`IBillingStrategy`) — declares the algorithm contract (`virtual double calculateBill(int hours) const = 0;`).
  2. **Concrete Strategies** (`HourlyStrategy`, `WeeklyStrategy`, `VIPStrategy`) — each implements one algorithm.
  3. **Context** (`BillingService`) — composes `unique_ptr<IBillingStrategy>`, lets callers swap it via `setStrategy(...)`, and delegates work to `strategy->calculateBill(...)`.
- **When to Use in Interviews:** Whenever a system has multiple ways to perform the same action that may grow or switch at runtime (e.g., Parking Lot pricing, Splitwise split types, Google Maps routing, Payment methods).
- **SOLID Synergy:** Directly applies **OCP** (add new strategies without editing `BillingService`) + **DIP** (`BillingService` depends only on `IBillingStrategy`).


---

## Topic 11: Factory Pattern

- **Intent:** Centralize object creation inside one dedicated **Factory** class/method that returns a **base interface pointer** (`unique_ptr<INotification>`), hiding concrete class instantiation from callers.
- **Why It Matters:**
  - Eliminates duplicated `if / else if` creation blocks scattered across services.
  - Adding a new concrete type (e.g., `WhatsAppNotification`) only touches the new class and the Factory.
- **Key C++ Mechanics Used:**
  - **`static` method:** Belongs to the class itself (`NotificationFactory::create("Email")`), so you don't need to instantiate the factory.
  - **`auto`:** Automatically deduces the return type (`unique_ptr<INotification>`).
  - **Always check `if (ptr != nullptr)`** before calling methods on a factory-returned pointer (calling a method on `nullptr` crashes at runtime!).
- **Interview Pro Tip:** Prefer `enum class NotificationType { EMAIL, SMS, PUSH };` over raw strings so typos like `"EMail"` become compile-time errors instead of silent `nullptr` bugs.


---

## Topic 12: Singleton Pattern

- **Intent:** Guarantee that a class has **only one instance** across the entire application and provide **one global access point** (`ClassName::getInstance()`).
- **The 3 Essential Ingredients (Meyers' Singleton in Modern C++):**
  1. **`private` Constructor:** Blocks external code from creating objects directly (`Logger l1;` → compile error).
  2. **Delete Copy Operations (`= delete`):** Ban the compiler-generated copy constructor and copy assignment operator so forgetting `&` (`Logger l2 = Logger::getInstance();`) fails at compile time instead of cloning a second instance:
     ```cpp
     Logger(const Logger&) = delete;
     Logger& operator=(const Logger&) = delete;
     ```
  3. **`static` Accessor with Local `static` Instance:**
     ```cpp
     static Logger& getInstance() {
         static Logger instance; // Lazy, thread-safe since C++11, auto-destroyed
         return instance;
     }
     ```
- **Why Meyers' Singleton Is Preferred in C++17/20:** Lazy-initialized on first call, automatically **thread-safe** since C++11, and needs no manual `new`/`delete`.
- **When to Use (and Interview Warning):**
  - Good fit for truly unique app-wide resources: **Logger**, **AppConfig**, **DB/Thread Connection Pool**.
  - **Downside:** Introduces hidden global state and hurts unit testability (tightly couples callers instead of using Dependency Injection). Use sparingly!
