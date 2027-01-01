/* ROM 0x093AD0: decrement object timer $2A(A4); when expired, spawn 2 animated sprites (093E16) and a 6-sprite burst via Pb_09385E, then transition to state 093B78. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E16. */
static int sub_08A49C_093E16(const f3mem_t *m, f3regs_t *r)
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
            if (target == 0x00093E16u) {
                if (Pb_093E16(m, r) < 0) {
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

int Pb_093AD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093AD0 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093AD4 bpl.b $93ac8 */
        /* tail at 0x093AC8..0x093ACE (belongs to 0x093A30, not counted) */
        wr32(m, r->a[6], 0x00093AD0u);
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = 0x000941E8u;                          /* 0x093AD6 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093ADA move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093ADE move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x093AE2 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x093AE8 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093AEA moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093AEC move.w #$1b0, d5 */
    r->d[6] = 1u;                                   /* 0x093AF0 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093AF2 move.w #$0, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093AF6 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093B02u);                   /* 0x093AFC jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093B02 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x093B04 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093B08 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093B0C move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x093B10 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x093B16 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093B18 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x093B1A move.w #$1b1, d5 */
    r->d[6] = 1u;                                   /* 0x093B1E moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093B20 move.w #$3c, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093B24 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093B30u);                   /* 0x093B2A jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093B30 addq.w #$4, a7 */

    r->a[0] = 0x000943F8u;                          /* 0x093B32 lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093B36 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x093B3A move.w #$80, d1 */
    r->d[4] = 0u;                                   /* 0x093B3E moveq #$0, d4 */
    r->d[5] = set_word(r->d[5], 0x01B2u);           /* 0x093B40 move.w #$1b2, d5 */
    r->d[6] = 9u;                                   /* 0x093B44 moveq #$9, d6 */
    r->d[7] = set_word(r->d[7], 0x0078u);           /* 0x093B46 move.w #$78, d7 */
    wr16(m, a4 + 0x28u, 0x0005u);                   /* 0x093B4A move.w #$5, $28(a4) */
    wr32(m, a4 + 0x18u, 0xFFFD4000u);               /* 0x093B50 move.l #$fffd4000, $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFE0000u);               /* 0x093B58 move.l #$fffe0000, $1c(a4) */
    wr16(m, a4 + 0x26u, 0x001Eu);                   /* 0x093B60 move.w #$1e, $26(a4) */
    push_long(m, r, 0x00093B6Au);                   /* 0x093B66 bsr.w $9385e */
    if ((rc = Pb_09385E(m, r)) < 0) return rc;

    wr16(m, a4 + 0x2Au, 0x021Bu);                   /* 0x093B6A move.w #$21b, $2a(a4) */
    wr32(m, r->a[6], 0x00093B78u);                  /* 0x093B70 move.l #$93b78, (a6) */
    r->a[7] += 4u;                                  /* 0x093B76 rts */
    return 0;
}
