# Highway Path Planner

Final project for the Algorithms and Principles of Computer Science course at Politecnico di Milano. The project implements a planner that manages highway service stations and their electric car fleets and finds routes with the fewest stops, developed in C. The repository contains the source code, the automated tests and the project requirements.

---

## Overview

The goal of this project was to implement, with attention to time and memory efficiency, a program that manages the service stations along a highway, each with a fleet of electric cars of different autonomy. The program reads commands from standard input to add or remove stations and cars, and plans the route between two stations with the fewest stops.

The implementation processes the largest test input (49 MB) in less than one second and is validated by an automated suite of 111 tests that compares its outputs with the expected ones.

---

## Project Structure

- `HighwayPlanner/`: Contains the source code and the tests.
  - `src/HighwayPlanner.c`: The C implementation of the planner.
  - `test/`: Contains the test inputs (`open_N.txt`) and expected outputs (`open_N.output.txt`).
    - `run_tests.sh`: Runs all the tests and checks the outputs.
    - `test_multiple_open.py`: Runs all the tests with a timeout and reports failures, crashes and timeouts.
- `Deliverables/`: Contains the project requirements.

---

## How to Run

1. Compile the program into the test folder: `gcc -O2 -o HighwayPlanner/test/main HighwayPlanner/src/HighwayPlanner.c`.
2. Move into the test folder: `cd HighwayPlanner/test`.
3. Run the test suite: `./run_tests.sh`.

To also check the running time, copy the executable to `API23` and run `python3 test_multiple_open.py` (requires `psutil`).

---

## Documentation

- [Project requirements](Deliverables/Requirements.pdf)

---

## Technologies

- C
- Python
- Bash

---

## License

This project is released under the [MIT License](LICENSE).

---

## Notes

This project was developed as part of the Algorithms and Principles of Computer Science course at Politecnico di Milano. The code and tests are provided for educational purposes.

---

## Acknowledgements

The project specifications were provided by the course instructors.  
The timing script `test_multiple_open.py` was written by Luca Varisco.
