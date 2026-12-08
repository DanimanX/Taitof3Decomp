/* ROM 0x024860: advance an object's tile/sprite state machine. Runs 0x12D4C
 * and the 0x1310A state helper; when A4+0x1C still points at 0xD49A8 it pops
 * the next script byte from (A4+0x40), takes the 8-byte entry it selects from
 * the table at ROM 0x24930, stores the entry's state pointer in A4+0x1C,
 * bumps the A4+0x44 timer by 0x6000 and spawns either the 0x3A590 (negative
 * flag, D3 = 12) or the 0x3A4A4 effect (D3 = 14) with D2 = 0x8000. */
#include "gl_auto.h"

/* 0x01310A: d0.w = A4+0x18 - A4+0x1A; below 0x40 it returns at 0x13118, else
 * it continues into the 0x1311A state machine (not translated - no capture
 * reaches it). */
static int h1310A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(rd16(m, r->a[4] + 0x18u) - rd16(m, r->a[4] + 0x1Au));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;       /* 0x01310A move.w $18(a4),d0 */
    if ((int16_t)d0w >= 0x40)                      /* 0x01310E..0x013116 */
        return -1;                                 /* 0x01311A, not translated */
    r->a[7] += 4u;                                 /* 0x013118 rts */
    return 0;
}

/* 0x03A4A4: allocate a 0x200-byte effect slot (16 at 0x419A08 going up or at
 * 0x41BA08 going down, chosen by the toggle at A5+0x620B), seed it from D3,
 * the ROM pointer table at 0x39214 + D3.w*4 and D0-D2/D4. 1 (Z=0) if found. */
static int h3A4A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                           /* 0x03A4A4 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x620Bu);            /* 0x03A4A6 not.b $620b(a5) */
    wr8(m, a5 + 0x620Bu, t);
    if ((t & 0x80u) != 0u) {                       /* 0x03A4AA bmi 0x3A4CA */
        a1 = 0x41BA08u;                            /* 0x03A4CA lea $41ba08.l,a1 */
        d7 = 0x0Fu;                                /* 0x03A4D0 move.w #$f,d7 */
        for (i = 0; i < 16; i++) {                 /* 0x03A4D4 lea -$200(a1),a1 */
            a1 -= 0x200u;
            if (rd16(m, a1) == 0u) {               /* 0x03A4D8 tst.w (a1) ; beq */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A4DC dbra */
        }
    } else {
        a1 = 0x419A08u;                            /* 0x03A4AC lea $419a08.l,a1 */
        d7 = 0x0Fu;                                /* 0x03A4B2 move.w #$f,d7 */
        for (i = 0; i < 16; i++) {
            if (rd16(m, a1) == 0u) {               /* 0x03A4B6 tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x200u;                          /* 0x03A4BA lea $200(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A4BE dbra */
        }
    }
    if (found) {
        wr16(m, a1, d3 & 0xFFFFu);                 /* 0x03A4E8 move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x39214u + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                   /* 0x03A4EA move.l tbl(pc,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A4F2 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A4F8 */
        wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A4FC */
        wr16(m, a1 + 0x34u, 0u);                   /* 0x03A500 */
        wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A504 */
        wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A508 */
        wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A50E */
    }
    d7 = rd32(m, r->a[7]);                         /* 0x03A514 move.l (a7)+,d7 */
    r->d[7] = d7;
    r->a[7] = sp + 4u;
    if (!found) {
        r->a[1] = 0u;                              /* 0x03A4C4/0x03A4E2 suba.l a1,a1 */
        return 0;
    }
    r->a[1] = a1;                                  /* 0x03A516 tst.l a1 */
    return 1;
}

int Gl_024860(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, d1, d4;
    int16_t idx;

    push_long(m, r, 0x024866u);                    /* 0x024860 jsr $12d4c.l */
    Gl_012D4C(m, r);
    push_long(m, r, 0x02486Cu);                    /* 0x024866 jsr $1310a.l */
    if (h1310A(m, r) < 0) return -1;

    if (rd32(m, a4 + 0x1Cu) != 0x000D49A8u) {      /* 0x02486C cmpi.l #$d49a8 ; 0x024878 bne */
        r->a[7] = sp + 4u;
        return 0;
    }
    a0 = rd32(m, a4 + 0x40u);                      /* 0x02487A movea.l $40(a4),a0 */
    r->d[0] = 0u;                                  /* 0x02487E moveq #0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd8(m, a0); /* 0x024880 move.b (a0)+,d0 */
    a0 += 1u;
    wr32(m, a4 + 0x40u, a0);                       /* 0x024882 move.l a0,$40(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + (r->d[0] & 0xFFFFu));
                                                   /* 0x024886 add.w d0,d0 */
    idx = (int16_t)(r->d[0] & 0xFFFFu);
    a0 = 0x00024930u + (uint32_t)(int32_t)idx * 4u; /* 0x024888 lea $a6(pc,d0.w*4),a0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a0));              /* 0x02488E move.l (a0)+,$1c(a4) */
    a0 += 4u;
    d1 = rd32(m, a4 + 0x44u) + 0x00006000u;        /* 0x024892..0x024896 */
    wr32(m, a4 + 0x44u, d1);                       /* 0x02489C move.l d1,$44(a4) */
    r->d[1] = d1;
    d4 = rd32(m, a0);                              /* 0x0248A0 move.l (a0)+,d4 */
    r->d[4] = d4;
    if ((int32_t)d4 < 0) {                         /* 0x0248A2 bmi 0x248CC */
        r->d[0] = 0u;                              /* 0x0248A8 moveq #0,d0 */
        r->d[2] = 0x00008000u;                     /* 0x0248AA move.l #$8000,d2 */
        r->d[3] = 12u;                             /* 0x0248B0 moveq #$c,d3 */
        r->d[4] = 0u;                              /* 0x0248B2 moveq #0,d4 */
        push_long(m, r, 0x0248BAu);                /* 0x0248B4 jsr $3a590.l */
        Gl_03A590(m, r);
        r->a[7] = sp + 4u;
        return 0;
    }
    if ((d4 & 0x80u) == 0u) {                      /* 0x0248A4 tst.b d4 ; 0x0248A6 bpl */
        r->d[0] = 0u;                              /* 0x0248BC moveq #0,d0 */
        r->d[2] = 0x00008000u;                     /* 0x0248BE move.l #$8000,d2 */
        r->d[3] = 14u;                             /* 0x0248C4 moveq #$e,d3 */
        push_long(m, r, 0x0248CCu);                /* 0x0248C6 jsr $3a4a4.l */
        if (h3A4A4(m, r) < 0) return -1;
        r->a[7] = sp + 4u;
        return 0;
    }
    r->d[0] = 0u;                                  /* 0x0248A8 moveq #0,d0 */
    r->d[2] = 0x00008000u;                         /* 0x0248AA move.l #$8000,d2 */
    r->d[3] = 12u;                                 /* 0x0248B0 moveq #$c,d3 */
    r->d[4] = 0u;                                  /* 0x0248B2 moveq #0,d4 */
    push_long(m, r, 0x0248BAu);                    /* 0x0248B4 jsr $3a590.l */
    Gl_03A590(m, r);
    r->a[7] = sp + 4u;                             /* 0x0248BA bra 0x248CC */
    return 0;
}
