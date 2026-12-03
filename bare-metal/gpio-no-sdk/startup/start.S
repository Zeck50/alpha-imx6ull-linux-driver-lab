.global _start

_start:
    mrs r0, cpsr
    bic r0, #0x1f
    orr r0, #0x13
    msr cpsr, r0

    ldr r1, =__bss_start
    ldr r2, =__bss_end
    mov r3, #0
loop:
    stmia r1!, {r3}
    cmp r1, r2
    ble loop


    ldr sp, =0x80200000
    b main