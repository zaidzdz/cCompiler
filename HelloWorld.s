.global _main
.align 2

_main:
        mov X3, #5              // loop counter

Loop:
        mov X0, #1              // stdout (must reload!)
        adr X1, helloworld      // address of string
        mov X2, #13             // length
        mov X16, #4             // macOS write syscall
        svc #0

        subs X3, X3, #1         // decrement counter
        b.ne Loop               // loop if not zero

        // exit
        mov X0, #0
        mov X16, #1
        svc #0

helloworld:
        .ascii "Hello World!\n"