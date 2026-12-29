# GPA Calculator

A small console program in C++ that turns a list of courses into a weighted average, a letter grade and a GPA.

## What it does

- Asks how many courses you are taking.
- For each course it reads the name, the credit hours and the numeric grade (0-100).
- Checks every input: a grade outside 0-100, a credit hour count outside 1-6 or a non-numeric answer is rejected and asked again.
- Prints a table with the letter and the grade points of every course, then the weighted average, the average letter and the GPA.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o gpa
./gpa
```

The program then asks for the courses one by one.

## Grade scale used

| Numeric grade | Letter | Points |
| --- | --- | --- |
| 95 - 100 | A+ | 4.0 |
| 90 - 94.99 | A | 4.0 |
| 85 - 89.99 | A- | 3.7 |
| 80 - 84.99 | B+ | 3.3 |
| 75 - 79.99 | B | 3.0 |
| 70 - 74.99 | B- | 2.7 |
| 65 - 69.99 | C+ | 2.3 |
| 60 - 64.99 | C | 2.0 |
| 50 - 59.99 | D | 1.0 |
| below 50 | F | 0.0 |

The GPA is the credit-weighted average of the points, and the average grade is the credit-weighted average of the numeric grades.

## What I learned

- Splitting a program into small functions (`readInt`, `readDouble`, `letterGrade`, `gradePoints`) makes `main` short and easy to read.
- `getline` plus `stoi` / `stod` with the `used` position is a reliable way to validate numeric input; `cin >>` alone leaves bad input in the buffer and breaks the next read.
- A `struct` with a `vector` of it keeps related data together, and passing it as `const Course &` avoids copying.
- A weighted average is not the same as a plain average: credit hours change the result.

## Interview question

**Why is the average of per-course averages wrong here?**

Because courses carry different credit hours. A 90 in a 3-credit course and a 70 in a 1-credit course average to 80 only if you weight by credits; averaging the two grades gives 80 by coincidence here and the wrong number as soon as the credits differ from this example. The weighted average is sum(grade x credits) / sum(credits).

