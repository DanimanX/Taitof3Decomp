/* ROM 0x0BC09C: object type-0x38 initialiser -- clear bit 1 of the flags word
 * at A4+0x5E, zero A4+0x90 and A4+0x56, arm the state pointer A4+0x1C with
 * 0x0BC13C, then tail-jump to 0x003A4A, which installs the four handler slots
 * and the 0x3A7A script loop and rts's straight back to our caller
 * (A0 = A4+0x34, A6 = 0x3A7A; the jmp pushes nothing). */
#include "ea_auto.h"

/* 0x003A4A: object prologue shared by the type initialisers. Installs the four
 * handler slots at A4+0x0C..0x18, arms A4+0x20 with A4+0x34 and A4+0 with the
 * 0x3A7A script loop. Reached by jmp, so its rts pops the return address that
 * belongs to the initialiser's caller (SP += 4). */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A move.l #$3a9a,$c(a4) */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 move.l #$3aa0,$10(a4) */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A move.l #$3aa6,$14(a4) */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 move.l #$3aac,$18(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $6(pc),a6 -> 0x3A7A */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

int Ea_0BC09C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t f = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~0x4000u); /* 0x0BC09C bfclr $5e(a4){1:1} */

    wr16(m, a4 + 0x005Eu, f);
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC0A2 clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC0A6 move.w #$0,$56(a4) */
    wr32(m, a4 + 0x001Cu, 0x000BC13Cu);            /* 0x0BC0AC move.l #$bc13c,$1c(a4) */
    s_3a4a(m, r);                                  /* 0x0BC0B4 jmp $3a4a.l (tail: no return address pushed) */
    return 0;
}
