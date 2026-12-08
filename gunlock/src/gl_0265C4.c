/* ROM 0x0265C4: (re)initialise the "LEVEL" banner object on the text layer:
 * clears an 8x2 block at 0x61C202 (0x61C802 for player 2), arms the 8-step
 * counters at a4+0xC8/a4+0xC9, prints the 0x2690A tile string, then draws the
 * two stage tiles selected by a4+0xCA with 0x2EC78.  Only the first pass of the
 * two counters is taken by the captures. */
#include "gl_auto.h"

/* 0x001D72 (no capture reaches it on its own): print the zero-terminated byte
 * string at A1 into the tilemap column at A0, one word per 0x80 step. */
static void sub_001D72(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t str)
{
    uint32_t a1 = str;

    for (;;) {
        uint8_t c = rd8(m, a1);                    /* 0x001D72 move.b (a1)+,d1 */
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u) {                             /* 0x001D74 beq 0x1d7e */
            break;
        }
        wr16(m, a0, (uint16_t)r->d[1]);            /* 0x001D76 move.w d1,(a0) */
        a0 += 0x80u;                               /* 0x001D78 lea $80(a0),a0 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x001D7E rts */
}

/* 0x002922 (no capture reaches it on its own): clear D0 rows of D1 words at
 * A0+2 with the strip stride 0x80, saving D7, D0's and D1's low words. */
static void sub_002922(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t n1, n0;

    push_word(m, r, (uint16_t)r->d[7]);            /* 0x002922 move.w d7,-(a7) */
    r->d[7] &= 0xFFFF0000u;                        /* 0x002924 clr.w d7 */
    n1 = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);     /* 0x002926 subq.w #1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | n1;
    n0 = (uint16_t)((r->d[0] & 0xFFFFu) - 1u);     /* 0x002928 subq.w #1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | n0;
    a0 += 2u;                                      /* 0x00292A addq.l #2,a0 */

    for (;;) {
        uint16_t c = n1;
        push_long(m, r, a0);                       /* 0x00292C move.l a0,-(a7) */
        push_word(m, r, n1);                       /* 0x00292E move.w d1,-(a7) */
        for (;;) {
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[7]);        /* 0x002930 move.w d7,-(a0) */
            c = (uint16_t)(c - 1u);                /* 0x002932 dbra d1 */
            if (c == 0xFFFFu) {
                break;
            }
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x002936 move.w (a7)+,d1 */
        r->a[7] += 2u;
        a0 = rd32(m, r->a[7]);                     /* 0x002938 movea.l (a7)+,a0 */
        r->a[7] += 4u;
        a0 += 0x80u;                               /* 0x00293A lea $80(a0),a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | n0;    /* dbra d0 keeps the low word */
        n0 = (uint16_t)(n0 - 1u);                  /* 0x00293E dbra d0 */
        if (n0 == 0xFFFFu) {
            break;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x002942 move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x002944 rts */
}

/* 0x0268BE: print the 0x2690A tile string at 0x61C204 (0x61C904, clearing the
 * two words above, for player 2) and cap it with 0xE2E6 (0xE4E6). */
static void sub_0268BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4) != 0u) {                       /* 0x0268BE tst.w (a4) ; bne */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6400u;   /* 0x0268E6 move.w #$6400,d1 */
        r->a[0] = 0x0061C904u;                     /* 0x0268EA lea $61c904,a0 */
        wr16(m, r->a[0] - 0x100u, 0u);             /* 0x0268F0 clr.w -$100(a0) */
        wr16(m, r->a[0] - 0x80u, 0u);              /* 0x0268F4 clr.w -$80(a0) */
        push_long(m, r, 0x00026904u);              /* 0x0268FE jsr $1d72 */
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE4E6u);                 /* 0x026904 move.w #$e4e6,(a0) */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6200u;   /* 0x0268C2 move.w #$6200,d1 */
        r->a[0] = 0x0061C204u;                     /* 0x0268C6 lea $61c204,a0 */
        r->a[1] = 0x0002690Au;                     /* 0x0268CC movea.l #$2690a,a1 */
        push_long(m, r, 0x000268D8u);              /* 0x0268D2 jsr $1d72 */
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE2E6u);                 /* 0x0268D8 move.w #$e2e6,(a0) */
        wr16(m, r->a[0] + 0x80u, 0u);              /* 0x0268DC clr.w $80(a0) */
        wr16(m, r->a[0] + 0x100u, 0u);             /* 0x0268E0 clr.w $100(a0) */
    }
    /* 0x0268E4 / 0x026908 rts */
    r->a[7] += 4u;
}

int Gl_0265C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, a3, a2;
    uint16_t w;

    a0 = 0x0061C202u;                              /* 0x0265C4 lea $61c202,a0 */
    if (rd16(m, a4) != 0u) {                       /* 0x0265CA tst.w (a4) */
        a0 = 0x0061C802u;                          /* 0x0265CE lea $61c802,a0 */
    }
    r->d[0] = 8u;                                  /* 0x0265D4 moveq #$8,d0 */
    r->d[1] = 2u;                                  /* 0x0265D6 moveq #$2,d1 */
    push_long(m, r, 0x000265DCu);                  /* 0x0265D8 jsr $2922.w */
    sub_002922(m, r, a0);

    wr8(m, a4 + 0x00C8u, 8u);                      /* 0x0265DC move.b #$8,$c8(a4) */
    wr16(m, a4 + 0x00CAu, 0u);                     /* 0x0265E2 clr.w $ca(a4) */
    wr8(m, a4 + 0x00CFu, 0u);                      /* 0x0265E6 clr.b $cf(a4) */

    w = (uint16_t)(rd8(m, a4 + 0x00C8u) - 1u);     /* 0x0265EA subq.b #1,$c8(a4) */
    wr8(m, a4 + 0x00C8u, (uint8_t)w);
    if ((int8_t)w < 0) {                           /* 0x0265EE bmi $26222 */
        /* leaves through the shared code at 0x26222 (another routine): no
         * capture reaches it yet, not counted */
        r->a[0] = a0;
        r->a[7] = sp + 4u;
        return -1;
    }

    push_long(m, r, 0x000265F6u);                  /* 0x0265F2 jsr $268be(pc) */
    sub_0268BE(m, r);

    wr8(m, a4 + 0x00C9u, 8u);                      /* 0x0265F6 move.b #$8,$c9(a4) */
    wr32(m, a4 + 0x00C0u, 0x00026604u);            /* 0x0265FC move.l #$26604,$c0(a4) */

    w = (uint16_t)(rd8(m, a4 + 0x00C9u) - 1u);     /* 0x026604 subq.b #1,$c9(a4) */
    wr8(m, a4 + 0x00C9u, (uint8_t)w);
    if ((int8_t)w < 0) {                           /* 0x026608 bpl $2663c */
        /* 0x02660A..0x02663A: re-entry state, no capture reaches it yet, not counted */
        a0 = 0x0061C204u;                          /* 0x02660A lea $61c204,a0 */
        if (rd16(m, a4) != 0u) {                   /* 0x026610 tst.w (a4) */
            a0 = 0x0061C804u;                      /* 0x026614 lea $61c804,a0 */
        }
        r->a[1] = 0x00026910u;                     /* 0x02661A movea.l #$26910,a1 */
        push_long(m, r, 0x00026626u);              /* 0x026620 jsr $1d72 */
        sub_001D72(m, r, a0, 0x00026910u);
        wr8(m, a4 + 0x00C9u, 8u);                  /* 0x026626 move.b #$8,$c9(a4) */
        wr32(m, a4 + 0x00C0u, 0x00026634u);        /* 0x02662C move.l #$26634,$c0(a4) */
        w = (uint16_t)(rd8(m, a4 + 0x00C9u) - 1u); /* 0x026634 subq.b #1,$c9(a4) */
        wr8(m, a4 + 0x00C9u, (uint8_t)w);
        if ((int8_t)w < 0) {                       /* 0x026638 bpl $2663c */
            /* 0x02663A bra $265ea: no capture reaches it yet, not counted */
            r->a[7] = sp + 4u;
            return -1;
        }
    }

    /* 0x02663C: draw the stage tile pair */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x00CAu) + 1u); /* 0x02663C..0x026640 */
    wr16(m, a4 + 0x00CAu, (uint16_t)r->d[5]);      /* 0x026642 move.w d5,$ca(a4) */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 2); /* 0x026646 lsr.w #2,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] & 7u); /* 0x026648 andi.w #7,d5 */

    a3 = 0x000266D8u;                              /* 0x02664C lea $266d8(pc),a3 */
    a2 = 0x000266E0u;                              /* 0x026650 lea $266e0(pc),a2 */
    if (rd16(m, a4) != 0u) {                       /* 0x026654 tst.w (a4) */
        a3 += 4u;                                  /* 0x026658 addq.l #4,a3 */
        a2 += 4u;                                  /* 0x02665A addq.l #4,a2 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a3); /* 0x02665C move.w (a3)+,d0 */
    a3 += 2u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFF68u;   /* 0x02665E move.w #$ff68,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 2u;        /* 0x026662 move.w #$2,d2 */
    r->d[3] = 8u;                                  /* 0x026666 moveq #$8,d3 */
    r->a[0] = 0x000C0166u;                         /* 0x026668 lea $c0166,a0 */
    push_long(m, r, 0x00026674u);                  /* 0x02666E jsr $2ec78 */
    if (Gl_02EC78(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0061C002u;                         /* 0x026674 lea $61c002,a0 */
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* 0x02667A adda.w (a2)+,a0 */
    a2 += 2u;
    wr16(m, a0, 0x62F4u);                          /* 0x02667C move.w #$62f4,(a0) */
    wr16(m, a0 + 0x80u, 0xE2F4u);                  /* 0x026680 move.w #$e2f4,$80(a0) */
    wr16(m, a0 - 2u, 0x63F4u);                     /* 0x026686 move.w #$63f4,-$2(a0) */
    wr16(m, a0 + 0x7Eu, 0xE3F4u);                  /* 0x02668C move.w #$e3f4,$7e(a0) */

    if (rd8(m, a4 + 0x0083u) != 2u) {              /* 0x026692 cmpi.b #$2,$83(a4) */
        r->a[0] = a0;
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[7] = sp + 4u;                         /* 0x0266D6 rts */
        return 0;
    }

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 4u); /* 0x02669A addq.b #4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] & 7u);          /* 0x02669C andi.w #7,d5 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a3); /* 0x0266A0 move.w (a3),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFF68u;   /* 0x0266A2 move.w #$ff68,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 2u;        /* 0x0266A6 move.w #$2,d2 */
    r->d[3] = 8u;                                  /* 0x0266AA moveq #$8,d3 */
    r->a[0] = 0x000C0166u;                         /* 0x0266AC lea $c0166,a0 */
    push_long(m, r, 0x000266B8u);                  /* 0x0266B2 jsr $2ec78 */
    if (Gl_02EC78(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0061C002u;                         /* 0x0266B8 lea $61c002,a0 */
    a0 = r->a[0] + (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* 0x0266BE adda.w (a2),a0 */
    wr16(m, a0, 0x62F4u);                          /* 0x0266C0 move.w #$62f4,(a0) */
    wr16(m, a0 + 0x80u, 0xE2F4u);                  /* 0x0266C4 move.w #$e2f4,$80(a0) */
    wr16(m, a0 - 2u, 0x63F4u);                     /* 0x0266CA move.w #$63f4,-$2(a0) */
    wr16(m, a0 + 0x7Eu, 0xE3F4u);                  /* 0x0266D0 move.w #$e3f4,$7e(a0) */

    r->a[0] = a0;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                             /* 0x0266D6 rts */
    return 0;
}
