# css-processor

A small **C (C11)** command-line program that reads CSS-like input from **stdin**, stores it in memory, and answers queries / performs deletions via a simple command language. Built with **CMake**.

Improved architecture of the processor available at: https://github.com/mi-zuri/C_ini-parser

---

![draft of the system](docs/images/preview.png)

---

## What it does

- Parses CSS sections (selectors + `name:value` attributes).
- Stores sections in a linked list of “master” blocks, each holding up to **8 sections** (`SECTION_ARRAY_SLOTS`).
- In a second phase, reads commands that:
  - count sections / selectors / attributes,
  - fetch a selector or attribute value,
  - delete an attribute or an entire section.

Input is split into two parts using markers:

- `****` — start (or return to) **CSS input** mode
- `????` — start **commands** mode

## Build

Requirements: CMake >= 3.25, a C compiler supporting C11.

```sh
cmake -S . -B build
cmake --build build
```

The produced executable is defined in `CMakeLists.txt` as `AiSD_CSSProcessor`.

## Run

Provide input via stdin:

```sh
./build/AiSD_CSSProcessor < input.txt
```

The program prints answers in the form:

```
<command> == <result>
```

For deletions:

```
<command> == deleted
```

## Input format

### 1) CSS section

A section is accumulated until a closing `}` is seen. Whitespace around key punctuation is normalized.

Examples of accepted shapes:

```css
h1, h2 { color:red; font-size:12px; }
```

There is also a notion of **global attributes** if a buffered section starts with `{` (attributes without selectors).

Notes:
- Duplicate selectors inside the same section are ignored.
- Duplicate attribute names in the same section overwrite the previous value (last one wins).

### 2) Commands

Commands are read line-by-line in commands mode (`????`). Supported patterns (as implemented in `src/controllers.c`) include:

- `?`  
  Count all stored sections.

- `i,S,?`  
  Count selectors in section `i`.

- `i,S,j`  
  Print the `j`-th selector in section `i`.

- `i,A,?`  
  Count attributes in section `i`.

- `i,A,name`  
  Print the value of attribute `name` in section `i`.

- `i,D,*`  
  Delete section `i`.

- `i,D,name`  
  Delete attribute `name` from section `i` (and deletes the whole section if it becomes empty).

- `selector,S,?`  
  Count how many times `selector` occurs across all sections.

- `attrName,A,?`  
  Count how many sections contain an attribute named `attrName`.

- `selector,E,attrName`  
  Find (searching from the newest sections backwards) the value of attribute `attrName` for the given `selector`.

(Here `i` and `j` are positive integers.)

## Project layout

- `src/main.c` – program entry; initializes the main list and calls the controller
- `src/controllers.c/.h` – parsing + command execution logic
- `src/structures.h` – data structures (`Attribute`, `Section`, `Master`)
- `src/list.c/.h` – a minimal doubly-linked list storing opaque `void*` data
