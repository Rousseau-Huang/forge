# Learning CLI Argument Parsing and Validation

**Project:** Forge  
**Milestone:** 0.4 — CLI Argument Validation  
**Author's Perspective:** Engineering Learning Journal  
**Status:** Implemented and tested

---

## 1. Background

When I started developing Forge, my initial CLI implementation could only inspect the first user-provided argument (`argv[1]`).

For example:

```bash
forge --version
forge --help
```

This worked for simple cases, but I soon realized that a CLI application needs to handle multiple arguments.

For example:

```bash
forge --version --help
```

My initial implementation did not properly handle this situation because it only inspected `argv[1]`.

Therefore, I decided to improve the argument-processing logic before introducing more commands.

## 2. Understanding `argc` and `argv`

I started by reviewing the two parameters received by `main()`:

```cpp
int main(int argc, char* argv[])
```

I understood that:

- `argc` represents the number of command-line arguments.
- `argv` is an array of C-style strings.
- `argv[0]` represents the program name or executable path.
- User-provided arguments start from `argv[1]`.

For example:

```bash
forge --version --help
```

The arguments are organized as follows:

| Index | Value |
|---|---|
| `argv[0]` | `forge` |
| `argv[1]` | `--version` |
| `argv[2]` | `--help` |

I then needed to understand how to iterate through all user-provided arguments.

## 3. Implementing Argument Iteration

My first attempt was deliberately simple:

```cpp
for (int i = 1; i < argc; i++) {
    std::cout << argv[i] << std::endl;
}
```

I used `i = 1` to skip the executable name.

I also used `i < argc` because array indices start from zero, meaning the last valid index is `argc - 1`.

After testing:

```bash
forge --version --help
forge hello world test
```

I confirmed that the program could iterate through all user-provided arguments in their original order.

This was my first step toward supporting multiple CLI arguments.

## 4. Recognizing Supported Options

After implementing iteration, I wanted Forge to recognize its supported options regardless of their positions.

I already knew how to use `std::strcmp()` from my previous implementation.

I extended that knowledge to the argument iteration loop.

The two initial options were:

- `--version`
- `--help`

I used two flags to record whether these options had appeared:

```cpp
int VERSION_FLAG = 0;
int HELP_FLAG = 0;
```

During iteration, I updated the corresponding flag whenever I encountered a supported option.

This allowed me to recognize options at different positions instead of checking only `argv[1]`.

## 5. Detecting Conflicting Options

After implementing option recognition, I needed to handle a situation where users provided both `--version` and `--help`.

For example:

```bash
forge --version --help
forge --help --version
```

My initial approach was to inspect the two flags after the argument iteration loop.

If both flags were set, Forge reported a conflict.

I eventually understood that this implementation follows a two-phase validation approach:

**Phase 1: Argument Recognition**

Iterate through the arguments and record which options have been provided.

**Phase 2: Combination Validation**

After iteration, inspect the flag states and determine whether the combination is valid.

I also considered another possible approach.

Instead of maintaining two independent flags, I could use a state variable:

- `0`: No option recognized.
- `1`: One option recognized.
- `2`: A conflicting option has appeared.

This reminded me of the Deterministic Finite Automaton (DFA) concept I had previously encountered when studying lexical analysis.

I realized that CLI argument validation could also be modeled using state transitions.

However, I decided not to implement a DFA at this stage. My current flag-based implementation was sufficient for the requirements.

## 6. Rejecting Unknown Arguments

The next problem was unknown arguments.

For example:

```bash
forge --unknown
```

I did not want Forge to silently ignore unsupported input.

I added an `else` branch to reject unknown arguments:

```cpp
else {
    std::cerr << "Error: unknown commands." << std::endl;
    return 1;
}
```

Initially, I used `break`, but then I realized that `break` only terminates the current loop.

What I actually needed was to terminate the entire `run_cli()` function.

I replaced it with `return 1`.

This also helped me understand the difference between loop control and function control:

| Statement | Meaning |
|---|---|
| `break` | Exit the current loop |
| `return 0` | Exit the current function with success |
| `return 1` | Exit the current function with an error |

Since `main()` directly returns the result of `run_cli()`, the exit status is propagated to the operating system.

I verified this behavior using:

```bash
forge --version --unknown
echo $?
```

The program reported the unknown argument and terminated without executing the version output.

## 7. Handling Repeated Options

I also tested repeated options:

```bash
forge --version --version
forge --help --help
```

Both commands worked.

This happened because I assigned `1` to each flag rather than incrementing it.

Therefore, encountering the same option multiple times did not change the final flag state.

I decided to keep this behavior for the current implementation because repeating an informational option does not introduce a different meaning.

However, I have not established this as a general rule for every future Forge command.

## 8. Separating Argument Recognition from Command Execution

After the validation logic worked, I replaced the temporary debugging output with actual command behavior.

For example:

```bash
forge --version
```

Now displays:

```text
forge version: v0.0.1
```

And:

```bash
forge --help
```

Displays the usage information.

This helped me recognize an important distinction:

**Recognizing an argument and executing a command are two different responsibilities.**

The current implementation first identifies and validates the arguments, then executes the corresponding behavior.

I believe this separation will become increasingly important as Forge gains more commands.

## 9. Testing Results

I tested the following commands:

| Command | Observed behavior | Result |
|---|---|---|
| `forge` | Displays application description | Passed |
| `forge --version` | Displays version information | Passed |
| `forge --help` | Displays usage information | Passed |
| `forge --unknown` | Rejects unknown argument | Passed |
| `forge --version --unknown` | Terminates with an error | Passed |
| `forge --version --help` | Detects conflicting options | Passed |
| `forge --help --version` | Detects conflicting options | Passed |
| `forge --version --version` | Displays version information | Passed |
| `forge --help --help` | Displays help information | Passed |

All the listed cases were tested against the current implementation.

## 10. What I Want to Explore Next

While working on argument validation, I realized that not every argument is an option.

Consider the following command:

```bash
forge launch ubuntu --name dev
```

I started thinking about the different roles of these arguments:

- `launch` might represent a command.
- `ubuntu` might represent a positional argument.
- `--name` might represent an option.
- `dev` might represent the option's value.

This raises a new question:

How should Forge distinguish commands, positional arguments, options, and option values?

I have not implemented positional argument parsing yet.

This will be the next area I explore.

---

## Conclusion

This milestone helped me move from handling a single command-line argument to implementing basic argument iteration, recognition, and validation.

More importantly, I began thinking about CLI design beyond individual C++ statements.

I explored control flow, flag-based validation, state-machine concepts, and the separation between argument recognition and command execution.

I will continue evolving Forge incrementally, implementing and testing each capability before introducing additional abstractions.