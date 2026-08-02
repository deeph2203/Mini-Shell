# 🐚💻 Mini Shell using C++

This project implements a **custom Unix-like command-line shell** built entirely in **C++**.

It supports command execution, pipelines, I/O redirection, background job control, and several built-in commands—providing a hands-on exploration of how real Linux shells work internally.

---

# 📂 Project Structure

```
Mini-Shell/
│── executor.cpp
│── executor.h
│── helpers.cpp
│── helpers.h
│── main.cpp
│── shell.cpp
│── shell.h
│── README.md
│── LICENSE
```

---

# ✅ Built-in Commands Overview

| Command | Usage | Description |
|---------|-------|-------------|
| `cd` | `cd [directory]` | Change current working directory |
| `exit` | `exit` | Exit the shell |
| `history` | `history` | Display previously executed commands |
| `jobs` | `jobs` | Show running background jobs |
| `fg` | `fg [job_id]` | Bring a background job to the foreground |
| `bg` | `bg [job_id]` | Resume a stopped job in the background |
| `export` | `export VAR=value` | Export an environment variable |

---

# 🚀 Features

- Execute standard Linux commands (`ls`, `cat`, `grep`, `pwd`, etc.)
- Support for command pipelines using `|`
- Input and Output Redirection
  - `<` Read input from a file
  - `>` Write output to a file
  - `>>` Append output to a file
- Run commands in the background using `&`
- Built-in shell commands
- Command history
- Background and foreground job management
- Environment variable support using `export`
- Implemented using Linux system calls:
  - `fork()`
  - `execvp()`
  - `pipe()`
  - `dup2()`
  - `waitpid()`

---

# ⚙️ Installation

## 📌 Prerequisites

- Linux / Ubuntu / WSL
- g++ Compiler (C++17 or later)

## Clone the Repository

```bash
git clone https://github.com/deeph2203/Mini-Shell.git
cd Mini-Shell
```

## Compile

```bash
g++ -std=c++17 *.cpp -o myshell
```

## Run

```bash
./myshell
```

---

# 💻 Example Usage

```bash
myshell$ ls -l

myshell$ cat file.txt | grep hello

myshell$ sort < input.txt > output.txt

myshell$ sleep 10 &

myshell$ jobs

myshell$ fg 1

myshell$ export PATH=/usr/local/bin:$PATH

myshell$ history
```

---

# 🧠 Concepts Demonstrated

- Process creation using `fork()`
- Process execution using `execvp()`
- Parent-child synchronization using `waitpid()`
- Inter-process communication using `pipe()`
- File descriptor duplication using `dup2()`
- Input/Output redirection
- Background job control
- Shell command parsing
- Environment variable management

---

# ⚡ Design Philosophy

Mini-Shell is an educational project that demonstrates how a Unix/Linux shell works internally.

It focuses on understanding:

- Process creation and execution
- File descriptor management
- Command parsing
- Pipelines
- Background process handling
- Linux system programming concepts

---

# 🛠 Future Enhancements

- Persistent command history
- Auto-complete support
- Alias commands
- Improved command parser
- Wildcard (`*`) expansion
- Makefile support
- Better signal handling

---

# 📜 License

This project is licensed under the **MIT License**.

See the **LICENSE** file for more information.

---

# 👨‍💻 Author

**Deep H**

GitHub: https://github.com/deeph2203

---

> **"Mini-Shell is an educational project that explores how Linux shells execute commands, manage processes, implement pipelines, and handle input/output redirection using core POSIX system calls."**
