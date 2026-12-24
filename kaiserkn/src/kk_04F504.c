/* ROM 0x04F504: finish the wipe fill on the four tilemap columns, then run the scripted line-scroll task (table at 0x04F436). */
#include "kk_auto.h"

int Kk_04F504(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w, d4w;

    switch (r->pc) {
    case 0x04F52Au: goto L_04F52A;
    case 0x04F504u:
        goto L_04F504;
    case 0x04F54Cu:
        goto L_04F54C;
    case 0x04F562u:
        goto L_04F562;
    default:
        return -1;
    }

L_04F504:
    d4w = (uint16_t)((uint16_t)r->d[4] & 0xFF5Du);                 /* 0x04F504 andi.w #$ff5d,d4 */
    d1w = (uint16_t)r->d[1];
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];
    d0w = 0x00DFu;                                                 /* 0x04F508 move.w #$df,d0 */
    do {
        wr16(m, r->a[1], d1w); r->a[1] += 2u;                      /* 0x04F50C move.w d1,(a1)+ */
        wr16(m, r->a[2], d2w); r->a[2] += 2u;                      /* 0x04F50E move.w d2,(a2)+ */
        d3w = (uint16_t)(rd16(m, r->a[3]) | 0x4000u);              /* 0x04F510 move.w (a3),d3 ; 0x04F512 ori.w */
        wr16(m, r->a[3], d3w); r->a[3] += 2u;                      /* 0x04F516 move.w d3,(a3)+ */
        wr16(m, r->a[4], d4w); r->a[4] += 2u;                      /* 0x04F518 move.w d4,(a4)+ */
    } while (d0w-- != 0u);                                         /* 0x04F51A dbra d0,$4f50c */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);

    push_word(m, r, 0x01ECu);                                      /* 0x04F51E move.w #$1ec,-(a7) */
    push_long(m, r, 0x0004F528u);                                  /* 0x04F522 jsr $96d0a.l */
    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 &&                       /* 0x096D0A tst.b ; bmi */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                    /* 0x096D10 btst #6 ; bne */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
    } else if (Kk_096D1A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x04F528 addq.l #$2,a7 */
L_04F52A:
    r->a[0] = 0x0004F436u;                                         /* 0x04F52A lea.l $4f436(pc),a0 */
    r->d[2] = 0u;                                                  /* 0x04F52E moveq #$0,d2 */
    r->d[3] = set_word(r->d[3], 0x0100u);                          /* 0x04F530 move.w #$100,d3 */

L_04F534:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 0x00A0u));    /* 0x04F534 addi.w #$a0,d2 */
    d0w = (uint16_t)(rd16(m, r->a[0]) - 1u);                       /* 0x04F538 move.w (a0)+,d0 ; 0x04F53A subq.w */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], d0w);

L_04F53C:
    wr16(m, a5 - 0x7EE4u, (uint16_t)r->d[2]);                      /* 0x04F53C move.w d2,-$7ee4(a5) */
    wr16(m, a5 - 0x7EECu, (uint16_t)r->d[3]);                      /* 0x04F540 move.w d3,-$7eec(a5) */
    push_word(m, r, 1u);                                           /* 0x04F544 move.w #$1,-(a7) */
    push_long(m, r, 0x0004F54Cu);                                  /* 0x04F548 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04F54C:
    r->a[7] += 2u;                                                 /* 0x04F54C addq.l #$2,a7 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);                      /* 0x04F54E dbra d0,$4f53c */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu)
        goto L_04F53C;
    d0w = (uint16_t)(rd16(m, r->a[0]) - 1u);                       /* 0x04F552 move.w (a0)+,d0 ; 0x04F554 subq.w */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], d0w);

L_04F556:
    wr16(m, a5 - 0x7EECu, 0u);                                     /* 0x04F556 clr.w -$7eec(a5) */
    push_word(m, r, 1u);                                           /* 0x04F55A move.w #$1,-(a7) */
    push_long(m, r, 0x0004F562u);                                  /* 0x04F55E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04F562:
    r->a[7] += 2u;                                                 /* 0x04F562 addq.l #$2,a7 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);                      /* 0x04F564 dbra d0,$4f556 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu)
        goto L_04F556;
    if ((int16_t)rd16(m, r->a[0]) >= 0)                            /* 0x04F568 tst.w (a0) ; 0x04F56A bpl */
        goto L_04F534;
    push_long(m, r, 0x0004F570u);                                  /* 0x04F56C jsr $cfe.w (task exit) */
    r->pc = 0x000CFEu;
    return 0;
}
