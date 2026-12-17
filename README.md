# Low-Level Design (LLD) in C++

Hands-on Low-Level Design practice in modern **C++17/20**, structured progressively from OOP mechanics and SOLID principles to core Design Patterns and classic SDE-1 machine-coding systems.

Detailed theory notes and takeaways for every topic are maintained in [notes.md](notes.md).

## Roadmap & Progress

### Phase 1: Foundations
- **C++ OOPs Mechanics**
  - [x] `01_virtual_and_polymorphism.cpp` — Virtual functions, `override`, virtual destructors, object slicing
  - [x] `02_interfaces_and_abstract_classes.cpp` — Pure virtual functions (`= 0`), interfaces vs. abstract base classes
  - [x] `03_composition_vs_inheritance.cpp` — Favoring composition (`has-a`) over inheritance (`is-a`)
  - [x] `04_smart_pointers_for_lld.cpp` — `unique_ptr`, `shared_ptr`, ownership semantics
- **SOLID Principles**
  - [x] `05_solid_srp.cpp` — Single Responsibility Principle
  - [x] `06_solid_ocp.cpp` — Open/Closed Principle
  - [x] `07_solid_lsp.cpp` — Liskov Substitution Principle
  - [x] `08_solid_isp.cpp` — Interface Segregation Principle
  - [ ] `09_solid_dip.cpp` — Dependency Inversion Principle

### Phase 2: Core Design Patterns
- [ ] `10_pattern_strategy.cpp` — Strategy Pattern
- [ ] `11_pattern_factory.cpp` — Factory Pattern
- [ ] `12_pattern_singleton.cpp` — Singleton Pattern
- [ ] `13_pattern_observer.cpp` — Observer Pattern
- [ ] `14_pattern_decorator.cpp` — Decorator Pattern

### Phase 3: Guided System Builds
- [ ] `15_system_parking_lot.cpp` — Parking Lot
- [ ] `16_system_rate_limiter.cpp` — Rate Limiter
- [ ] `17_system_lru_cache.cpp` — LRU Cache
- [ ] `18_system_splitwise.cpp` — Splitwise
- [ ] `19_system_elevator.cpp` — Elevator System

## Compiling & Running

```bash
g++ -std=c++17 01_virtual_and_polymorphism.cpp -o app && ./app
```
