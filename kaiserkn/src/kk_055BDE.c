/* ROM 0x055BDE: step the 20 typewriter text slots via 0x05C496 for 8 ticks (D1=0 or 0x101 depending on ROM word 0x1FFFFE). */
#include "kk_auto.h"

/* ROM 0x05C496: advance active typewriter text slots in table 0x05C688 (D0 >= 0 tick mode). */
static int sKk_05C496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;
    uint32_t a1;

    r->a[7] = sp - 16u;                                            /* 0x05C496 movem.l a0-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05C49A..0x05C49C tst.l d0 ; bmi.w $5c512 */
        /* 0x05C512 (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }

    a1 = 0x0005C688u;                                              /* 0x05C4AA lea.l $5c688(pc), a1 */
    if (d1w == 0x1010u) {                                          /* 0x05C4AE..0x05C4B2 cmpi.w #$1010, d1 ; bne.w $5c4be */
        /* 0x05C4B6 (not run in this copy, not counted here: validated in another file) */
        d0w = 0x0009u;
    } else {
        d0w = 0x0013u;                                             /* 0x05C4BE move.w #$13, d0 */
    }

    for (;;) {
        uint32_t a0 = rd32(m, a1);                                 /* 0x05C4C2 movea.l (a1), a0 */

        if (rd32(m, a0) != 0u) {                                   /* 0x05C4C4..0x05C4C6 tst.l (a0) ; beq.w $5c4fe */
            if ((int8_t)rd8(m, a0) < 1) {                          /* 0x05C4CA..0x05C4CE cmpi.b #$1, (a0) ; blt.w $5c4fc */
                wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u));            /* 0x05C4FC addq.b #$1, (a0) */
            } else {
                uint32_t a2 = rd32(m, a0 + 4u);                    /* 0x05C4D2 movea.l $4(a0), a2 */
                uint32_t a3 = rd32(m, a0 + 8u);                    /* 0x05C4D6 movea.l $8(a0), a3 */

                if (d1w == 0x1010u) {                              /* 0x05C4DA..0x05C4DE cmpi.w #$1010, d1 ; bne.w $5c4e8 */
                    /* 0x05C4E2 (not run in this copy, not counted here: validated in another file) */
                    wr8(m, a3, rd8(m, a2));
                } else {
                    wr8(m, a3 + 1u, rd8(m, a2));                   /* 0x05C4E8 move.b (a2), $1(a3) */
                }
                a2 += 1u;                                          /* 0x05C4EC addq.w #$1, a2 */
                if (rd8(m, a2) == 0u) {                            /* 0x05C4EE..0x05C4F0 tst.b (a2) ; beq.w $5c508 */
                    wr32(m, a0, 0u);                               /* 0x05C508 move.l #$0, (a0) */
                } else {
                    wr32(m, a0 + 4u, a2);                          /* 0x05C4F4 move.l a2, $4(a0) */
                    wr8(m, a0, 1u);                                /* 0x05C4F8..0x05C4FC move.b #$0, (a0) ; addq.b #$1, (a0) */
                }
            }
        }
        a1 += 4u;                                                  /* 0x05C4FE addq.w #$4, a1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x05C500 dbra d0, $5c4c2 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x05C4A4 movem.l (a7)+, a0-a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x05C4A8 rts */
    return 0;
}

int Kk_055BDE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x0007u;                                        /* 0x055BE4 move.w #$7, d2 */
    int rc;

    r->d[0] = 0u;                                                  /* 0x055BDE moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0u);                               /* 0x055BE0 move.w #$0, d1 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x055BE8..0x055BF0 cmpi.w #$1, $1ffffe.l ; beq.b $55bf6 */
        r->d[1] = set_word(r->d[1], 0x0101u);                      /* 0x055BF2 move.w #$101, d1 */
    } else {
        /* 0x055BF0 (not run in this copy, not counted here: validated in another file) */
    }

    for (;;) {
        uint32_t sp = r->a[7] - 8u;                                /* 0x055BF6 movem.l d0-d1, -(a7) */

        r->a[7] = sp;
        wr32(m, sp + 0u, r->d[0]);
        wr32(m, sp + 4u, r->d[1]);

        push_long(m, r, 0x00055C00u);                              /* 0x055BFA jsr $5c496.l */
        rc = sKk_05C496(m, r);
        if (rc < 0) {
            return rc;
        }

        sp = r->a[7];                                              /* 0x055C00 movem.l (a7)+, d0-d1 */
        r->d[0] = rd32(m, sp + 0u);
        r->d[1] = rd32(m, sp + 4u);
        r->a[7] = sp + 8u;

        d2w = (uint16_t)(d2w - 1u);                                /* 0x055C04 dbra d2, $55bf6 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                                 /* 0x055C08 rts */
    return 0;
}
