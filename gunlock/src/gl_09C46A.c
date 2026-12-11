/* ROM 0x09C46A: initialize a background particle spawner object (X=0, Z=0x120000,
 * timer=0, handler=0x09C486) and run its per-frame scroll/spawn step. */
#include "gl_auto.h"

/* ROM 0x03A51A: allocate a 0x80-byte slot from 0x418A08 forward or 0x419A08
 * backward (bit 7 of A5+0x620A), initialize it with type D3, handler table
 * 0x039434[D3], D0-D2, D4; A1 = slot or 0. */
static int sGl_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d7w;
    uint8_t nb;

    push_long(m, r, r->d[7]);                                  /* 0x03A51A move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);                       /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {                                  /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00419A08u;                                      /* 0x03A540 lea.l $419a08.l,a1 */
        d7w = 0x001Fu;                                         /* 0x03A546 move.w #$1f,d7 */
        for (;;) {
            a1 -= 0x80u;                                       /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) {                           /* 0x03A54E tst.w (a1) */
                goto found;
            }
            d7w = (uint16_t)(d7w - 1u);                        /* 0x03A552 dbra d7,$3a54a */
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);                    /* 0x03A556 move.l (a7)+,d7 */
                r->a[7] += 4u;
                r->a[1] = 0u;                                  /* 0x03A558 suba.l a1,a1 */
                r->a[7] += 4u;                                 /* 0x03A55C rts */
                return 0;
            }
        }
    }

    a1 = 0x00418A08u;                                          /* 0x03A522 lea.l $418a08.l,a1 */
    d7w = 0x001Fu;                                             /* 0x03A528 move.w #$1f,d7 */
    for (;;) {
        if (rd16(m, a1) == 0u) {                               /* 0x03A52C tst.w (a1) */
            goto found;
        }
        a1 += 0x80u;                                           /* 0x03A530 lea.l $80(a1),a1 */
        d7w = (uint16_t)(d7w - 1u);                            /* 0x03A534 dbra d7,$3a52c */
        if (d7w == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);                        /* 0x03A538 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->a[1] = 0u;                                      /* 0x03A53A suba.l a1,a1 */
            r->a[7] += 4u;                                     /* 0x03A53E rts */
            return 0;
        }
    }

found:
    wr16(m, a1, d3w);                                          /* 0x03A55E move.w d3,(a1) */
    wr32(m, a1 + 0x04u,
         rd32(m, 0x00039434u + (uint32_t)(int16_t)d3w * 4u)); /* 0x03A560 move.l $eed2(...),$4(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);                              /* 0x03A568 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                              /* 0x03A56E move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                   /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                                   /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                                   /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                              /* 0x03A57E move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                              /* 0x03A584 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                                /* 0x03A58A move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x03A58E rts */
    return 0;
}

int Gl_09C46A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint16_t t;

    wr32(m, a4 + 0x08u, 0u);                                   /* 0x09C46A move.l #$0,$8(a4) */
    wr32(m, a4 + 0x10u, 0x00120000u);                          /* 0x09C472 move.l #$120000,$10(a4) */
    wr16(m, a4 + 0x64u, 0u);                                   /* 0x09C47A clr.w $64(a4) */
    wr32(m, a4 + 0x04u, 0x0009C486u);                          /* 0x09C47E move.l #$9c486,$4(a4) */

    if ((int8_t)rd8(m, a5 + 0x6915u) < 0) {                    /* 0x09C486 tst.b $6915(a5) ; bmi.b $9c4f8 */
        wr16(m, a4, 0u);                                       /* 0x09C4F8 clr.w (a4) */
        r->a[7] += 4u;                                         /* 0x09C4FA rts */
        return 0;
    }

    d0 = rd32(m, a4 + 0x08u) + 0x320u + rd32(m, a5 + 0x6908u); /* 0x09C48C..09C496 */
    wr32(m, a4 + 0x08u, d0);                                   /* 0x09C49A move.l d0,$8(a4) */
    r->d[0] = d0;

    t = (uint16_t)(rd16(m, a4 + 0x64u) - 1u);                  /* 0x09C49E subq.w #$1,$64(a4) */
    wr16(m, a4 + 0x64u, t);
    if ((int16_t)t >= 0) {                                     /* 0x09C4A2 bpl.b $9c4f6 */
        r->a[7] += 4u;                                         /* 0x09C4F6 rts */
        return 0;
    }

    d2 = (uint32_t)rd16(m, a5 - 0x7F0Au);                      /* 0x09C4A4 move.w -$7f0a(a5),d2 */
    d2 = (d2 & 0x0FFFu) - 0x7FFu;                              /* 0x09C4A8..09C4AE */
    d2 = (d2 << 8) + rd32(m, a4 + 0x10u);                      /* 0x09C4B4..09C4B6 */

    d1 = (uint32_t)((int32_t)d2 >> 8);                         /* 0x09C4BA..09C4BC */
    d1 = set_word(d1, (uint16_t)d1 + 0x100u);                  /* 0x09C4BE addi.w #$100,d1 */
    d1 = (uint32_t)((int32_t)(int16_t)0xFEF0u * (int32_t)(int16_t)d1); /* 0x09C4C2 muls.w #$fef0,d1 */

    d0 = (uint32_t)rd16(m, a5 - 0x7F08u);                      /* 0x09C4C6 move.w -$7f08(a5),d0 */
    d0 = (d0 & 0x0FFFu) - 0x7FFu;                              /* 0x09C4CA..09C4D0 */
    d0 = (d0 << 8) + rd32(m, a4 + 0x08u);                      /* 0x09C4D6..09C4D8 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = 6u;                                              /* 0x09C4DC moveq #$6,d3 */
    r->d[4] = 0u;                                              /* 0x09C4DE moveq #$0,d4 */
    push_long(m, r, 0x0009C4E6u);                              /* 0x09C4E0 jsr $3a51a.l */
    if (sGl_03A51A(m, r) < 0) {
        return -1;
    }

    t = rd16(m, a5 - 0x7F0Au);                                 /* 0x09C4E6 move.w -$7f0a(a5),d0 */
    t = (uint16_t)((t << 3) | (t >> 13));                      /* 0x09C4EA rol.w #$3,d0 */
    t = (uint16_t)((t & 3u) + 4u);                             /* 0x09C4EC..09C4F0 */
    r->d[0] = set_word(r->d[0], t);
    wr16(m, a4 + 0x64u, t);                                    /* 0x09C4F2 move.w d0,$64(a4) */
    r->a[7] += 4u;                                             /* 0x09C4F6 rts */
    return 0;
}
