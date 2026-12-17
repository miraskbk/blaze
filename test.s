.global _main
.align 2

_main:
    mov x0, #2
    str x0, [sp, #-16]!

    mov x0, #3
    ldr x1, [sp], #16

    add x0, x0, x1
    ret