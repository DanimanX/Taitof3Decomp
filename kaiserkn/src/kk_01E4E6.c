/* ROM 0x01E4E6: unused ends of a move: next step 0x1A, 0x1C or 0x1D in $5a(a2), then the jump of the listed twin in front of each. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_01E4E6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x01E566u: goto L_01E566;
    case 0x01E59Eu: goto L_01E59E;
    default: goto L_01E4E6;
    }
L_01E4E6:
    wr16(m, r->a[2] + 0x5Au, 0x001Au);                                  /* 0x01E4E6 move.w #$1a, $5a(a2) */
    return leave(r, 0x00005B6Eu);                                       /* 0x01E4EC jmp $5b6e.w */
L_01E566:
    wr16(m, r->a[2] + 0x5Au, 0x001Cu);                                  /* 0x01E566 move.w #$1c, $5a(a2) */
    return leave(r, 0x00005B76u);                                       /* 0x01E56C jmp $5b76.w */
L_01E59E:
    wr16(m, r->a[2] + 0x5Au, 0x001Du);                                  /* 0x01E59E move.w #$1d, $5a(a2) */
    return leave(r, 0x00005B7Au);                                       /* 0x01E5A4 jmp $5b7a.w */
}
