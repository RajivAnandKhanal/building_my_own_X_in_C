# general info

`asm volatile` -> is used to write raw asm in c code and the volatile is to keep that asm in memory

`ldd binary_name` -> tells us about the runtime dependencies

`name.so` -> is the shared libraries on linux

`gcc -S main.c` -> -S tells the compiler to stop after generating the assembly and outputs `main.s` file

`gcc -static main.c` -> prevents linking with the shared libraries

printf -> writes characters to standard out stream -> standard out if connected to terminal then terminal renders the charachers on screen  
In linux every thing is file, so we can treat streams as files, so `printf` is really just writing to a `file descriptor` and that particular file descriptor is standard out  
We can write to file descriptor via maaking a system call  
usermode programs cannot direclty works with file system, we need to ask kernel to do that for us, we make a `write sys call` `man 2 write`

```text
man 2 write  ->   Shows the manual page for write(2), which documents the write() system call.
man write    ->   Shows the manual page for the user-space write command, which is just userspace wrapper for write(2).
```

\_start -> is the main funcion in assembly

# asm

```assembly
mov $1, %%rax        ;syscall for write
```

$1 means the literal integer 1.  
In rax register we put the sys call number  
% indicates a register in AT&T syntax.  
rax is a 64-bit general-purpose CPU register.  
%% is used when writing assembly inside GCC-style inline assembly because % has a special meaning to the compiler.

```text
For example:
-----------------
asm             |
mov $1, %%rdi   | -> first args
mov $60, %%rax  | -> syscall number
syscall         |
-----------------

This prepares a Linux system call:
RAX = 60: exit system call number.
RDI = 1: exit status.
syscall: invoke the kernel.

```

```text
In Linux x86-64, when making a system call, in the Linux x86-64 System V calling convention, registers are used to pass function arguments:
rax = System call number
rdi = 1st argument
rsi = 2nd argument
rdx = 3rd argument
r10 = 4th argument
r8 = 5th argument
r9 = 6th argument
```

---

Common file descriptors:
| File descriptor | Meaning |
| --------------- | ------------------------ |
| 0 | Standard input (stdin) |
| 1 | Standard output (stdout) |
| 2 | Standard error (stderr) |

---

### After syscall

The kernel examines the registers:

```text
rax = 1             (write)
rdi = 1             (stdout)
rsi = address of hello
rdx = 12            (number of bytes)
```

Conceptually, this is equivalent to:

```c
write(1, hello, 12);
```

## Format

```c
asm volatile (
    "assembly instructions"
    : output operands
    : input operands
    : clobbered registers
);
```

So,

```c
// above asm instruction
:                                         // output operand
: "m"(hello)                              // input operand
: "%rax", "%rdi", "%rsi", "%rdx");       // clobbered registers

// Clobbered registers are processor registers whose values are overwritten or modified by a function, interrupt handler, or inline assembly block, causing the original contents to be lost.
```

---

| Constraint | Meaning                                          |
| ---------- | ------------------------------------------------ |
| "r"        | General-purpose register                         |
| "m"        | Memory location                                  |
| "i"        | Immediate constant                               |
| "g"        | General operand (register, memory, or immediate) |

---

To Compile: `gcc -static -nostdlib -fno-stack-protector main.c`
