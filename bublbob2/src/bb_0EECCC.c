/* ROM 0x0EECCC: sprite list builder. 0x0EEF74 first sorts the display list
 * at A5-0x7814 (longs: object offset from A5 : priority word) by priority
 * (0x0EEFC4, quicksort + insertion sort). Then for each of the A5-0x73A4
 * entries: the object at A5+offset (flags (A2), position A2+6/A2+0xA, zoom
 * A2+0x10, colour A2+0xE, frame A2+4) selects a frame description through
 * the bank table 0x0EECBC (frame bits 15-13 bank, 12-0 index); each part of
 * it (D7 parts) becomes 16-byte sprite RAM records written downwards from
 * *(A5-0x7394), A5-0x73A2 counting the free records: a single sprite, or a
 * block of tiles (layout table 0x0EF578 by width/height) in one of four
 * flip orders (attribute bits 9-8). Returns when the list or the record
 * budget runs out. */
#include "bb_auto.h"

/* 68k word helpers */
#define LO(x)        ((uint16_t)(x))
#define SETW(r, w)   ((r) = ((r) & 0xFFFF0000u) | (uint16_t)(w))
#define SETB(r, b)   ((r) = ((r) & 0xFFFFFF00u) | (uint8_t)(b))

static void push32(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }
static uint32_t pop32(const f3mem_t *m, f3regs_t *r) { uint32_t v = rd32(m, r->a[7]); r->a[7] += 4u; return v; }

/* ROM 0x0EEFC4: sort the longs in [SP+8 .. SP+4) ... i.e. [*(A6+0xC),
 * *(A6+8)) ascending by their signed low word: quicksort on an explicit
 * stack of (lo,hi) pairs with a 0 sentinel, partitions shorter than 15
 * entries finished by insertion sort. Every register is saved/restored. */
static void h_0EEFC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[13] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], r->d[6], r->d[7],
                        r->a[0], r->a[1], r->a[2], r->a[3], r->a[4] };
    uint32_t a6, a0, a1, a2, a3, a4, d0, d1, d5;
    int i;

    push32(m, r, r->a[6]);                      /* 0x0EEFC4 link.w a6,#0 */
    a6 = r->a[7];
    r->a[7] -= 52u;                             /* 0x0EEFC8 movem.l d0-d7/a0-a4,-(a7) */
    for (i = 0; i < 13; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);
    a3 = rd32(m, a6 + 8u);                      /* 0x0EEFCC */
    a0 = rd32(m, a6 + 0x0Cu);                   /* 0x0EEFD0 */
    push32(m, r, 0u);                           /* 0x0EEFD8 clr.l -(a7): sentinel */
    for (;;) {
        /* 0x0EEFE0 */
        d0 = a3 - a0;
        if (d0 >= 0x3Cu) {                      /* 0x0EEFE4 cmp.l d3,d0 ; bcs */
            d0 = (d0 >> 1) & 0xFFFFFFFCu;       /* 0x0EEFE8 lsr.l #1 ; and.l d2 */
            a4 = a0 + d0;                       /* 0x0EEFEC */
            d0 = rd32(m, a4);                   /* 0x0EEFF0 pivot */
            a1 = a0;
            a2 = a3;
            for (;;) {
                do {                            /* 0x0EEFFE */
                    d5 = rd32(m, a1);
                    a1 += 4u;
                } while ((int16_t)LO(d0) > (int16_t)LO(d5)); /* cmp.w d5,d0 ; bgt */
                do {                            /* 0x0EF004 */
                    a2 -= 4u;
                    d5 = rd32(m, a2);
                } while ((int16_t)LO(d0) < (int16_t)LO(d5)); /* blt */
                if (a2 < a1)                    /* 0x0EF00A cmpa.l a1,a2 ; bcc */
                    break;
                a1 -= 4u;                       /* 0x0EEFF8 swap the pair */
                d1 = rd32(m, a1);
                wr32(m, a1, rd32(m, a2));
                a1 += 4u;
                wr32(m, a2, d1);
            }
            a1 -= 4u;                           /* 0x0EF00E */
            if (a1 < a4) {                      /* 0x0EF010 cmpa.l a4,a1 ; bcc */
                push32(m, r, a3);               /* 0x0EF014 movem.l a1/a3,-(a7) */
                push32(m, r, a1);
                a3 = a1;
            } else {
                push32(m, r, a1);               /* 0x0EF01C movem.l a0-a1,-(a7) */
                push32(m, r, a0);
                a0 = a1;
            }
            continue;
        }
        /* 0x0EF024 insertion sort of [a0, a3) */
        a2 = a3 - 4u;
        for (;;) {
            a1 = a2;                            /* 0x0EF03E */
            a2 -= 4u;
            d0 = rd32(m, a2);
            if (a2 < a0)                        /* 0x0EF042 cmpa.l a0,a2 ; bcc */
                break;
            for (;;) {                          /* 0x0EF02A */
                d1 = rd32(m, a1);
                a1 += 4u;
                if ((int16_t)LO(d0) <= (int16_t)LO(d1)) /* cmp.w d1,d0 ; ble */
                    break;
                wr32(m, a1 - 8u, d1);           /* 0x0EF030 */
                if (a1 >= a3) {                 /* 0x0EF034 cmpa.l a3,a1 ; bcs */
                    a1 += 4u;                   /* 0x0EF038 */
                    break;
                }
            }
            wr32(m, a1 - 8u, d0);               /* 0x0EF03A */
        }
        d0 = pop32(m, r);                       /* 0x0EF046 move.l (a7)+,d0 */
        if (d0 == 0u)
            break;
        a0 = d0;                                /* 0x0EEFDC */
        a3 = pop32(m, r);
    }
    r->a[7] += 52u;                             /* 0x0EF04C movem.l (a7)+ restores */
    r->a[6] = pop32(m, r);                      /* 0x0EF050 unlk a6 */
    r->a[7] += 4u;                              /* 0x0EF052 rts */
}

/* ROM 0x0EEF74: when sorting is enabled (byte A5-0x7398) and the list is not
 * empty, clear A5-0x7818 and sort [A5-0x7814, A0) with 0x0EEFC4. */
static void h_0EEF74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    SETB(r->d[0], rd8(m, a5 - 0x7398u));        /* 0x0EEF74 move.b -$7398(a5),d0 */
    if ((uint8_t)r->d[0] != 0u && rd16(m, a5 - 0x73A4u) != 0u) { /* beq ; tst.w ; beq */
        wr32(m, a5 - 0x7818u, 0u);              /* 0x0EEF80 clr.l */
        push32(m, r, a5 - 0x7814u);             /* 0x0EEF84 pea */
        push32(m, r, r->a[0]);                  /* 0x0EEF88 pea (a0) */
        push_long(m, r, 0x000EEF8Eu);           /* 0x0EEF8A bsr.w 0x0EEFC4 */
        h_0EEFC4(m, r);
        r->a[7] += 8u;                          /* 0x0EEF8E addq.l #8,a7 */
    }
    r->a[7] += 4u;                              /* 0x0EEF90 rts */
}

int Bb_0EECCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a1, a2, a3, a4, a6;
    uint16_t w;

    push_long(m, r, 0x000EECD0u);               /* 0x0EECCC bsr.w 0x0EEF74 */
    h_0EEF74(m, r);
    d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
    d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
    a0 = r->a[0]; a1 = r->a[1]; a2 = r->a[2]; a4 = r->a[4]; a6 = r->a[6];
    a3 = a5 - 0x7814u;                          /* 0x0EECD0 */

next_obj:                                       /* 0x0EECD4 */
    w = (uint16_t)(rd16(m, a5 - 0x73A4u) - 1u);
    wr16(m, a5 - 0x73A4u, w);                   /* subq.w #1,-$73a4(a5) */
    if (w & 0x8000u)                            /* bmi 0x0EEF72 */
        goto done;
    d0 = rd32(m, a3);                           /* 0x0EECDC move.l (a3)+,d0 */
    a3 += 4u;
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x0EECDE swap d0 */
    a2 = a5 + (uint32_t)(int32_t)(int16_t)LO(d0); /* 0x0EECE0 lea (a5,d0.w),a2 */
    wr32(m, a5 - 0x7384u, a2);                  /* 0x0EECE4 */
    SETW(d0, rd16(m, a2 + 4u));                 /* 0x0EECE8 */
    wr16(m, a5 - 0x7380u, LO(d0));              /* 0x0EECEC */
    SETW(d1, LO(d0));                           /* 0x0EECF0 */
    d2 = (d0 >> 13) & 7u;                       /* 0x0EECF2 bfextu d0{16:3},d2 */
    SETW(d1, LO(d1) & 0x1FFFu);                 /* 0x0EECF6 */
    a4 = rd32(m, 0x000EECBCu + d2 * 4u);        /* 0x0EECFA movea.l $eecbc(pc,d2.w*4),a4 */
    a4 = rd32(m, a4 + (uint32_t)((int32_t)(int16_t)LO(d1) * 4)); /* 0x0EECFE */
    d7 = 0xFFFFFFFFu;                           /* 0x0EED02 moveq #-1,d7 */
    SETW(d7, rd16(m, a4));                      /* 0x0EED04 move.w (a4)+,d7 */
    a4 += 2u;

next_part:                                      /* 0x0EED06 */
    a1 = rd32(m, a4); a4 += 4u;
    SETW(d0, rd16(m, a4)); a4 += 2u;            /* 0x0EED08 */
    SETW(d1, rd16(m, a4)); a4 += 2u;            /* 0x0EED0A */
    SETW(d5, rd16(m, a4)); a4 += 2u;            /* 0x0EED0C */
    SETB(d3, rd8(m, a2 + 0x0Eu));               /* 0x0EED0E */
    if ((int32_t)d7 >= 0) {                     /* 0x0EED12 tst.l d7 ; bmi */
        if ((uint8_t)d3 != 0u)                  /* 0x0EED16 */
            SETB(d5, (uint8_t)d5 + (uint8_t)d3); /* 0x0EED1A add.b d3,d5 */
    } else {
        d7 &= 0x7FFFFFFFu;                      /* 0x0EED1E bclr #31,d7 */
        if ((uint8_t)d3 != 0u)
            SETB(d5, (uint8_t)d3);              /* 0x0EED26 move.b d3,d5 */
    }
    SETB(d6, rd8(m, a2));                       /* 0x0EED28 move.b (a2),d6 */
    if (d6 & 0x02u) {                           /* 0x0EED2A btst #1 */
        SETW(d0, (uint16_t)(0u - LO(d0)));      /* 0x0EED30 neg.w d0 */
        d5 ^= 1u << 9;                          /* 0x0EED32 bchg #9,d5 */
    }
    if (d6 & 0x01u) {                           /* 0x0EED36 btst #0 */
        SETW(d1, (uint16_t)(0u - LO(d1)));      /* 0x0EED3C neg.w d1 */
        d5 ^= 1u << 8;                          /* 0x0EED3E bchg #8,d5 */
        SETW(d1, LO(d1) - rd16(m, a1 + 4u));    /* 0x0EED42 */
    }
    SETW(d0, LO(d0) + rd16(m, a1 + 2u));        /* 0x0EED46 */
    SETW(d1, LO(d1) + rd16(m, a1 + 4u));        /* 0x0EED4A */
    SETW(d2, rd16(m, a2 + 0x10u));              /* 0x0EED4E zoom */
    if (d6 & 0x08u) {                           /* 0x0EED52 btst #3 */
        SETW(d6, 0u);                           /* 0x0EED58 clr.w d6 */
        SETB(d6, (uint8_t)d2);                  /* 0x0EED5A */
        if ((uint8_t)d6 != 0u) {
            SETB(d6, (uint8_t)(0u - (uint8_t)d6)); /* 0x0EED5E neg.b d6 */
            d0 = (uint32_t)((int32_t)(int16_t)LO(d0) * (int32_t)(int16_t)LO(d6)); /* 0x0EED60 muls.w */
            d0 = (uint32_t)((int32_t)d0 >> 8);  /* 0x0EED62 asr.l #8 */
        }
        SETW(d6, LO(d2));                       /* 0x0EED64 */
        SETW(d6, LO(d6) >> 8);                  /* 0x0EED66 lsr.w #8 */
        if (LO(d6) != 0u) {
            SETB(d6, (uint8_t)(0u - (uint8_t)d6)); /* 0x0EED6A */
            d1 = (uint32_t)((int32_t)(int16_t)LO(d1) * (int32_t)(int16_t)LO(d6)); /* 0x0EED6C */
            d1 = (uint32_t)((int32_t)d1 >> 8);  /* 0x0EED6E */
        }
    }
    SETW(d0, LO(d0) + rd16(m, a2 + 6u));        /* 0x0EED70 */
    SETW(d1, LO(d1) + rd16(m, a2 + 0x0Au));     /* 0x0EED74 */
    SETW(d4, rd16(m, a1 + 6u));                 /* 0x0EED78 tile count - 1 */
    if (LO(d4) == 0u) {                         /* beq 0x0EEDDA: single sprite */
        w = (uint16_t)(rd16(m, a5 - 0x73A2u) - 1u);
        wr16(m, a5 - 0x73A2u, w);               /* 0x0EEDDA subq.w #1 */
        if (w & 0x8000u)
            goto done;
        a0 = rd32(m, a5 - 0x7394u) - 0x10u;     /* 0x0EEDE2 addi.l #-16 */
        wr32(m, a5 - 0x7394u, a0);
        SETW(d0, LO(d0) & 0x0FFFu);             /* 0x0EEDEE */
        SETW(d1, LO(d1) & 0x0FFFu);             /* 0x0EEDF2 */
        SETW(d0, LO(d0) + 0x5000u);             /* 0x0EEDF6 addi.w #$5000 */
        wr16(m, a0, LO(d1));                    /* 0x0EEDFA */
        wr16(m, a0 - 2u, LO(d0));               /* 0x0EEDFC */
        wr16(m, a0 - 4u, LO(d2));               /* 0x0EEE00 */
        d4 = (d5 >> 8) & 3u;                    /* 0x0EEE04 bfextu d5{22:2},d4 */
        SETW(d4, rd16(m, 0x000EEE24u + d4 * 2u)); /* 0x0EEE08 */
        SETB(d4, (uint8_t)d5);                  /* 0x0EEE10 */
        wr16(m, a0 + 2u, LO(d4));               /* 0x0EEE12 */
        wr16(m, a0 - 6u, rd16(m, a1 + 8u));     /* 0x0EEE16 */
        goto part_done;
    }
    SETW(d4, LO(d4) + 1u);                      /* 0x0EED7E addq.w #1,d4 */
    w = (uint16_t)(rd16(m, a5 - 0x73A2u) - LO(d4));
    wr16(m, a5 - 0x73A2u, w);                   /* 0x0EED80 sub.w d4,-$73a2(a5) */
    if (w & 0x8000u)
        goto done;
    a0 = rd32(m, a5 - 0x7394u);                 /* 0x0EED88 */
    SETW(d4, (uint16_t)(LO(d4) << 4));          /* 0x0EED8C lsl.w #4 */
    a0 -= (uint32_t)(int32_t)(int16_t)LO(d4);   /* 0x0EED8E suba.w d4,a0 */
    wr32(m, a5 - 0x7394u, a0);                  /* 0x0EED90 */
    SETW(d0, LO(d0) & 0x0FFFu);                 /* 0x0EED94 */
    SETW(d1, LO(d1) & 0x0FFFu);                 /* 0x0EED98 */
    SETW(d0, LO(d0) | 0x5000u);                 /* 0x0EED9C ori.w #$5000 */
    d0 = (uint32_t)(int32_t)(int16_t)LO(d0);    /* 0x0EEDA0 ext.l d0 */
    wr16(m, a0 - 4u, LO(d2));                   /* 0x0EEDA2 */
    wr16(m, a0, LO(d1));                        /* 0x0EEDA6 */
    wr16(m, a0 - 2u, LO(d0));                   /* 0x0EEDA8 */
    SETB(d3, rd8(m, a1)); a1 += 1u;             /* 0x0EEDAC */
    SETW(d3, (uint16_t)(int16_t)(int8_t)(uint8_t)d3); /* 0x0EEDAE ext.w */
    SETB(d2, rd8(m, a1)); a1 += 1u;             /* 0x0EEDB0 */
    SETW(d2, (uint16_t)(int16_t)(int8_t)(uint8_t)d2); /* 0x0EEDB2 ext.w */
    a1 += 4u;                                   /* 0x0EEDB4 addq.w #4,a1 */
    a6 = 0x000EF578u;                           /* 0x0EEDB6 */
    SETW(d4, LO(d3));                           /* 0x0EEDBC */
    SETW(d4, (uint16_t)(LO(d4) << 6));          /* 0x0EEDBE lsl.w #6 */
    a6 += (uint32_t)(int32_t)(int16_t)LO(d4);   /* 0x0EEDC0 */
    a6 = rd32(m, a6 + (uint32_t)((int32_t)(int16_t)LO(d2) * 4)); /* 0x0EEDC2 */
    {
        uint32_t f = (d5 >> 8) & 3u;            /* 0x0EEDC6 bfexts d5{22:2},d4 */
        d4 = (f & 2u) ? (0xFFFFFFFCu | f) : f;
    }
    if (d4 == 0u) {                             /* beq 0x0EEE2C: normal order */
        SETW(d4, rd16(m, a6)); a6 += 1u;        /* 0x0EEE2C */
        SETB(d4, (uint8_t)d5);                  /* 0x0EEE30 */
        wr16(m, a0 + 2u, LO(d4));               /* 0x0EEE32 */
        SETW(d4, rd16(m, a1)); a1 += 2u;        /* 0x0EEE36 */
        wr16(m, a0 - 6u, rd16(m, a1)); a1 += 2u; /* 0x0EEE38 */
        SETW(d4, LO(d4) - 1u);                  /* 0x0EEE3C */
        a0 += 0x10u;                            /* 0x0EEE3E */
        do {
            SETW(d0, rd16(m, a6)); a6 += 1u;    /* 0x0EEE42 */
            wr16(m, a0 - 6u, rd16(m, a1)); a1 += 2u; /* 0x0EEE46 */
            wr32(m, a0, d0);                    /* 0x0EEE4A */
            a0 += 0x10u;
            SETW(d4, LO(d4) - 1u);              /* 0x0EEE50 dbra d4 */
        } while (LO(d4) != 0xFFFFu);
    } else if ((int32_t)d4 > 0) {               /* bpl 0x0EEEC8: X flipped order */
        SETW(d4, rd16(m, a6)); a6 += 1u;        /* 0x0EEEC8 */
        SETB(d4, (uint8_t)d5);                  /* 0x0EEECC */
        d4 |= 1u << 9;                          /* 0x0EEECE bset #9,d4 */
        wr16(m, a0 + 2u, LO(d4));               /* 0x0EEED2 */
        SETW(d4, rd16(m, a1)); a1 += 2u;        /* 0x0EEED6 */
        a1 = a1 + 2u + (uint32_t)((int32_t)(int16_t)LO(d3) * 2); /* 0x0EEED8 lea 2(a1,d3.w*2),a1 */
        SETW(d6, LO(d3) + 1u);                  /* 0x0EEEDC */
        SETW(d6, (uint16_t)(LO(d6) * 4u));      /* 0x0EEEE0 add.w ; add.w */
        a1 -= 2u;                               /* 0x0EEEE4 move.w -(a1),-$6(a0) */
        wr16(m, a0 - 6u, rd16(m, a1));
        a0 += 0x10u;                            /* 0x0EEEE8 */
        SETW(d1, LO(d3) - 1u);                  /* 0x0EEEEC ; 0x0EEEEE subq.w */
        if (!(LO(d1) & 0x8000u)) {              /* bmi 0x0EEF08 */
            do {
                SETW(d0, rd16(m, a6)); a6 += 1u; /* 0x0EEEF2 */
                a1 -= 2u;
                wr16(m, a0 - 6u, rd16(m, a1));  /* 0x0EEEF6 */
                d0 |= 1u << 9;                  /* 0x0EEEFA */
                wr32(m, a0, d0);                /* 0x0EEEFE */
                a0 += 0x10u;
                SETW(d1, LO(d1) - 1u);          /* 0x0EEF04 dbra d1 */
            } while (LO(d1) != 0xFFFFu);
        }
        SETW(d2, LO(d2) - 1u);                  /* 0x0EEF08 subq.w #1,d2 */
        if (!(LO(d2) & 0x8000u)) {              /* bmi 0x0EEF2A */
            do {
                a1 += (uint32_t)(int32_t)(int16_t)LO(d6); /* 0x0EEF0C adda.w d6,a1 */
                SETW(d1, LO(d3));               /* 0x0EEF0E */
                do {
                    SETW(d0, rd16(m, a6)); a6 += 1u; /* 0x0EEF10 */
                    a1 -= 2u;
                    wr16(m, a0 - 6u, rd16(m, a1)); /* 0x0EEF14 */
                    d0 |= 1u << 9;              /* 0x0EEF18 */
                    wr32(m, a0, d0);            /* 0x0EEF1C */
                    a0 += 0x10u;
                    SETW(d1, LO(d1) - 1u);      /* 0x0EEF22 dbra d1 */
                } while (LO(d1) != 0xFFFFu);
                SETW(d2, LO(d2) - 1u);          /* 0x0EEF26 dbra d2 */
            } while (LO(d2) != 0xFFFFu);
        }
    } else {
        d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d4 >> 1); /* 0x0EEDD0 lsr.b #1,d4 */
        if (((d5 >> 8) & 1u) == 0u) {           /* bcc 0x0EEE5C: Y flipped order (field 10) */
            SETW(d4, rd16(m, a6)); a6 += 1u;    /* 0x0EEE5C */
            SETB(d4, (uint8_t)d5);              /* 0x0EEE60 */
            d4 |= 1u << 8;                      /* 0x0EEE62 bset #8,d4 */
            wr16(m, a0 + 2u, LO(d4));           /* 0x0EEE66 */
            SETW(d4, rd16(m, a1)); a1 += 2u;    /* 0x0EEE6A */
            SETW(d6, LO(d4));                   /* 0x0EEE6C */
            SETW(d6, LO(d6) - LO(d3));          /* 0x0EEE6E */
            a1 += (uint32_t)((int32_t)(int16_t)LO(d6) * 2); /* 0x0EEE70 lea (a1,d6.w*2),a1 */
            SETW(d6, LO(d3) + 1u);              /* 0x0EEE74 */
            SETW(d6, (uint16_t)(LO(d6) << 2));  /* 0x0EEE78 lsl.w #2 */
            wr16(m, a0 - 6u, rd16(m, a1)); a1 += 2u; /* 0x0EEE7A */
            a0 += 0x10u;                        /* 0x0EEE7E */
            SETW(d1, LO(d3) - 1u);              /* 0x0EEE82 ; 0x0EEE84 */
            if (!(LO(d1) & 0x8000u)) {          /* bmi 0x0EEE9E */
                do {
                    SETW(d0, rd16(m, a6)); a6 += 1u; /* 0x0EEE88 */
                    wr16(m, a0 - 6u, rd16(m, a1)); a1 += 2u; /* 0x0EEE8C */
                    d0 |= 1u << 8;              /* 0x0EEE90 */
                    wr32(m, a0, d0);            /* 0x0EEE94 */
                    a0 += 0x10u;
                    SETW(d1, LO(d1) - 1u);      /* 0x0EEE9A dbra d1 */
                } while (LO(d1) != 0xFFFFu);
            }
            SETW(d2, LO(d2) - 1u);              /* 0x0EEE9E */
            if (!(LO(d2) & 0x8000u)) {          /* bmi 0x0EEEC0 */
                do {
                    a1 -= (uint32_t)(int32_t)(int16_t)LO(d6); /* 0x0EEEA2 suba.w d6,a1 */
                    SETW(d1, LO(d3));           /* 0x0EEEA4 */
                    do {
                        SETW(d0, rd16(m, a6)); a6 += 1u; /* 0x0EEEA6 */
                        wr16(m, a0 - 6u, rd16(m, a1)); a1 += 2u; /* 0x0EEEAA */
                        d0 |= 1u << 8;          /* 0x0EEEAE */
                        wr32(m, a0, d0);        /* 0x0EEEB2 */
                        a0 += 0x10u;
                        SETW(d1, LO(d1) - 1u);  /* 0x0EEEB8 dbra d1 */
                    } while (LO(d1) != 0xFFFFu);
                    SETW(d2, LO(d2) - 1u);      /* 0x0EEEBC dbra d2 */
                } while (LO(d2) != 0xFFFFu);
            }
        } else {                                /* 0x0EEF32: both flipped (field 11) */
            SETW(d4, rd16(m, a1)); a1 += 2u;    /* 0x0EEF32 */
            SETW(d6, LO(d4));                   /* 0x0EEF34 */
            SETW(d6, LO(d6) + 1u);              /* 0x0EEF36 */
            a1 += (uint32_t)((int32_t)(int16_t)LO(d6) * 2); /* 0x0EEF38 */
            a1 -= 2u;                           /* 0x0EEF3C move.w -(a1),-$6(a0) */
            wr16(m, a0 - 6u, rd16(m, a1));
            SETW(d0, rd16(m, a6)); a6 += 1u;    /* 0x0EEF40 */
            SETW(d0, LO(d0) | 0x0300u);         /* 0x0EEF44 */
            SETB(d0, (uint8_t)d5);              /* 0x0EEF48 */
            wr16(m, a0 + 2u, LO(d0));           /* 0x0EEF4A */
            a0 += 0x10u;                        /* 0x0EEF4E */
            SETW(d4, LO(d4) - 1u);              /* 0x0EEF52 */
            do {
                SETW(d0, rd16(m, a6)); a6 += 1u; /* 0x0EEF54 */
                a1 -= 2u;
                wr16(m, a0 - 6u, rd16(m, a1));  /* 0x0EEF58 */
                SETW(d0, LO(d0) | 0x0300u);     /* 0x0EEF5C */
                wr32(m, a0, d0);                /* 0x0EEF60 */
                a0 += 0x10u;
                SETW(d4, LO(d4) - 1u);          /* 0x0EEF66 dbra d4 */
            } while (LO(d4) != 0xFFFFu);
        }
    }

part_done:
    SETW(d7, LO(d7) - 1u);                      /* dbra d7,0x0EED06 */
    if (LO(d7) != 0xFFFFu)
        goto next_part;
    goto next_obj;                              /* bra 0x0EECD4 */

done:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[4] = a4; r->a[6] = a6;
    r->a[7] += 4u;                              /* 0x0EEF72 rts */
    return 0;
}
