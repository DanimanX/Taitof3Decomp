/* ROM 0x14FD1A: stage one object spawn for 0x00393C from the five stack words
 * at SP+4..SP+14: arg0/arg1 become the A5-0x60C6/-0x60C4 origin, arg2/arg3 the
 * words at A5+0x4DEE/0x4DEC and arg4 the long at A5+0x4DF0; the type/id field
 * is fixed to 0x0118. 0x00393C then pops the object and runs the type-0x17
 * initialiser (0x1641B0), which offsets the spawn by 0x0E/-0x0A in X and by
 * 8/0x0A in Y depending on the staged flags and arms 0x3A4A. D0-D2/A0 are
 * preserved across the call. */
#include "ea_auto.h"

/* ROM 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                      /* 0x0A6954 */
    if (d0 != 0u) {                                    /* 0x0A6958 beq */
        r->a[1] = d0;                                  /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A695C */
        r->a[0] -= 4u;                                 /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);                /* 0x0A6962 */
        wr8(m, r->a[1] + 0x0013u, 0u);                 /* 0x0A6966 */
        wr32(m, a4 + 0x0004u, 0u);                     /* 0x0A696C */
    }
    r->a[7] += 4u;                                     /* 0x0A6974 rts */
}

/* ROM 0x003A4A: install the four handler slots, point A4+0x20 at A4+0x34 and
 * arm the 0x3A7A script loop; entered by tail jump, so it pops the caller's
 * return address itself. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);                /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);                /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);                /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);                /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                            /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                    /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                             /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                    /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                     /* 0x003A78 rts */
}

/* ROM 0x1641B0: type-0x17 initialiser -- 0x003A4A-table entry picked by
 * ((id - 1) & 0xFF) for the id 0x0118 this routine stages. */
static void s_1641B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x4DF0u);               /* 0x1641B0 */
    uint32_t a0;

    if (d0 != 0x004077BEu)                             /* 0x1641B4 beq $1641c4 */
        wr16(m, a4 + 0x00CCu, 1u);                     /* 0x1641BE */

    if (rd16(m, a5 + 0x4DEEu) == 0u) {                 /* 0x1641C4 tst.w ; bne */
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x0Eu)); /* 0x1641CC */
        wr16(m, a4 + 0x0052u, 0x001Eu);                /* 0x1641D2 */
        wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) | 0x01u)); /* 0x1641D8 bset */
    } else {
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0Eu)); /* 0x1641E2 */
        wr16(m, a4 + 0x0052u, 0xFFE0u);                /* 0x1641E8 */
        wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu)); /* 0x1641EE bclr */
    }

    wr16(m, a4 + 0x005Eu, 0u);                         /* 0x1641F4 */
    wr16(m, a4 + 0x004Eu, 2u);                         /* 0x1641F8 */
    push_long(m, r, 0x164204u);                        /* 0x1641FE jsr $a6954 */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                         /* 0x164204 */

    if (rd16(m, a5 + 0x4DECu) != 0u) {                 /* 0x16420C tst.w ; beq */
        wr16(m, a4 + 0x0054u, 0x0020u);                /* 0x164214 */
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) - 8u)); /* 0x16421A */
        wr32(m, a4 + 0x001Cu, 0x0016438Au);            /* 0x164220 */
    } else {
        wr16(m, a4 + 0x0054u, 0u);                     /* 0x164236 */
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + 0x0Au)); /* 0x16423C */
        wr32(m, a4 + 0x001Cu, 0x00164350u);            /* 0x164242 */
    }
    a0 = a4 + 0x0034u;                                 /* 0x164228 / 0x16424A */
    wr32(m, a4 + 0x0020u, a0);
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x164230 / 0x164252 */

    s_3a4a(m, r);                                      /* 0x164256 jmp $3a4a.l */
    r->a[0] = a0;
}

int Ea_14FD1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0];

    r->a[7] = sp - 16u;                                /* 0x14FD1A movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a0);

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, sp + 4u);   /* 0x14FD1E move.w $14(a7),d0 */
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, sp + 6u);   /* 0x14FD22 move.w $16(a7),d1 */
    wr16(m, a5 + 0x4DEEu, rd16(m, sp + 8u));           /* 0x14FD26 move.w $18(a7),$4dee(a5) */
    wr16(m, a5 + 0x4DECu, rd16(m, sp + 10u));          /* 0x14FD2C move.w $1a(a7),$4dec(a5) */
    wr32(m, a5 + 0x4DF0u, rd32(m, sp + 12u));          /* 0x14FD32 move.l $1c(a7),$4df0(a5) */
    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);          /* 0x14FD38 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);          /* 0x14FD3C */
    wr16(m, a5 - 0x60C2u, 0x0118u);                    /* 0x14FD40 */

    push_long(m, r, 0x14FD4Cu);                        /* 0x14FD46 jsr $393c.l */
    Ea_00393C(m, r);

    /* 0x0039B0 jsr (a1) with a1 = 0xA6352[((id-1) & 0xFF)] = 0x1641B0 for the
     * 0x0118 staged above: the accepted Ea_00393C covers only the initialisers
     * it was verified with, so run the type-0x17 initialiser here. */
    if (r->d[0] != 0u) {
        /* 0x0039B2 movem.l (a7)+,d0 / 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4
         * hide the initialiser's scratch from the caller. */
        uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2], a4s = r->a[4];
        uint32_t d1s = r->d[1], d2s = r->d[2];

        r->a[4] = r->d[0];
        push_long(m, r, 0x0039B2u);
        s_1641B0(m, r);
        r->a[0] = a0s;
        r->a[1] = a1s;
        r->a[2] = a2s;
        r->a[4] = a4s;
        r->d[1] = d1s;
        r->d[2] = d2s;
    }

    /* 0x14FD4C movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->d[2] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x14FD50 rts */
    return 0;
}
