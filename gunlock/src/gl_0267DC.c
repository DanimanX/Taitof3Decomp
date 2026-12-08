/* ROM 0x0267DC: (re)arm the level banner: clear the 5-row, 1-word column at
 * 0x61C202 (0x61C882 for player 2) plus the two cells below it, reset the
 * banner counters at a4+0xCA, print the 0x2690A string and the "LEVEL" line,
 * and re-arm the object at 0x26838. */
#include "gl_auto.h"

/* 0x001D58 (no capture reaches it on its own): print the zero-terminated byte
 * string at the return address into the tilemap column at A0 and rewrite the
 * return address to the aligned address past the string. */
static void sub_001D58(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t str)
{
    uint32_t a1 = str;

    for (;;) {
        uint8_t c = rd8(m, a1);                    /* 0x001D5A move.b (a1)+,d1 */
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u) {                             /* 0x001D5C beq 0x1d66 */
            break;
        }
        wr16(m, a0, (uint16_t)r->d[1]);            /* 0x001D5E move.w d1,(a0) */
        a0 += 0x80u;                               /* 0x001D60 lea $80(a0),a0 */
    }
    r->d[0] = a1;                                  /* 0x001D66 move.l a1,d0 */
    r->d[0] = r->d[0] + 1u;                        /* 0x001D68 addq.l #1,d0 */
    r->d[0] &= 0xFFFFFFFEu;                        /* 0x001D6A bclr.l #0,d0 */
    wr32(m, r->a[7], r->d[0]);                     /* 0x001D6E move.l d0,(a7) */
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x002922 (no capture reaches it on its own): clear D0 rows of D1 words
 * below A0+2 with the strip stride 0x80, saving D7 and the two counters. */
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
        r->d[0] = (r->d[0] & 0xFFFF0000u) | n0;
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

/* 0x001D72 (no capture reaches it on its own): tile string printer. */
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

/* 0x0268BE: print the 0x2690A tile string at 0x61C204 / 0x61C904. */
static void sub_0268BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4) != 0u) {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6400u;
        r->a[0] = 0x0061C904u;
        wr16(m, r->a[0] - 0x100u, 0u);
        wr16(m, r->a[0] - 0x80u, 0u);
        r->a[1] = 0x0002690Au;
        push_long(m, r, 0x00026904u);
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE4E6u);
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6200u;
        r->a[0] = 0x0061C204u;
        r->a[1] = 0x0002690Au;
        push_long(m, r, 0x000268D8u);
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE2E6u);
        wr16(m, r->a[0] + 0x80u, 0u);
        wr16(m, r->a[0] + 0x100u, 0u);
    }
    r->a[7] += 4u;
}

/* 0x026788: every 4th call of its 1..8 cycle, print "LEVEL" and the level
 * number byte at a4+0x82 with 0x24E6. */
static int sub_026788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint8_t b;

    b = (uint8_t)(rd8(m, a4 + 0x00CAu) + 1u);      /* 0x026788..0x02678C */
    b = (uint8_t)(b & 7u);                         /* 0x02678E andi.b #7,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x00CAu, b);                       /* 0x026792 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(b & 3u);
    if ((b & 3u) != 0u) {                          /* 0x02679A beq 0x2679e */
        r->a[7] = sp + 4u;
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;   /* 0x02679E */
    if ((rd8(m, a4 + 0x00CAu) & 0x04u) != 0u) {    /* 0x0267A2 btst.b #2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6800u;
    }
    a0 = 0x0061C200u;
    if (rd16(m, a4) != 0u) {
        a0 = 0x0061C880u;
    }
    r->a[7] = sp - 4u;                             /* 0x0267BE jsr $1d58 */
    wr32(m, r->a[7], 0x000267C4u);
    sub_001D58(m, r, a0, 0x000267C4u);
    r->a[7] = sp;
    r->a[0] = r->a[0] + 2u;                        /* 0x0267CA addq.l #2,a0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0082u); /* 0x0267CC */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u); /* 0x0267D0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x0267D2 */
    push_long(m, r, 0x000267DAu);                  /* 0x0267D4 jsr $24e6 */
    if (Gl_0024E6(m, r) < 0) {
        return -1;
    }
    r->a[7] = sp + 4u;                             /* 0x0267DA rts */
    return 0;
}

int Gl_0267DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a4) != 0u) {                       /* 0x0267DC tst.w (a4) ; bne 0x267f8 */
        a0 = 0x0061C882u;                          /* 0x0267F8 lea $61c882,a0 */
        wr16(m, a0 - 0x80u, 0u);                   /* 0x0267FE clr.w -$80(a0) */
        wr16(m, a0 - 0x7Eu, 0u);                   /* 0x026802 clr.w -$7e(a0) */
    } else {
        a0 = 0x0061C202u;                          /* 0x0267E0 lea $61c202,a0 */
        wr16(m, a0 + 0x380u, 0u);                  /* 0x0267E6 clr.w $380(a0) */
        wr16(m, a0 + 0x37Eu, 0u);                  /* 0x0267EA clr.w $37e(a0) */
    }
    r->d[0] = 5u;                                  /* 0x0267EE moveq #$5,d0 */
    r->d[1] = 1u;                                  /* 0x0267F0 moveq #$1,d1 */
    push_long(m, r, 0x000267F6u);                  /* 0x0267F2 / 0x02680A jsr $2922 */
    sub_002922(m, r, a0);
    /* 0x0267F6 bra $2680e joins here */

    wr8(m, a4 + 0x00CAu, 0xFFu);                   /* 0x02680E move.b #$ff,$ca(a4) */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {       /* 0x026814 tst.b -$5d1c(a5) ; bmi */
        if (rd16(m, a5 - 0x5CEEu) == 3u) {         /* 0x02681A cmpi.w #$3,-$5cee(a5) */
            wr16(m, a5 - 0x346Au, 0x0500u);        /* 0x026822 move.w #$500,-$346a(a5) */
        }
    }
    push_long(m, r, 0x0002682Cu);                  /* 0x026828 jsr $268be(pc) */
    sub_0268BE(m, r);
    push_long(m, r, 0x00026830u);                  /* 0x02682C jsr $26788(pc) */
    if (sub_026788(m, r) < 0) {
        return -1;
    }
    wr32(m, a4 + 0x00C0u, 0x00026838u);            /* 0x026830 move.l #$26838,$c0(a4) */
    r->a[7] = sp + 4u;                             /* 0x026838 rts */
    return 0;
}
