/* ROM 0x0F4D50: debug-console command 0xC8: send the byte at SP+4 with the
 * 0xC8 bits set, the low bytes of the three words at *(SP+6), +2 and +4, two
 * zero bytes, then the word at SP+0xA as four decimal digits (0x0F4F30,
 * width 2) and the 0xFF terminator, all through the 0x0F4F8A ring. */
#include "bb_auto.h"

static int s0F4F30(const f3mem_t *m, f3regs_t *r);

int Bb_0F4D50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = sp - 4u, a7;

    wr32(m, a6, r->a[6]);                      /* 0x0F4D50 link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 8u); /* 0x0F4D54 move.b 8(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) | 0xC8u); /* 0x0F4D58 ori.b #$c8 */
    r->a[7] -= 2u;                             /* 0x0F4D5C move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4D62u);              /* 0x0F4D5E bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D62 addq.l #2,a7 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, rd32(m, a6 + 0xAu)); /* 0x0F4D64/68 */
    r->a[7] -= 2u;                             /* 0x0F4D6A move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4D70u);              /* 0x0F4D6C bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D70 addq.l #2,a7 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, rd32(m, a6 + 0xAu) + 2u); /* 0x0F4D72/76 */
    r->a[7] -= 2u;                             /* 0x0F4D7A move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4D80u);              /* 0x0F4D7C bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D80 addq.l #2,a7 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, rd32(m, a6 + 0xAu) + 4u); /* 0x0F4D82/86 */
    r->a[7] -= 2u;                             /* 0x0F4D8A move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4D90u);              /* 0x0F4D8C bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D90 addq.l #2,a7 */

    r->d[0] &= 0xFFFFFF00u;                    /* 0x0F4D92 clr.b d0 */
    r->a[7] -= 2u;                             /* 0x0F4D94 move.b d0,-(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x000F4D9Au);              /* 0x0F4D96 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4D9A addq.l #2,a7 */

    r->d[0] &= 0xFFFFFF00u;                    /* 0x0F4D9C clr.b d0 */
    r->a[7] -= 2u;                             /* 0x0F4D9E move.b d0,-(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, 0x000F4DA4u);              /* 0x0F4DA0 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4DA4 addq.l #2,a7 */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0xEu); /* 0x0F4DA6 move.w ; 0x0F4DAA ext.l */
    push_word(m, r, 0x0002u);                  /* 0x0F4DAC move.w #2,-(a7) */
    push_long(m, r, r->d[0]);                  /* 0x0F4DB0 move.l d0,-(a7) */
    push_long(m, r, 0x000F4DB6u);              /* 0x0F4DB2 bsr.w 0x0F4F30 */
    s0F4F30(m, r);
    r->a[7] += 6u;                             /* 0x0F4DB6 addq.l #6,a7 */

    r->a[7] -= 2u;                             /* 0x0F4DB8 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4DC0u);              /* 0x0F4DBC bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4DC0 addq.l #2,a7 */

    a7 = r->a[6];                              /* 0x0F4DC2 unlk a6 */
    r->a[6] = rd32(m, a7);
    r->a[7] = a7 + 4u;
    r->a[7] += 4u;                             /* 0x0F4DC4 rts */
    return 0;
}

/* ROM 0x0F4F30: format the long at SP+4 as a 2*(SP+8)-column zero-padded
 * decimal string in the scratch buffer at A5-0x7226 (0x0F4FB4, pad '0', width
 * 2*(SP+8)), then send each digit pair as (c1-'0')<<4 | (c2-'0') through
 * 0x0F4F8A.  0x0F4F30 is not in bb_auto.h yet: embedded here. */
static int s0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = sp - 4u, a0, d2;

    wr32(m, a6, r->a[6]);                      /* 0x0F4F30 link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6;
    push_long(m, r, r->d[2]);                  /* 0x0F4F34 movem.l d2,-(a7) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0xCu) << 1); /* 0x0F4F38/3C asl.w #1 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0F4F3E */
    push_word(m, r, 0x0030u);                  /* 0x0F4F40 move.w #$30,-(a7) */
    push_long(m, r, r->a[5] - 0x7226u);        /* 0x0F4F44 pea -$7226(a5) */
    push_long(m, r, rd32(m, a6 + 8u));         /* 0x0F4F48 move.l 8(a6),-(a7) */
    push_long(m, r, 0x000F4F50u);              /* 0x0F4F4C bsr.w 0x0F4FB4 */
    Bb_0F4FB4(m, r);
    r->a[7] += 12u;                            /* 0x0F4F50 lea $c(a7),a7 */
    a0 = r->a[5] - 0x7226u;                    /* 0x0F4F54 lea -$7226(a5),a0 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0xCu) - 1u); /* 0x0F4F58/5C */
    for (;;) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0); /* 0x0F4F5E move.b (a0)+,d0 */
        a0 += 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] - 0x30u) & 0xFFu); /* 0x0F4F60 subi.b #$30 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] << 4) & 0xFFu);    /* 0x0F4F64 asl.b #4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0); /* 0x0F4F66 move.b (a0)+,d1 */
        a0 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] - 0x30u) & 0xFFu); /* 0x0F4F68 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] | r->d[1]) & 0xFFu); /* 0x0F4F6C or.b */
        push_long(m, r, a0);                   /* 0x0F4F6E movem.l a0,-(a7) */
        r->a[7] -= 2u;                         /* 0x0F4F72 move.b d0,-(a7) */
        wr8(m, r->a[7], (uint8_t)r->d[0]);
        push_long(m, r, 0x000F4F78u);          /* 0x0F4F74 bsr.w 0x0F4F8A */
        Bb_0F4F8A(m, r);
        r->a[7] += 2u;                         /* 0x0F4F78 addq.l #2,a7 */
        a0 = rd32(m, r->a[7]);                 /* 0x0F4F7A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x0F4F7E dbra d2 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[2] = rd32(m, r->a[7]);                /* 0x0F4F82 movem.l (a7)+,d2 */
    r->a[7] += 4u;
    a0 = r->a[6];                              /* 0x0F4F86 unlk a6 */
    r->a[6] = rd32(m, a0);
    r->a[7] = a0 + 4u;
    r->a[7] += 4u;                             /* 0x0F4F88 rts */
    return 0;
}
