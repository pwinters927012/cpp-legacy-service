# What you've covered, by release

We tag each release of the service by assignment (`a1`, `a2`, ...). New code in `src/core/` and the handler bodies in `src/api/` only use C++ from the chapters you've covered by that assignment. When you fix a ticket, stick to the same chapters. If a fix seems to need something from a later chapter, ask before you use it.

Infrastructure code (`src/interfaces/`, `src/fakes/`, `src/scenario/`, `src/main.cpp`, the server wiring and `tests/test_runner.h`) can use anything from the whole course. You don't need to understand all of it.

## Releases

| Tag | Release | What you can use |
|---|---|---|
| a1 | 1.0.0 | CS140 review (classes, `.h` and `.cpp` files, `Class::` definitions, const member functions, operator overloading, constructor initializer lists) and Chapter 1 Streams |
| a2 | 1.0.1 | Same as a1. The service code didn't change |

We add a row here with each new release.

In Assignment 1 you get the service running on your computer and write the first parts of a design doc. In Assignment 2 you look into a ticket from another team. You don't change any code in either one, but the table above tells you what the code you're reading uses.

## What that means in code for a1 and a2

You can use:

- Classes with private data, constructors, getters and setters, and const member functions
- `std::string`, `std::vector`, `if`, loops, functions, references
- `cin`, `cout`, `ifstream`, `ofstream`, `istringstream`, `ostringstream`, `getline`, and stream formatting like `setw` and `setprecision`
- Overloading `<<` and `>>`

Not yet:

- Exceptions (`try`, `throw`, `catch`): Chapter 2. Until then, functions report problems by returning a `Result`.
- Pointers, `new` and `delete`: Chapter 3
- Smart pointers: Chapter 4
- Recursion: Chapter 7
- Inheritance in our own classes: Chapter 9
- Templates: Chapter 10
- Lambdas, and STL algorithms beyond what the book shows: not in this course

## Chapters 1 to 10

| Chapter | Topic |
|---|---|
| 1 | Streams |
| 2 | Exceptions |
| 3 | Memory and Pointers |
| 4 | The Big 3 |
| 5 | Linked Lists |
| 6 | Stacks and Queues |
| 7 | Recursion |
| 8 | Binary Trees |
| 9 | Inheritance |
| 10 | Templates |

### Chapter 1: Streams

1.1 Output and input streams, 1.2 Output formatting, 1.3 Input string stream, 1.4 Output string stream, 1.5 File input, 1.6 Parsing and validating input files, 1.7 CSV file input, 1.8 File output, 1.9 Saving and retrieving program data, 1.10 Overloading stream operators
