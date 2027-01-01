/* ROM 0x092C7C: advance animated sprite object at A4 (step D4, draw via Pb_002A70, spawn 92D24 at step 0x17, and update continuation A6). */
#include "pb_auto.h"

/* partial 0x08A49C (not counted): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke 0x092D24 (missing from Pb_08A49C switch). */
static int sub_08A49C_92D24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    if (fn != 0x00092D24u) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {
            uint32_t a4 = r->a[4];
            uint32_t a6 = r->a[6];

            wr32(m, a6, fn);
            push_long(m, r, 0x0008A4C4u);

            /* 0x092D24..0x092D2E (not counted) */
            wr32(m, a4 + 0u, r->d[0]);
            wr32(m, a4 + 4u, r->d[1]);
            wr32(m, a4 + 8u, r->d[2]);
            wr32(m, a6, 0x00092D30u);
            r->a[7] += 4u;
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x0080) {
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_092C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    int rc;

    r->d[0] = rd32(m, a4 + 0u);                    /* 0x092C7C movem.l (a4), d0-d4/a0-a1 */
    r->d[1] = rd32(m, a4 + 4u);
    r->d[2] = rd32(m, a4 + 8u);
    r->d[3] = rd32(m, a4 + 12u);
    r->d[4] = rd32(m, a4 + 16u);
    r->a[0] = rd32(m, a4 + 20u);
    r->a[1] = rd32(m, a4 + 24u);

    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 1u)); /* 0x092C80 addq.w #$1, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]); /* 0x092C82 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 2); /* 0x092C84 lsr.w #$2, d5 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[5]); /* 0x092C86 move.w d5, d7 */
    r->d[5] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[5] * 4)); /* 0x092C88 move.l (a0, d5.w * 4), d5 */
    if ((int32_t)r->d[5] < 0) {                     /* 0x092C8C bpl.w $92c96 */
        r->d[4] = 0u;                               /* 0x092C90 moveq #$0, d4 */
        r->d[5] = rd32(m, r->a[0]);                 /* 0x092C92 move.l (a0), d5 */
        r->d[7] = 0u;                               /* 0x092C94 moveq #$0, d7 */
    }

    r->d[6] = 0u;                                   /* 0x092C96 moveq #$0, d6 */
    if ((int32_t)r->d[2] >= 0) {                    /* 0x092C98..0x092C9A tst.l d2 ; bmi.w $92ca0 */
        r->d[6] = 1u;                               /* 0x092C9E moveq #$1, d6 */
    }

    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x092CA0 swap d0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x092CA2 swap d1 */
    push_long(m, r, r->d[0]);                       /* 0x092CA4 movem.l d0, -(a7) */
    if ((int32_t)r->d[2] < 0) {                     /* 0x092CA8..0x092CAA tst.l d2 ; bpl.w $92cb2 */
        uint16_t off = rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[7] * 2));
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + off)); /* 0x092CAE add.w (a1, d7.w * 2), d0 */
    }

    push_word(m, r, (uint16_t)r->d[6]);             /* 0x092CB2 move.w d6, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x092CB4 move.w #$1ac, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x092CB8 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x092CBA move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x092CBC move.w #$0, -(a7) */
    push_long(m, r, r->d[5]);                       /* 0x092CC0 move.l d5, -(a7) */
    push_long(m, r, 0x00092CC8u);                   /* 0x092CC2 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x092CC8 lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7]);                     /* 0x092CCC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x092CD0 swap d1 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x092CD2 swap d0 */

    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x092CD4..0x092CD8 tst.b $3026(a5) ; bne.w $92c4e */
        wr32(m, a6, 0u);                            /* 0x092C4E clr.l (a6) */
        r->a[7] += 4u;                              /* 0x092C50 rts */
        return 0;
    }

    if ((uint16_t)r->d[4] == 0x0017u) {             /* 0x092CDC..0x092CE0 cmpi.w #$17, d4 ; bne.w $92cf2 */
        push_long(m, r, 0x00092D24u);               /* 0x092CE4 move.l #$92d24, -(a7) */
        push_long(m, r, 0x00092CF0u);               /* 0x092CEA jsr $8a49c.l */
        if ((rc = sub_08A49C_92D24(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x092CF0 addq.w #$4, a7 */
    }

    if ((uint16_t)r->d[4] != 0u) {                  /* 0x092CF2..0x092CF4 tst.w d4 ; bne.w $92c70 */
        wr32(m, a4 + 0u, r->d[0]);                  /* 0x092C70 movem.l d0-d4/a0-a1, (a4) */
        wr32(m, a4 + 4u, r->d[1]);
        wr32(m, a4 + 8u, r->d[2]);
        wr32(m, a4 + 12u, r->d[3]);
        wr32(m, a4 + 16u, r->d[4]);
        wr32(m, a4 + 20u, r->a[0]);
        wr32(m, a4 + 24u, r->a[1]);
        wr32(m, a6, 0x00092C7Cu);                   /* 0x092C74 move.l #$92c7c, (a6) */
        r->a[7] += 4u;                              /* 0x092C7A rts */
        return 0;
    }

    /* 0x092CF8 bra.w $92bba */
    r->d[4] = 0u;                                   /* 0x092BBA moveq #$0, d4 */
    r->a[0] = 0x00092C52u;                          /* 0x092BBC lea.l $92c52(pc), a0 */
    wr32(m, a4 + 0u, r->d[0]);                      /* 0x092BC0 movem.l d0-d4/a0, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a4 + 20u, r->a[0]);
    wr32(m, a6, 0x00092BCCu);                       /* 0x092BC4 move.l #$92bcc, (a6) */
    r->a[7] += 4u;                                  /* 0x092BCA rts */
    return 0;
}
