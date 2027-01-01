/* ROM 0x089FC8: Display character number, name, and H/V size in OBJ CHECK debug screen. */
#include "pb_auto.h"

int Pb_089FC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] -= 16u;                                 /* 0x089FC8 movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[0] = rd32(m, a5 - 0x041Cu);                /* 0x089FCC movea.l -$41c(a5), a0 */
    r->a[1] = rd32(m, a5 - 0x0418u);                /* 0x089FD0 movea.l -$418(a5), a1 */
    r->d[0] -= 1u;                                  /* 0x089FD4 subq.l #$1, d0 */
    r->d[0] &= 0xFFFFFFFFu;                         /* 0x089FD6 andi.l #$ffffffff, d0 */
    r->d[2] = r->d[0];                              /* 0x089FDC move.l d0, d2 */
    r->d[0] <<= 2;                                  /* 0x089FDE lsl.l #$2, d0 */
    r->a[0] = rd32(m, r->a[0] + r->d[0]);           /* 0x089FE0 movea.l (a0, d0.l), a0 */
    r->a[1] = r->a[1] + r->d[0];                    /* 0x089FE4 lea.l (a1, d0.l), a1 */

    push_word(m, r, 2u);                            /* 0x089FE8 move.w #$2, -(a7) */
    push_long(m, r, 0x0061C384u);                   /* 0x089FEC pea.l $61c384.l */
    push_long(m, r, 0x0008A2CBu);                   /* 0x089FF2 move.l #$8a2cb, -(a7) */
    push_long(m, r, 0x00089FFEu);                   /* 0x089FF8 jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x089FFE lea.l $a(a7), a7 */

    push_word(m, r, 7u);                            /* 0x08A002 move.w #$7, -(a7) */
    push_long(m, r, 0x0061C40Au);                   /* 0x08A006 pea.l $61c40a.l */
    push_long(m, r, 0x0008A2D4u);                   /* 0x08A00C move.l #$8a2d4, -(a7) */
    push_long(m, r, 0x0008A018u);                   /* 0x08A012 jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A018 lea.l $a(a7), a7 */

    push_word(m, r, 8u);                            /* 0x08A01C move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x08A020 move.l d0, -(a7) */
    push_word(m, r, 5u);                            /* 0x08A022 move.w #$5, -(a7) */
    push_long(m, r, r->d[2]);                       /* 0x08A026 move.l d2, -(a7) */
    push_long(m, r, 0x0008A02Eu);                   /* 0x08A028 jsr $573c.l */
    if (Pb_00573C(m, r) < 0) return -1;
    r->a[7] += 12u;                                 /* 0x08A02E lea.l $c(a7), a7 */

    push_word(m, r, 2u);                            /* 0x08A032 move.w #$2, -(a7) */
    push_long(m, r, 0x0061C504u);                   /* 0x08A036 pea.l $61c504.l */
    push_long(m, r, 0x0008A2D9u);                   /* 0x08A03C move.l #$8a2d9, -(a7) */
    push_long(m, r, 0x0008A048u);                   /* 0x08A042 jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A048 lea.l $a(a7), a7 */

    push_word(m, r, 8u);                            /* 0x08A04C move.w #$8, -(a7) */
    push_long(m, r, 0x0061C58Au);                   /* 0x08A050 pea.l $61c58a.l */
    push_long(m, r, 0x0008A296u);                   /* 0x08A056 move.l #$8a296, -(a7) */
    push_long(m, r, 0x0008A062u);                   /* 0x08A05C jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A062 lea.l $a(a7), a7 */

    push_word(m, r, 8u);                            /* 0x08A066 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C58Au);                   /* 0x08A06A pea.l $61c58a.l */
    push_long(m, r, rd32(m, r->a[1]));              /* 0x08A070 move.l (a1), -(a7) */
    push_long(m, r, 0x0008A078u);                   /* 0x08A072 jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A078 lea.l $a(a7), a7 */

    push_word(m, r, 2u);                            /* 0x08A07C move.w #$2, -(a7) */
    push_long(m, r, 0x0061C684u);                   /* 0x08A080 pea.l $61c684.l */
    push_long(m, r, 0x0008A2DEu);                   /* 0x08A086 move.l #$8a2de, -(a7) */
    push_long(m, r, 0x0008A092u);                   /* 0x08A08C jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A092 lea.l $a(a7), a7 */

    push_word(m, r, 7u);                            /* 0x08A096 move.w #$7, -(a7) */
    push_long(m, r, 0x0061C70Au);                   /* 0x08A09A pea.l $61c70a.l */
    push_long(m, r, 0x0008A2E8u);                   /* 0x08A0A0 move.l #$8a2e8, -(a7) */
    push_long(m, r, 0x0008A0ACu);                   /* 0x08A0A6 jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A0AC lea.l $a(a7), a7 */

    r->d[1] = 0u;                                   /* 0x08A0B0 moveq #$0, d1 */
    r->d[1] = (uint32_t)rd8(m, r->a[0] + 1u);       /* 0x08A0B2 move.b $1(a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x08A0B6 addq.w #$1, d1 */
    push_word(m, r, 8u);                            /* 0x08A0B8 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x08A0BC move.l d0, -(a7) */
    push_word(m, r, 4u);                            /* 0x08A0BE move.w #$4, -(a7) */
    push_long(m, r, r->d[1]);                       /* 0x08A0C2 move.l d1, -(a7) */
    push_long(m, r, 0x0008A0CAu);                   /* 0x08A0C4 jsr $573c.l */
    if (Pb_00573C(m, r) < 0) return -1;
    r->a[7] += 12u;                                 /* 0x08A0CA lea.l $c(a7), a7 */

    push_word(m, r, 7u);                            /* 0x08A0CE move.w #$7, -(a7) */
    push_long(m, r, 0x0061C78Au);                   /* 0x08A0D2 pea.l $61c78a.l */
    push_long(m, r, 0x0008A2EBu);                   /* 0x08A0D8 move.l #$8a2eb, -(a7) */
    push_long(m, r, 0x0008A0E4u);                   /* 0x08A0DE jsr $5688.l */
    if (Pb_005688(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08A0E4 lea.l $a(a7), a7 */

    r->d[1] = 0u;                                   /* 0x08A0E8 moveq #$0, d1 */
    r->d[1] = (uint32_t)rd8(m, r->a[0]);            /* 0x08A0EA move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x08A0EC addq.w #$1, d1 */
    push_word(m, r, 8u);                            /* 0x08A0EE move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x08A0F2 move.l d0, -(a7) */
    push_word(m, r, 4u);                            /* 0x08A0F4 move.w #$4, -(a7) */
    push_long(m, r, r->d[1]);                       /* 0x08A0F8 move.l d1, -(a7) */
    push_long(m, r, 0x0008A100u);                   /* 0x08A0FA jsr $573c.l */
    if (Pb_00573C(m, r) < 0) return -1;
    r->a[7] += 12u;                                 /* 0x08A100 lea.l $c(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A104 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x08A108 rts */
    return 0;
}
