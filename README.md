# pass-gen

A fast, lightweight CLI password generator written in modern C++20/23.

## Features

- **Zero dynamic allocations** during password configuration and distribution (`std::array`, `std::span`, `std::ranges`).
- **Flexible character control**: specify exact or minimum counts for special characters, digits, uppercase, and lowercase letters.
- **Strict exclusion (`0`)**: passing `0` for a character type strictly excludes it from the generated password.
- **Fair random distribution**: any remaining length (`Len > sum of params`) is randomly partitioned across active (non-zero) character types.
- **Safe input parsing**: overflow-protected argument validation using `std::from_chars`.

## Build

Requires **CMake 3.23+**, **Ninja**, and **Clang** (or **MinGW-w64** for Windows cross-compilation).

### Linux (Release)

```bash
cmake --preset release
cmake --build --preset release
```

Binary output: `./build/release/pass-gen`

### Linux (Debug)

```bash
cmake --preset debug
cmake --build --preset debug
```

Binary output: `./build/debug/pass-gen`

### Windows (Native MSVC)
Run from **Developer Command Prompt for VS**:
```bash
cmake -B build/msvc-release
cmake --build build/msvc-release --config Release
```
Binary output: `.\build\msvc-release\Release\pass-gen.exe`

### Windows Cross-Compilation from Linux (MinGW-w64)
```bash
cmake --preset win-release
cmake --build --preset win-release
```
Binary output: `./build/win-release/pass-gen.exe`

## Usage

```text
./pass-gen <numPass> <Len> [numSpec] [numNum] [numUp] [numDown]
```

### Parameters

| Argument  | Description                               | Default / Behavior                        |
| :-------- | :---------------------------------------- | :---------------------------------------- |
| `numPass` | Number of passwords to generate           | **Required**                              |
| `Len`     | Password length (minimum `4`)             | If `< 4`, automatically defaults to `16`  |
| `numSpec` | Special characters count (`!@#$%^&*_-+=`) | Optional (`0` = excluded, `>0` = minimum) |
| `numNum`  | Digits count (`0-9`)                      | Optional (`0` = excluded, `>0` = minimum) |
| `numUp`   | Uppercase letters count (`A-Z`)           | Optional (`0` = excluded, `>0` = minimum) |
| `numDown` | Lowercase letters count (`a-z`)           | Optional (`0` = excluded, `>0` = minimum) |

### Distribution Rules

- `Len == sum of params` — generates exact counts for each character type.
- `Len > sum of params` — randomly distributes remaining length among non-zero character types.
- `Len < sum of params` or `all 0` — prints a warning and randomly generates counts across all 4 types.

## Examples

Generate 1 password of length 16 with random distribution across all types:

```bash
./pass-gen 1 16
```

Generate 3 passwords of length 12 containing only digits and uppercase letters (at least 2 of each):

```bash
./pass-gen 3 12 0 2 2 0
```

Generate a 10-character PIN code (digits only):

```bash
./pass-gen 1 10 0 1 0 0
```
