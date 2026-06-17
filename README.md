# Encrypted File Decryption System

A password-driven binary file decryption engine written in C++ — built entirely without standard libraries, using bitwise key generation, XOR cipher decryption, and a linked-node traversal structure encoded directly in binary files.

---

## Project Overview

This project implements a custom encryption/decryption scheme from scratch. Four encrypted binary files are loaded at runtime. A user-supplied 8-character password is used to derive two independent keys via bitwise extraction. The decryption engine then traverses each file using an embedded linked-node structure and reconstructs the original plaintext character by character.

No standard crypto libraries. No string utilities. Pure bitwise arithmetic and pointer manipulation.

---

## Project Structure

```
├── main.cpp        # Full implementation
├── FAST.txt        # Encrypted binary file 1
├── OOP.txt         # Encrypted binary file 2
├── 67.txt          # Encrypted binary file 3
├── end.txt         # Encrypted binary file 4
```

---

## Password & Key Generation

### Password Rules
- Must be **exactly 8 characters** — any other length is rejected and re-prompted
- Password is used to derive two independent integer keys before decryption begins

### Key Derivation

Two keys are extracted from the password using **bit-level extraction**:

| Key | Bit Used | Method |
|-----|----------|--------|
| `key` | Bit 0 (LSB) of each character | `1 & char` |
| `keymod` | Bit 1 of each character | `(2 & char) >> 1` |

Each extracted bit is weighted by its positional power of 2, accumulating into a final integer key via `gen_key` and `gen_key_mod` — both implemented recursively without any standard library calls.

---

## Binary File Structure

Each encrypted file is structured as an array of **4-byte nodes**. Every node encodes:

| Byte Offset | Content |
|-------------|---------|
| `+0` | Index of the **next node** (÷4 to get byte offset) |
| `+1` | Next `keymod` value |
| `+2` | (unused) |
| `+3` | Encrypted character (`char XOR key`) |

Decryption **does not start at byte 0**. It starts at the **middle node** of the file, calculated by:
```
middle_index = (fileLength / 4 / 2) * 4
```
This means the entry point into the linked chain shifts with each file's size.

Traversal ends when the current node index equals **255** (sentinel value).

---

## Decryption Algorithm

For each node in the chain:

1. Read encrypted character at `node + 3`
2. XOR it with the current `key` → plaintext character
3. Save `next_index = node[0] * 4` and `next_keymod = node[1]`
4. Update `key = key XOR keymod`
5. Jump to `next_index`, update `keymod`
6. Repeat until `index / 4 == 255`

The rolling key (`key ^= keymod`) means the decryption key **mutates at every step** — each character is decrypted with a different key derived from the chain's own structure.

---

##🚀 Getting Started

### Requirements
- Any C++11-compatible compiler (g++, MSVC, clang)
- The four encrypted `.txt` binary files in the same directory as the executable

### Compile & Run

```bash
g++ main.cpp -o decrypt
./decrypt
```

### Passwords

| File | Password |
|------|----------|
| `FAST.txt` | `fastfast` |
| `OOP.txt` | `oopsoops` |
| `67.txt` | `67676767` |
| `end.txt` | `endendnb` |

### Expected Console Flow

```
...LOADING FILES...

Reading Fast.txt....
Reading OOP.txt....
Reading 67.txt....
Reading end.txt....

Enter password::: fastfast
[IDENTITY VERIFIED] KEY: <derived key>

Reading FAST.txt...
[CONTENT]: <decrypted text>

Reading OOP.txt...
[CONTENT]: <decrypted text>

...
```

> **Note:** Each file uses its own password. Run the program separately for each file, or enter the matching password when prompted for a specific file's decryption run.

---

## Design Highlights

- **No standard libraries** except `<iostream>` and `<fstream>` — all helpers (`len`, `power`) are hand-rolled
- **Recursive key generation** — `gen_key` and `gen_key_mod` extract bits from the password string recursively
- **Rolling XOR cipher** — the decryption key mutates at every character using `keymod`, so the same plaintext character encrypts differently at different positions
- **Linked traversal in binary** — the file itself encodes the traversal order; there is no external index or lookup table
- **Mid-file entry point** — decryption always begins at the structural middle of the file, not at offset 0

---

## Function Summary

| Function | Purpose |
|----------|---------|
| `power(n, i)` | Recursive integer exponentiation |
| `len(char*)` | Recursive string length |
| `get_pass()` | Prompt and validate 8-character password |
| `gen_key(pass, result, i)` | Derive primary key from bit 0 of each password character |
| `gen_key_mod(pass, result, i)` | Derive secondary key from bit 1 of each password character |
| `index(length)` | Compute mid-file node entry point |
| `getchar(arr, indx, key, keymod)` | Decrypt one character and advance the chain |
| `decrypt(arr, key, keymod, indx)` | Recursive traversal driver |

---

## Author

Built for **CS-1004 OOP** — FAST-NUCES, Spring 2026.
