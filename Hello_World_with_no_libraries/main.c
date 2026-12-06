int _start(void) {
  const char hello[] = "Hello World\n";

  asm volatile("mov $1, %%rax\n\t"
             // place 1 in rax register ( ie call write(2) )
               
             "mov $1, %%rdi\n\t"
            // place 1 in rdi register ( this 1 is the first arument to write(). After checking "man 2 write" we can confirm that first argument to write is file descriptor, so this line passes 1 as the file descriptor argument) 
               
            "lea %0, %%rsi\n\t"
              //  Load Effective Address
              // it calculates the memory address of the operand and places it into rsi
              // here operand is taking argument from inline asm (since %0 means by: is a placeholder that GCC replaces with the first inline assembly input operand) ie the address of hello is calculated since in input operand in inline asm there is only one input. check note for the meaning of m
              // rsi is the second argument to write(2) and is a pointer

              "mov $14, %%rdx\n\t"
              // this is the third argument to write(2) nad is the size of string (including null terminator)
              
               "syscall\n\t"
              // transfers execution from user space into the Linux kernel.

               :                                            // output operand
               : "m"(hello)                                 // input operand
              //  tells the compiler that %0 (in lea instruction) represents the memory location of hello.
               : "%rax", "%rdi", "%rsi", "%rdx");           // clobbered registers 

// this second block is to exit the syscall
// call syscall 60 ie exit and set exit status 0
  asm volatile("mov $60, %%rax\n\t"
               "mov $0, %%rdi\n\t"
               "syscall\n\t" 
               :
               :
               : "%rax", "%rdi");

//never called  
  return 0;
}
