asm void __ptmf_scall(void) {
    nofralloc
    lwz r0, 0x0(r12)
    lwz r11, 0x4(r12)
    lwz r12, 0x8(r12)
    add r3, r3, r0
    cmpwi r11, 0x0
    blt L_80255E24
    lwzx r12, r3, r12
    lwzx r12, r12, r11
L_80255E24:
    mtctr r12
    bctr
}
