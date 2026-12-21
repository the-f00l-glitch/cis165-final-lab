# CIS 165 Final Lab: Read, Sort, and Write Records

- **Course Section:** CIS-165-B030
## Initial Plan

- **Inputs / Starting Data:** Read up to `MAX_STUDENTS` records (`name`, `id`, `gpa`) from `student.txt` in the current working directory.
- **Variables & Constants:** Named `ALL_CAPS` constants (`MAX_STUDENTS`, `NAME_WIDTH`, `ID_WIDTH`, `GPA_WIDTH`, `GPA_PRECISION`, `AVG_PRECISION`), parallel arrays (`names`, `ids`, `gpas`), `recordCount`, insertion-sort temporaries (`currentName`, `currentId`, `currentGpa`), `gpaSum`, and `averageGpa`.
- **Calculations & Comparisons:** Compare adjacent names with `>` in an insertion sort loop and shift `names`, `ids`, and `gpas` together by index; accumulate `gpaSum` in a loop and store `averageGpa` in a variable before writing or printing.
- **Checks:** Verify `inputFile.is_open()`, confirm `recordCount > 0`, and verify `outputFile.is_open()` before reporting a successful sort.
- **Expected Output:** Write aligned columns and the average GPA to `sorted_student.txt`, then print a summary to `cout`.

## Column Widths (`iomanip` / `setw`)

- `NAME_WIDTH = 14` (`std::left`)
- `ID_WIDTH = 10` (`std::left`)
- `GPA_WIDTH = 8` (`std::left`, `std::fixed`, `std::setprecision(1)` for student rows)
- Summary line: `Average GPA` formatted with `std::fixed` and `std::setprecision(2)`

## Compile and Run Instructions

### Command Line (`g++` / C++17)

```bash
g++ -std=c++17 -Wall -Wextra sort_students.cpp -o sort_students
./sort_students
```

On Windows PowerShell or Command Prompt (with `student.txt` in the working directory):

```powershell
g++ -std=c++17 -Wall -Wextra sort_students.cpp -o sort_students.exe
.\sort_students.exe
```

### OnlineGDB

1. Open `sort_students.cpp` and add `student.txt` using the additional-file feature.
2. Select **C++17** as the language.
3. Click **Run**, then download the final source, input, and generated output files for GitHub.

## Test Records

Fill in **Actual Output** and **Match?** only after executing the compiled binary for each test.

| Program and test | Test / Data | Expected Result | Actual Output | Match? |
| :--- | :--- | :--- | :--- | :--- |
| **sort_students.cpp** (assigned five records)| Assigned five records (`Alex 1023 3.8`, `Maria 1044 3.2`, `John 1001 3.9`, `Zoe 1066 2.7`, `Brian 1033 3.6`) | `Alex 1023 3.8`, `Brian 1033 3.6`, `John 1001 3.9`, `Maria 1044 3.2`, `Zoe 1066 2.7` | `Alex, Brian, John, Maria, Zoe; average 3.44  ` | `[Yes]` |
| **sort_students.cpp** (already sorted order) | Assigned records already in sorted order | `Alex 1023 3.8`, `Brian 1033 3.6`, `John 1001 3.9`, `Maria 1044 3.2`, `Zoe 1066 2.7` | `Same order and values; average 3.44  ` | `[Yes]` |
| **sort_students.cpp** (reverse name order) | Assigned records in reverse name order | `Alex 1023 3.8`, `Brian 1033 3.6`, `John 1001 3.9`, `Maria 1044 3.2`, `Zoe 1066 2.7` | `Same order and values; average 3.44  ` | `[Yes]` |
| **sort_students.cpp** (five fictional records) | Custom five fictional records (`Nora 2010 3.5`, `Liam 2045 3.1`, `Maya 2004 4.0`, `Owen 2088 2.9`, `Tara 2051 3.7`) | `Liam 2045 3.1`, `Maya 2004 4.0`, `Nora 2010 3.5`, `Owen 2088 2.9`, `Tara 2051 3.7` | `Liam, Maya, Nora, Owen, Tara; average 3.44  ` | `[Yes]` |
| **sort_students.cpp** (missing `student.txt`) | Temporarily missing or renamed `student.txt` | Clear error message on `stderr`, non-zero exit code, no success claim | `Error: Could not open input file 'student.txt' no success message` | `[Yes]` |
| **sort_students.cpp** (final restored run)| assigned `student.txt` | `sorted_student.txt` matches assigned records and aligned columns | `Assigned records, aligned columns; average 3.44;  ` | `[Yes]` |

- **Temporary Test Changes Restored:** Reverted sorted, reverse-ordered, custom, and renamed `student.txt` test states back to the assigned five-record `student.txt`, then recompiled and regenerated `sorted_student.txt` before the final commit.

## Code Explanation

- **Reading fields and keeping records together:** A `while` loop reads `names[recordCount]`, `ids[recordCount]`, and `gpas[recordCount]` with `operator>>`. Parallel arrays keep each record aligned at the same index, and every shift/insertion updates all three arrays together.
- **Sorting algorithm and one-pass trace:** Insertion sort. On `i = 1`, `Maria` (`1044`, `3.2`) is compared with `Alex` (`1023`, `3.8`). Because `"Maria" > "Alex"` is false, no shift happens; on `i = 2`, `John` (`1001`, `3.9`) shifts `Maria` right and inserts at index `1`.
- **Sorted and reverse-ordered inputs:** The guard `j >= 0 && names[j] > currentName` exits immediately on already-sorted input (no shifts needed), while on reverse-ordered input it shifts every preceding record right until `currentName` reaches its ascending position.
- **Streams, `setw`, working directory, file checks, and average GPA:** `std::ifstream` and `std::ofstream` open files relative to the working directory; `.is_open()` guards prevent silent failures or false success output; `std::setw` keeps columns aligned. Optional average GPA calculation: `(3.8 + 3.6 + 3.9 + 3.2 + 2.7) / 5 = 17.2 / 5 = 3.44`.
