/* ROM 0x093D56: decrement object timer $2A(A4); when expired, spawn 2 sprites via 08A49C/0940DE and clear state (A6). */
#include "pb_auto.h"

/* ROM 0x0940DE: initialize spawned sprite object fields, set animation script $941E8 via Pb_08A414, set facing byte $28(A4) from sign of X, and set state $94122. */
static int sub_0940DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x0940DE move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x0940E2 move.w d1, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x0940E6 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x0940EA clr.w $e(a4) */
    wr32(m, a4 + 0x10u, r->d[2]);                   /* 0x0940EE move.l d2, $10(a4) */
    wr32(m, a4 + 0x14u, r->d[3]);                   /* 0x0940F2 move.l d3, $14(a4) */
    wr16(m, a4 + 0x20u, (uint16_t)r->d[4]);         /* 0x0940F6 move.w d4, $20(a4) */
    wr16(m, a4 + 0x22u, (uint16_t)r->d[5]);         /* 0x0940FA move.w d5, $22(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)r->d[7]);         /* 0x0940FE move.w d7, $2a(a4) */

    push_long(m, r, a4);                            /* 0x094102 move.l a4, -(a7) */
    push_long(m, r, 0x000941E8u);                   /* 0x094104 move.l #$941e8, -(a7) */
    push_long(m, r, 0x00094110u);                   /* 0x09410A jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x094110 addq.w #$8, a7 */

    wr8(m, a4 + 0x28u, ((int16_t)rd16(m, a4 + 0x08u) < 0) ? 0xFFu : 0x00u); /* 0x094112..0x094116 tst.w $8(a4) ; smi.b $28(a4) */
    wr32(m, r->a[6], 0x00094122u);                  /* 0x09411A move.l #$94122, (a6) */
    r->a[7] += 4u;                                  /* 0x094120 rts */
    return 0;
}

/* partial 08A49C (already in pb_08A49C.c): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke $940DE. */
static int sub_08A49C_0940DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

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
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);
            push_long(m, r, 0x0008A4C4u);
            if (target == 0x000940DEu) {
                if (sub_0940DE(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {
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

int Pb_093D56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093D56 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093D5A bpl.b $93d4e */
        /* tail at $93D4E..$93D54 belongs to preceding block $93CF2, not counted */
        wr32(m, r->a[6], 0x00093D56u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093D5C move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093D60 move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x093D64 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x093D6A moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093D6C moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x093D6E move.w #$1b1, d5 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093D72 move.w #$0, d7 */
    push_long(m, r, 0x000940DEu);                   /* 0x093D76 move.l #$940de, -(a7) */
    push_long(m, r, 0x00093D82u);                   /* 0x093D7C jsr $8a49c.l */
    if ((rc = sub_08A49C_0940DE(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x093D82 addq.w #$4, a7 */

    r->d[0] = set_word(r->d[0], 0xFFE0u);           /* 0x093D84 move.w #$ffe0, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093D88 move.w #$b0, d1 */
    r->d[2] = 0x00010000u;                          /* 0x093D8C move.l #$10000, d2 */
    r->d[3] = 0u;                                   /* 0x093D92 moveq #$0, d3 */
    r->d[4] = 0u;                                   /* 0x093D94 moveq #$0, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093D96 move.w #$1b0, d5 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093D9A move.w #$0, d7 */
    push_long(m, r, 0x000940DEu);                   /* 0x093D9E move.l #$940de, -(a7) */
    push_long(m, r, 0x00093DAAu);                   /* 0x093DA4 jsr $8a49c.l */
    if ((rc = sub_08A49C_0940DE(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x093DAA addq.w #$4, a7 */

    wr32(m, r->a[6], 0u);                           /* 0x093DAC clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x093DAE rts */
    return 0;
}
