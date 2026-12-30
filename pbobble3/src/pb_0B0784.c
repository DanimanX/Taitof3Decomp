/* ROM 0x0B0784: Update shot/ceiling danger warning flags based on difficulty and ceiling step. */
#include "pb_auto.h"

/* 0x0B0884 (no capture reaches it yet, not counted) */
static int pb_0B0884(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[4];                          /* 0x0B0884 movea.l a4, a1 */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B0886 move.w $41f788.l, d0 */
    uint16_t d1 = 0u;

    a1 += (uint32_t)(int32_t)(int16_t)(d0 << 4);    /* 0x0B088C..0x0B088E */
    d0 = 0x000Eu;                                   /* 0x0B0890 move.w #$e, d0 */
    for (;;) {
        d1 = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u); /* 0x0B0894..0x0B089C */
        for (;;) {
            uint8_t t = rd8(m, a1 + 2u);            /* 0x0B08A0..0x0B08AE */
            if (t != 0u && t != 0xFFu) {
                goto done;
            }
            a1 -= 0x10u;                            /* 0x0B08B0 suba.l #$10, a1 */
            d1 = (uint16_t)(d1 - 1u);               /* 0x0B08B6 dbra d1, $b08a0 */
            if (d1 == 0xFFFFu) {
                break;
            }
        }
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B08BA dbra d0, $b0894 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

done:
    d0 = (uint16_t)(d0 + 1u);                       /* 0x0B08BE addi.w #$1, d0 */
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = (uint32_t)d1;
    r->a[7] += 4u;                                  /* 0x0B08C2 rts */
    return 0;
}

int Pb_0B0784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b, d1b;

    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0B0784 tst.b $40afe4.l */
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

    if ((rd8(m, 0x0041F83Bu) & 0x20u) != 0u) {      /* 0x0B0798 btst.b #$5, $41f83b.l */
        goto set_flag6;                             /* 0x0B07A0 bne.w $b084c */
    }

    {
        uint8_t diff = rd8(m, 0x0040796Cu);
        if (diff == 0u) {                           /* 0x0B07A4 cmpi.b #$0, $40796c.l */
            d1b = 3u;                               /* 0x0B07AE move.b #$3, d1 */
        } else if (diff == 1u) {                    /* 0x0B07B4 cmpi.b #$1, $40796c.l */
            d1b = 2u;                               /* 0x0B07BE move.b #$2, d1 */
        } else if (diff == 2u) {                    /* 0x0B07C4 cmpi.b #$2, $40796c.l */
            push_long(m, r, 0x000B07D2u);           /* 0x0B07CE bsr.w $b0884 */
            if (pb_0B0884(m, r) < 0) return -1;
            if ((uint8_t)(r->d[0] & 0xFFu) >= 0x0Au) { /* 0x0B07D2 cmpi.b #$a, d0 ; bcc $b07be */
                d1b = 2u;                           /* 0x0B07BE move.b #$2, d1 */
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
        uint16_t mode = rd16(m, 0x0041F76Cu);       /* 0x0B07E0..0x0B07EA */
        int dbl = 0;
        if (mode == 2u) {
            dbl = 1;
        } else if (mode == 3u) {
            uint16_t d2 = rd16(m, 0x0041F776u);     /* 0x0B07F4 */
            r->d[2] = set_word(r->d[2], d2);
            if (d2 < 3u || (d2 & 1u) == 0u) {       /* 0x0B07FA..0x0B0804 */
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
        if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {  /* 0x0B080A btst.b #$6, $41f841.l */
            if (d0b <= cur) {                       /* 0x0B082C cmp.b $17(a0), d0 ; beq/bcs $b087a */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B087A */
                goto exit_pop;                      /* 0x0B0882 bra.b $b0874 */
            }
            goto set_flag6;                         /* 0x0B0838 bra.b $b084c */
        }
        if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) {  /* 0x0B0814 btst.b #$7, $41f841.l */
            if (d0b <= cur) {                       /* 0x0B083A cmp.b $17(a0), d0 ; beq/bcs $b084c */
                goto set_flag6;
            }
            goto set_flag7;
        }
        d0b = (uint8_t)(d0b - 1u);                  /* 0x0B081E subq.b #$1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b <= cur) {                           /* 0x0B0820 cmp.b $17(a0), d0 ; beq/bcs $b0842 */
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
    if ((rd8(m, 0x0041F841u) & 0x04u) == 0u) {      /* 0x0B0854 btst.b #$2, $41f841.l */
        wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x04u)); /* 0x0B085E bset.b #$2, $41f841.l */
        push_word(m, r, 0x0010u);                   /* 0x0B0866 move.w #$10, -(a7) */
        push_long(m, r, 0x000B0870u);               /* 0x0B086A jsr $3c72.l */
        if (Pb_003C72(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x0B0870 lea.l $2(a7), a7 */
    }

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
