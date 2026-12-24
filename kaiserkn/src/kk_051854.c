/* ROM 0x051854: set text position (X=10, Y=A1+2, delay=0) and draw/clear string A1+4 via 0x051984. */
#include "kk_auto.h"

/* ROM 0x051A14: delay loop (no-op when A5+0x6310 == 0). */
static int helper_051A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    push_long(m, r, r->d[0]);                                      /* 0x051A14 movem.l d0,-(a7) */
    d0w = rd16(m, r->a[5] + 0x6310u);                              /* 0x051A18 move.w $6310(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x051A1C..0x051A1E tst.w d0 ; beq.w $51a34 */
        /* 0x051A22 (not counted: impossible, $6310 was just cleared) */
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x051A34 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x051A38 rts */
    return 0;
}

/* ROM 0x051984: draw null-terminated string A0 or clear A5+0x6314 words in tilemap at 0x61CECE. */
static int helper_051984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t d1;
    uint32_t a0 = r->a[0];
    uint32_t a1;
    int rc;

    r->a[7] -= 16u;                                                /* 0x051984 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x051988 move.b #$ff,$6313(a5) */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x630Cu));                 /* 0x05198E move.w $630c(a5),d0 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x630Eu));                 /* 0x051992 move.w $630e(a5),d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));              /* 0x051996 lsl.w #$1,d0 */
    d1 = (uint32_t)((int32_t)(int16_t)d1 * 0x80);                  /* 0x051998 muls.w #$80,d1 */
    a1 = 0x0061CECEu;                                              /* 0x05199C movea.l #$61cece,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d0;                          /* 0x0519A2 suba.w d0,a1 */
    a1 -= (uint32_t)(int32_t)(int16_t)d1;                          /* 0x0519A4 suba.w d1,a1 */

    if ((int16_t)rd16(m, a5 + 0x6314u) < 0) {                      /* 0x0519A6..0x0519AA tst.w $6314(a5) ; bpl.w $519e8 */
        uint8_t attr = (uint8_t)((rd8(m, a5 + 0x6312u) & 0x7Eu) | 0x81u); /* 0x0519AE..0x0519BC */

        d0 = (uint32_t)attr;
        for (;;) {
            wr8(m, a1, attr);                                      /* 0x0519C0 move.b d0,(a1) */
            wr8(m, a1 + 1u, rd8(m, a0));                           /* 0x0519C2 move.b (a0)+,$1(a1) */
            a0 += 1u;
            if (rd8(m, a0) == 0u) {                                /* 0x0519C6..0x0519C8 tst.b (a0) ; beq.w $519dc */
                break;
            }
            a1 -= 2u;                                              /* 0x0519CC adda.w #$fffe,a1 */
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            push_long(m, r, 0x000519D6u);                          /* 0x0519D0 jsr $51a14.l */
            rc = helper_051A14(m, r);
            if (rc < 0) {
                return rc;
            }
            d0 = r->d[0];
        }
    } else {
        uint16_t cnt = rd16(m, a5 + 0x6314u);                      /* 0x0519E8 move.w $6314(a5),d0 */

        d0 = set_word(d0, cnt);
        while (cnt != 0u) {                                        /* 0x0519EC..0x0519EE tst.w d0 ; beq.w $51a08 */
            wr16(m, a1, 0u);                                       /* 0x0519F2 move.w #$0,(a1) */
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            push_long(m, r, 0x000519FCu);                          /* 0x0519F6 jsr $51a14.l */
            rc = helper_051A14(m, r);
            if (rc < 0) {
                return rc;
            }
            cnt = (uint16_t)(cnt - 1u);                            /* 0x0519FC subq.w #$1,d0 */
            d0 = set_word(r->d[0], cnt);
            a1 -= 2u;                                              /* 0x0519FE adda.w #$fffe,a1 */
        }
        wr16(m, a5 + 0x6314u, 0xFFFFu);                            /* 0x051A08 move.w #$ffff,$6314(a5) */
    }

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x0519DC move.b #$ff,$6313(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0519E2 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                 /* 0x0519E6 rts */
    return 0;
}

int Kk_051854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    int rc;

    if (r->pc == 0x051874u) goto L_051874;
    push_long(m, r, r->a[0]);                                      /* 0x051854 movem.l a0,-(a7) */
    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x051858 move.w #$a,$630c(a5) */
    wr16(m, a5 + 0x630Eu, rd16(m, a1 + 2u));                       /* 0x05185E move.w $2(a1),$630e(a5) */
    wr16(m, a5 + 0x6310u, 0x0000u);                                /* 0x051864 move.w #$0,$6310(a5) */
    r->a[0] = rd32(m, a1 + 4u);                                    /* 0x05186A movea.l $4(a1),a0 */
    push_long(m, r, 0x00051874u);                                  /* 0x05186E jsr $51984.l */
    rc = helper_051984(m, r);
    if (rc < 0) {
        return rc;
    }
L_051874:
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x051874 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x051878 rts */
    return 0;
}
