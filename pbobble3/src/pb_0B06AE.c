/* ROM 0x0B06AE: Check playfield overflow/danger threshold and update warning shake flags. */
#include "pb_auto.h"

/* 0x0B08C4 (no capture reaches it yet, not counted) */
static int pb_0B08C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];                          /* 0x0B08C4 movea.l a4, a2 */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B08C6 move.w $41f788.l, d0 */
    uint16_t d1 = 0u;                               /* 0x0B08CC clr.w d1 */
    uint16_t d2 = 0u;                               /* 0x0B08CE clr.w d2 */

    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B08D0 btst.b #$7, (a2) */
            d1 = (uint16_t)(d1 + 1u);               /* 0x0B08D6 addq.w #$1, d1 */
            uint8_t t = rd8(m, a2 + 2u);
            if (t != 0x20u && t != 0x23u &&         /* 0x0B08D8..0x0B08E6 */
                (t < 0x25u || t >= 0x30u)) {        /* 0x0B08E8..0x0B08F6 */
                d2 = (uint16_t)(d2 + 1u);           /* 0x0B08F8 addq.w #$1, d2 */
            }
        }
        a2 += 0x10u;                                /* 0x0B08FA adda.l #$10, a2 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x0B0900 dbra d0, $b08d0 */
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                  /* 0x0B0904 rts */
    return 0;
}

int Pb_0B06AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    push_long(m, r, r->d[0]);                       /* 0x0B06AE movem.l d0, -(a7) */

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B06B2 cmpi.w #$2, $41f76e.l */
        if ((rd8(m, 0x0041F841u) & 0x20u) != 0u) {  /* 0x0B06BE btst.b #$5, $41f841.l */
            wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B0710 */
            goto exit_pop;                          /* 0x0B0718 bra.w $b073e */
        }
        uint16_t d0 = (uint16_t)((uint16_t)rd8(m, 0x0041F829u) - 7u); /* 0x0B06CA..0x0B06D2 */
        r->d[0] = d0;
        uint16_t lim = rd16(m, 0x0041F7E0u);        /* 0x0B06D6 cmp.w $41f7e0.l, d0 */
        if (d0 > lim) {                             /* 0x0B06DC..0x0B06DE beq/bcs $b0722 */
            push_long(m, r, 0x000B06E4u);           /* 0x0B06E0 bsr.w $b08c4 */
            if (pb_0B08C4(m, r) < 0) return -1;
            uint16_t d2 = (uint16_t)(r->d[2] & 0xFFFFu);
            wr16(m, 0x0041F7DCu, d2);               /* 0x0B06E4 move.w d2, $41f7dc.l */
            if (d2 == 0u) {                         /* 0x0B06EA..0x0B06EC tst.w d2 ; bne $b0722 */
                wr8(m, 0x0041F85Du, 0u);            /* 0x0B06EE clr.b $41f85d.l */
                wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) | 0x20u)); /* 0x0B06F4 */
                wr16(m, 0x0041F774u, 0u);           /* 0x0B06FC clr.w $41f774.l */
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0B0702 clr.w $41f7da.l */
                wr16(m, 0x0041F76Cu, 8u);           /* 0x0B0708 move.w #$8, $41f76c.l */
                wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0B0710 */
                goto exit_pop;                      /* 0x0B0718 bra.w $b073e */
            }
        }
    }

    wr16(m, a0 + 0x1Au, 0u);                        /* 0x0B0722 clr.w $1a(a0) */
    if ((rd8(m, 0x0041F841u) & 0x40u) != 0u) {      /* 0x0B0726 btst.b #$6, $41f841.l */
        wr16(m, a0 + 0x1Au, 1u);                    /* 0x0B0764 move.w #$1, $1a(a0) */
        uint8_t b = rd8(m, 0x0041F84Cu) & 1u;       /* 0x0B076A..0x0B0770 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 1u) {                              /* 0x0B0774 cmpi.b #$1, d0 */
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u)); /* 0x0B077A bchg.b #$2, $41f838.l */
        }
    } else if ((rd8(m, 0x0041F841u) & 0x80u) != 0u) { /* 0x0B0732 btst.b #$7, $41f841.l */
        wr16(m, a0 + 0x1Au, 1u);                    /* 0x0B0744 move.w #$1, $1a(a0) */
        uint8_t b = rd8(m, 0x0041F84Cu) & 3u;       /* 0x0B074A..0x0B0750 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b == 3u) {                              /* 0x0B0754 cmpi.b #$3, d0 */
            wr8(m, 0x0041F838u, (uint8_t)(rd8(m, 0x0041F838u) ^ 0x04u)); /* 0x0B075A bchg.b #$2, $41f838.l */
        }
    }

exit_pop:
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0B073E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B0742 rts */
    return 0;
}
