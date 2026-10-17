# Project 50 — Personal Learning Journal

**Project:** Open Source Issue Triage & Developer Assignment Tool  
**Language:** C++17  
**Purpose:** Record what I built, what I learned, mistakes I made, and questions to revise. Days are development sessions, not necessarily consecutive dates.

---

## Day 1 — GitHub Setup and Menu-Driven CLI

### What I built
- Created a GitHub repository, connected it to VS Code, and organized the project folders.
- Implemented a CLI menu using `cout`, `cin`, `switch`, and `do-while`.
- Tested numeric choices and exit behavior; committed and pushed the initial work.

### What I learned
**Git versus GitHub:** Git tracks local changes through commits; GitHub hosts the remote repository. `origin` is the nickname for the remote and `main` is the branch. `git add .` stages files, `git commit -m "..."` records a local snapshot, and `git push origin main` uploads commits.

**Why the folders exist:** `src/` holds `.cpp` implementations; `include/` holds shared `.h` declarations; `data/` holds input datasets; `tests/` checks correctness; `benchmarks/` measures speed or memory; `docs/` holds explanations; `README.md` introduces the project; `.gitignore` excludes local/build files; `CMakeLists.txt` will eventually describe how to build the application.

**Git does not track empty folders:** We can put a `.gitkeep` placeholder in folders that would otherwise be empty. LF/CRLF warnings concern line endings, not algorithm correctness.

**CLI flow:** A `do-while` runs at least once, repeating until the user enters `0`. A `switch` selects a menu action; `break` prevents fall-through. These work similarly in C and Java.

**First bug:** Entering letters into `cin >> x` causes extraction failure. A failed read must be detected before using `x`; it does not safely mean the user chose `0`.

### Revision questions
1. What is the difference between a commit and a push?
2. Why does Git not show an empty directory?
3. Why use `do-while` for an interactive menu?
4. What happens when `cin` cannot parse an integer?

**Milestone:** Repository connected and initial menu working.

---

## Day 2 — First C++ Class and Multiple Source Files

### What I built
- Declared an `issue` class with `id`, `title`, `priority`, and `status`.
- Implemented a constructor and `displayIssue()`.
- Created an object in `main.cpp`, displayed it, and compiled the program across multiple `.cpp` files.

### What I learned
**OOP does not require `.h` files.** A whole class can be written in one `.cpp`. For a larger project, we separate the *declaration* (`include/issue.h`: what the class contains and offers) from *definitions* (`src/issue.cpp`: how methods work). `main.cpp` uses the class. This is different from the common Java style of putting class and method bodies together in one `.java` file.

**Encapsulation:** `private` attributes cannot be accessed directly from unrelated outside code; `public` methods provide an interface. **Public does not mean unchangeable**: it means callers can invoke the method. A public method can modify private data if its implementation allows it. The programmer can edit the method's source code regardless of its access modifier.

**Constructor and `this->`:** When a constructor parameter has the same name as a field, `id = id` assigns the parameter to itself. `this->id = id` assigns the parameter to the current object's member, much like Java's `this.id = id`. In C++, `this` is a pointer to the current object.

**Scope resolution `::`:** `void issue::displayIssue()` defines a member function belonging to class `issue` outside the class body. By contrast, `myIssue.displayIssue()` *calls* it on an object.

**Printing values:** Use `cout << "Issue ID: " << id;`. Writing `"Issue ID: " + id` is **not** Python-style concatenation; with a string literal and integer, it can mean pointer arithmetic.

**Compiler versus linker:** Including the header lets the compiler recognize the class. But the linker needs the compiled definitions from `issue.cpp`. Compiling only `main.cpp` produced `undefined reference` errors. From the repository root, the working command was:

```powershell
g++ -std=c++17 src/main.cpp src/issue.cpp -o triage.exe
```

VS Code's single-file Runner button was not compiling both files. A project-specific build task and launch configuration were used instead.

### Revision questions
1. Why can OOP work without headers, but why are headers useful here?
2. Why is `id = id` wrong in our constructor?
3. What is the difference between `issue::displayIssue()` and `i.displayIssue()`?
4. Why did linking fail when only `main.cpp` was compiled?

**Milestone:** First working C++ OOP class, split across files.

---

## Day 3 — Vectors, Getters, Input, and Validation

### What I built
- Stored multiple `issue` objects in `vector<issue>`.
- Accepted user-entered ID, title, priority, and resolved/unresolved status.
- Displayed all issues, rejected duplicate IDs and priorities outside 1–3.
- Added basic invalid-input recovery and a `getID()` getter.
- Discovered that mixed numeric input like `191s` is still accepted partially.

### What I learned
**Vectors:** `std::vector<T>` is a dynamically sized sequence of elements of type `T`, similar to Java's `ArrayList<T>` or a Python list (but with a specified element type). `push_back()` appends an element; `size()` counts elements; `empty()` checks whether none exist; `issues[i]` accesses an element at zero-based index `i`. A vector is **not unrestricted**: it has memory limits and invalid indices are errors. It stores elements contiguously and may reallocate as it grows.

```cpp
std::vector<issue> issues;
issues.push_back(newIssue);
```

We declared the vector **outside the menu's `do-while` loop** so it survives between selections. Later, `IssueManager` should own the collection rather than `main()`.

**Private attributes and getters:** Since `id` is private, we added a public `getID()` method to read it without exposing the field. This supports duplicate-ID checking. A getter does **not** itself allow changing the field.

**Trailing `const`:** `int getID() const;` says that this method does not modify the object's ordinary data members. The `const` must appear in both the header declaration and `.cpp` definition. Java has no exact equivalent to a C++ const member function. This differs from declaring a variable `const`.

**`#pragma once`:** Placed at the start of `issue.h`, it prevents the header from being processed more than once in a translation unit. It avoids repeated declarations; traditional include guards are the standard portable alternative.

**Reading titles with spaces:** `cin >> title` reads one whitespace-delimited word. `getline(cin >> ws, title)` reads the rest of the line, while `ws` consumes leading whitespace (including the newline left by earlier input). Note that this also skips leading blank lines/spaces.

**Input failure handling:**

```cpp
if (cin.fail()) {
    cin.clear();
    cin.ignore(1000, '\n');
    // Explain invalid input and retry/return.
}
```

- `fail()` detects a failed formatted extraction.
- `clear()` resets stream error flags.
- `ignore(1000, '\n')` discards characters through the next newline (or up to 1000).

**Remaining bug — `191s`:** `cin >> id` can successfully read the prefix `191`, leaving `s` behind. Therefore `cin.fail()` is false even though the entire entry was invalid. `getline` then picks up `s` as the title. **Future fix:** read the whole line as text and validate/convert the complete value, rejecting trailing characters. Also handle EOF and empty titles.

**Duplicate detection:** Loop through existing issues and compare `getID()` with the proposed ID. This is **linear search** with worst-case time complexity `O(n)`. Later we can compare it against binary search on sorted IDs.

**Priority and status:** Priority accepts 1 (Low), 2 (Medium), or 3 (High). A Y/N status input is converted to lowercase with `tolower` and mapped to `Resolved` or `Unresolved`.

**`size_t` and loops:** `issues.size()` returns an unsigned size type. Comparing it with an `int` loop index can cause a compiler warning. Use `size_t` or a range-based loop where appropriate.

**`continue` inside `switch`:** In our code, the `switch` sits inside a `do-while`. `continue` restarts the **outer loop**; it does not retry the current input field. Field-level retry loops would make the program more user-friendly.

### Still pending
- Reject mixed input such as `191s` and `2abc` by validating the whole line.
- Handle empty titles and EOF reliably.
- Improve field-level retries rather than restarting the entire menu.
- Display a message when there are no issues.
- Align menu labels with current actions (Add Issue / View Issues).
- Eventually move the vector and issue-management methods into `IssueManager`.

### Revision questions
1. How is `vector<issue>` different from one `issue` object?
2. Why keep the vector outside the menu loop?
3. Why do we use a getter for a private ID?
4. What does trailing `const` guarantee?
5. What does `#pragma once` prevent?
6. Why is `getline` useful for issue titles?
7. Why does `cin.fail()` miss `191s`?
8. What is the complexity of checking for a duplicate ID by scanning all issues?

**Milestone:** Multiple issues entered, stored and displayed; basic validation working. Full-line validation still pending.

---

## Day 4 — My Entry Template
