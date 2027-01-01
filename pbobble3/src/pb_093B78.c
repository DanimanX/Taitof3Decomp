/* ROM 0x093B78: decrement object timer $2A(A4); when expired, spawn 2 animated sprites (093E8C) and a 6-sprite burst via Pb_09381E, then transition to state 093C20. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E8C. */
static int sub_08A49C_093E8C(const f3mem_t *m, f3regs_t *r)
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
            if (target == 0x00093E8Cu) {
                if (Pb_093E8C(m, r) < 0) {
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

int Pb_093B78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093B78 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093B7C bpl.b $93b70 */
        /* tail at 0x093B70..0x093B76 (belongs to 093AD0, not counted) */
        wr32(m, r->a[6], 0x00093B78u);
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = 0x000943F8u;                          /* 0x093B7E lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093B82 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x093B86 move.w #$80, d1 */
    r->d[2] = 0xFFFD4000u;                          /* 0x093B8A move.l #$fffd4000, d2 */
    r->d[3] = 0xFFFE0000u;                          /* 0x093B90 move.l #$fffe0000, d3 */
    r->d[4] = 1u;                                   /* 0x093B96 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093B98 move.w #$1b0, d5 */
    r->d[6] = 9u;                                   /* 0x093B9C moveq #$9, d6 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093B9E move.w #$0, d7 */
    push_long(m, r, 0x00093E8Cu);                   /* 0x093BA2 move.l #$93e8c, -(a7) */
    push_long(m, r, 0x00093BAEu);                   /* 0x093BA8 jsr $8a49c.l */
    if ((rc = sub_08A49C_093E8C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093BAE addq.w #$4, a7 */

    r->a[0] = 0x000943F8u;                          /* 0x093BB0 lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093BB4 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x093BB8 move.w #$80, d1 */
    r->d[2] = 0xFFFD4000u;                          /* 0x093BBC move.l #$fffd4000, d2 */
    r->d[3] = 0xFFFE0000u;                          /* 0x093BC2 move.l #$fffe0000, d3 */
    r->d[4] = 1u;                                   /* 0x093BC8 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x093BCA move.w #$1b1, d5 */
    r->d[6] = 9u;                                   /* 0x093BCE moveq #$9, d6 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093BD0 move.w #$3c, d7 */
    push_long(m, r, 0x00093E8Cu);                   /* 0x093BD4 move.l #$93e8c, -(a7) */
    push_long(m, r, 0x00093BE0u);                   /* 0x093BDA jsr $8a49c.l */
    if ((rc = sub_08A49C_093E8C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093BE0 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x093BE2 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093BE6 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093BEA move.w #$b0, d1 */
    r->d[4] = 1u;                                   /* 0x093BEE moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B2u);           /* 0x093BF0 move.w #$1b2, d5 */
    r->d[6] = 1u;                                   /* 0x093BF4 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x0078u);           /* 0x093BF6 move.w #$78, d7 */
    wr16(m, a4 + 0x28u, 0x0005u);                   /* 0x093BFA move.w #$5, $28(a4) */
    wr32(m, a4 + 0x18u, 0xFFFF0000u);               /* 0x093C00 move.l #$ffff0000, $18(a4) */
    wr16(m, a4 + 0x26u, 0x001Eu);                   /* 0x093C08 move.w #$1e, $26(a4) */
    push_long(m, r, 0x00093C12u);                   /* 0x093C0E bsr.w $9381e */
    if ((rc = Pb_09381E(m, r)) < 0) return rc;

    wr16(m, a4 + 0x2Au, 0x021Bu);                   /* 0x093C12 move.w #$21b, $2a(a4) */
    wr32(m, r->a[6], 0x00093C20u);                  /* 0x093C18 move.l #$93c20, (a6) */
    r->a[7] += 4u;                                  /* 0x093C1E rts */
    return 0;
}
