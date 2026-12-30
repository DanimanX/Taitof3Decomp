/* ROM 0x08EFC8: advance falling object Y by VY with gravity, draw via 0x08EF26, and at Y >= 0x64 spawn 0x08EE4A and transition to 0x08F014. */
#include "pb_auto.h"

/* ROM 0x08EF26: draw two mirrored sprites via Pb_002A70 around (A4+0x08, A4+0x0C). */
static int sub_08EF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a4 + 0x08u);                /* 0x08EF26 move.w $8(a4), d0 */
    uint16_t d1w = rd16(m, a4 + 0x0Cu);                /* 0x08EF2A move.w $c(a4), d1 */
    uint16_t d2w = (uint16_t)(d0w - 0x0010u);           /* 0x08EF2E..0x08EF32 move.w d0, d2 ; subi.w #$10, d2 */
    uint16_t d3w = (uint16_t)(d1w - 0x0010u);           /* 0x08EF30..0x08EF36 move.w d1, d3 ; subi.w #$10, d3 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                           /* 0x08EF3A */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08EF3E */
    push_word(m, r, d3w);                               /* 0x08EF42 */
    push_word(m, r, d2w);                               /* 0x08EF44 */
    push_word(m, r, 0x0000u);                           /* 0x08EF46 */
    push_long(m, r, 0x0002319Cu);                       /* 0x08EF4A */
    push_long(m, r, 0x0008EF56u);                       /* 0x08EF50 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08EF56 lea.l $e(a7), a7 */

    d0w = (uint16_t)(-((int16_t)r->d[0]) + 0x0140 - 0x0010); /* 0x08EF5A..0x08EF66 */
    d1w = (uint16_t)(-((int16_t)r->d[1]) + 0x00E8 - 0x0010); /* 0x08EF5C..0x08EF6A */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0000u);                           /* 0x08EF6E */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08EF72 */
    push_word(m, r, d1w);                               /* 0x08EF76 */
    push_word(m, r, d0w);                               /* 0x08EF78 */
    push_word(m, r, 0x0000u);                           /* 0x08EF7A */
    push_long(m, r, 0x0002319Cu);                       /* 0x08EF7E */
    push_long(m, r, 0x0008EF8Au);                       /* 0x08EF84 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08EF8A lea.l $e(a7), a7 */
    r->a[7] += 4u;                                      /* 0x08EF8E rts */
    return 0;
}

int Pb_08EFC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0x14u);                  /* 0x08EFC8 move.l $14(a4), d0 */

    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x08EFCC add.l d0, $c(a4) */
    d0 += 0x00002000u;                                  /* 0x08EFD0 addi.l #$2000, d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x14u, d0);                            /* 0x08EFD6 move.l d0, $14(a4) */

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0x0064) {        /* 0x08EFDA..0x08EFE0 cmpi.w #$64, $c(a4) ; bge.b $8efe8 */
        push_long(m, r, 0x0008EFE6u);                   /* 0x08EFE2 bsr.w $8ef26 */
        if (sub_08EF26(m, r) != 0) {
            return -1;
        }
        wr32(m, a6, 0x0008EFC8u);                       /* 0x08EFE6 bra.b $8efc0 -> move.l #$8efc8, (a6) */
        r->a[7] += 4u;                                  /* 0x08EFC6 rts */
        return 0;
    }

    wr16(m, a4 + 0x0Cu, 0x0064u);                       /* 0x08EFE8 move.w #$64, $c(a4) */
    push_long(m, r, 0x0008EFF2u);                       /* 0x08EFEE bsr.w $8ef26 */
    if (sub_08EF26(m, r) != 0) {
        return -1;
    }
    wr16(m, a5 - 0x03F6u, 0x0001u);                     /* 0x08EFF2 move.w #$1, -$3f6(a5) */
    push_long(m, r, 0x0008EE4Au);                       /* 0x08EFF8 move.l #$8ee4a, -(a7) */
    push_long(m, r, 0x0008F004u);                       /* 0x08EFFE jsr $8a49c.l */
    if (Pb_08A49C(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x08F004 addq.w #$4, a7 */
    wr16(m, a4 + 0x26u, 0x0040u);                       /* 0x08F006 move.w #$40, $26(a4) */
    wr32(m, a6, 0x0008F014u);                           /* 0x08F00C move.l #$8f014, (a6) */
    r->a[7] += 4u;                                      /* 0x08F012 rts */
    return 0;
}
