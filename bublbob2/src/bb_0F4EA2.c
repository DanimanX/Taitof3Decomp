/* ROM 0x0F4EA2: reset the debug console: clear the ring indices at
 * A5-0x722A/A5-0x7228, set the idle bits 0/1 of the latch shadow A5-0x722C,
 * send 0x3FF and 0x3FE through 0x0F4C1C, then queue 0xE0, the ROM word at
 * 0x000FFFFE (as two decimal digits, 0x0F4F30 width 1) and 0xFF through the
 * 0x0F4F8A ring. */
#include "bb_auto.h"

static int s0F4F30(const f3mem_t *m, f3regs_t *r);

int Bb_0F4EA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                              /* 0x0F4EA2 moveq #0,d0 */
    wr16(m, a5 - 0x722Au, 0u);                 /* 0x0F4EA4 move.w d0,-$722a(a5) */
    wr16(m, a5 - 0x7228u, 0u);                 /* 0x0F4EA8 move.w d0,-$7228(a5) */
    wr8(m, a5 - 0x722Cu, (uint8_t)(rd8(m, a5 - 0x722Cu) | 0x01u)); /* 0x0F4EAC bset.b #0 */
    wr8(m, a5 - 0x722Cu, (uint8_t)(rd8(m, a5 - 0x722Cu) | 0x02u)); /* 0x0F4EB2 bset.b #1 */
    push_word(m, r, 0x03FFu);                  /* 0x0F4EB8 move.w #$3ff,-(a7) */
    push_long(m, r, 0x000F4EC0u);              /* 0x0F4EBC bsr.w 0x0F4C1C */
    Bb_0F4C1C(m, r);
    r->a[7] += 2u;                             /* 0x0F4EC0 addq.l #2,a7 */
    push_word(m, r, 0x03FEu);                  /* 0x0F4EC2 move.w #$3fe,-(a7) */
    push_long(m, r, 0x000F4ECAu);              /* 0x0F4EC6 bsr.w 0x0F4C1C */
    Bb_0F4C1C(m, r);
    r->a[7] += 2u;                             /* 0x0F4ECA addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4ECC move.b #$e0,-(a7) */
    wr8(m, r->a[7], 0xE0u);
    push_long(m, r, 0x000F4ED4u);              /* 0x0F4ED0 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4ED4 addq.l #2,a7 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x000FFFFEu); /* 0x0F4ED6/DC */
    push_word(m, r, 0x0001u);                  /* 0x0F4EDE move.w #1,-(a7) */
    push_long(m, r, r->d[0]);                  /* 0x0F4EE2 move.l d0,-(a7) */
    push_long(m, r, 0x000F4EE8u);              /* 0x0F4EE4 bsr.w 0x0F4F30 */
    s0F4F30(m, r);
    r->a[7] += 6u;                             /* 0x0F4EE8 addq.l #6,a7 */
    r->a[7] -= 2u;                             /* 0x0F4EEA move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4EF2u);              /* 0x0F4EEE bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4EF2 addq.l #2,a7 */
    r->a[7] += 4u;                             /* 0x0F4EF4 rts */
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
