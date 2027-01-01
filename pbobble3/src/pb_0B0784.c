/* ROM 0x0B0784: Update shot/ceiling danger warning flags based on difficulty and ceiling step. */
#include "pb_auto.h"

int Pb_0B0784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b, d1b;
    int rc;

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0B0784..0x0B078A tst.b $40afe4.l ; beq.b $b078e */
        r->a[7] += 4u;                              /* 0x0B078C rts */
        return 0;
    }

    wr8(m, a0 + 0x17u, rd8(m, a0 + 0x16u));         /* 0x0B078E move.b $16(a0), $17(a0) */

    r->a[7] -= 40u;                                 /* 0x0B0794 movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

    if ((rd8(m, 0x0041F83Bu) & 0x20u) != 0u) {      /* 0x0B0798..0x0B07A0 btst.b #$5, $41f83b.l ; bne.w $b084c */
        goto set_flag6;
    }

    {
        uint8_t diff = rd8(m, 0x0040796Cu);
        if (diff == 0u) {                           /* 0x0B07A4..0x0B07AC cmpi.b #$0, $40796c.l ; bne.b $b07b4 */
            d1b = 3u;                               /* 0x0B07AE..0x0B07B2 move.b #$3, d1 ; bra.b $b07dc */
        } else if (diff == 1u) {                    /* 0x0B07B4..0x0B07BC cmpi.b #$1, $40796c.l ; bne.b $b07c4 */
            d1b = 2u;                               /* 0x0B07BE..0x0B07C2 move.b #$2, d1 ; bra.b $b07dc */
        } else if (diff == 2u) {                    /* 0x0B07C4..0x0B07CC cmpi.b #$2, $40796c.l ; bne.b $b07d8 */
            push_long(m, r, 0x000B07D2u);           /* 0x0B07CE bsr.w $b0884 */
            if ((rc = Pb_0B0884(m, r)) < 0) return rc;
            if ((uint8_t)(r->d[0] & 0xFFu) >= 0x0Au) { /* 0x0B07D2..0x0B07D6 cmpi.b #$a, d0 ; bcc.b $b07be */
                d1b = 2u;                           /* 0x0B07BE..0x0B07C2 move.b #$2, d1 ; bra.b $b07dc */
            } else {
                d1b = 1u;                           /* 0x0B07D8 move.b #$1, d1 */
            }
        } else {
            d1b = 1u;                               /* 0x0B07D8 move.b #$1, d1 */
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    }

    d0b = rd8(m, a0 + 0x3Eu);                       /* 0x0B07DC move.b $3e(a0), d0 */
    {
        uint16_t mode = rd16(m, 0x0041F76Cu);
        int dbl = 0;
        if (mode == 2u) {                           /* 0x0B07E0..0x0B07E8 cmpi.w #$2, $41f76c.l ; beq.b $b0806 */
            dbl = 1;
        } else if (mode == 3u) {                    /* 0x0B07EA..0x0B07F2 cmpi.w #$3, $41f76c.l ; bne.b $b0808 */
            uint16_t d2 = rd16(m, 0x0041F776u);     /* 0x0B07F4 move.w $41f776.l, d2 */
            r->d[2] = set_word(r->d[2], d2);
            if (d2 < 3u) {                          /* 0x0B07FA..0x0B07FE cmpi.w #$3, d2 ; bcs.b $b0806 */
                dbl = 1;
            } else if ((d2 & 1u) == 0u) {           /* 0x0B0800..0x0B0804 btst.b #$0, d2 ; bne.b $b0808 */
                dbl = 1;
            }
        }
        if (dbl) {
            d0b = (uint8_t)(d0b + d0b);             /* 0x0B0806 add.b d0, d0 */
        }
    }
    d0b = (uint8_t)(d0b + d1b);                     /* 0x0B0808 add.b d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    {
        uint8_t cur = rd8(m, a0 + 0x17u);
        if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {  /* 0x0B080A..0x0B0812 btst.b #$6, $41f841.l ; bne.b $b082c */
            if (d0b == cur) {                       /* 0x0B082C..0x0B0830 cmp.b $17(a0), d0 ; beq.w $b087a */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B087A bset.b #$5, $41f83b.l */
                goto exit_pop;                      /* 0x0B0882 bra.b $b0874 */
            }
            if (d0b < cur) {                        /* 0x0B0834 bcs.w $b087a */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B087A bset.b #$5, $41f83b.l */
                goto exit_pop;                      /* 0x0B0882 bra.b $b0874 */
            }
            goto set_flag6;                         /* 0x0B0838 bra.b $b084c */
        }
        if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) {  /* 0x0B0814..0x0B081C btst.b #$7, $41f841.l ; bne.b $b083a */
            if (d0b == cur) {                       /* 0x0B083A..0x0B083E cmp.b $17(a0), d0 ; beq.b $b084c */
                goto set_flag6;
            }
            if (d0b < cur) {                        /* 0x0B0840 bcs.b $b084c */
                goto set_flag6;
            }
            goto set_flag7;
        }
        d0b = (uint8_t)(d0b - 1u);                  /* 0x0B081E subq.b #$1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == cur) {                           /* 0x0B0820..0x0B0824 cmp.b $17(a0), d0 ; beq.b $b0842 */
            goto set_flag7;
        }
        if (d0b < cur) {                            /* 0x0B0826 bcs.b $b0842 */
            goto set_flag7;
        }
        goto exit_pop;                              /* 0x0B0828 bra.w $b0874 */
    }

set_flag7:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x80u)); /* 0x0B0842 bset.b #$7, $41f841.l */
    goto check_sfx;                                 /* 0x0B084A bra.b $b0854 */

set_flag6:
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x40u)); /* 0x0B084C bset.b #$6, $41f841.l */

check_sfx:
    if ((rd8(m, 0x0041F841u) & 0x04u) != 0u) {      /* 0x0B0854..0x0B085C btst.b #$2, $41f841.l ; bne.b $b0874 */
        goto exit_pop;
    }
    wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x04u)); /* 0x0B085E bset.b #$2, $41f841.l */
    push_word(m, r, 0x0010u);                       /* 0x0B0866 move.w #$10, -(a7) */
    push_long(m, r, 0x000B0870u);                   /* 0x0B086A jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0B0870 lea.l $2(a7), a7 */

exit_pop:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B0874 movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;                                  /* 0x0B0878 rts */
    return 0;
}
