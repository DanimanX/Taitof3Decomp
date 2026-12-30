/* ROM 0x0A1D3C: assign sequential slot indices to player 1 (0x413610) or player 2 (0x4148D0 via 0x0A1D56) entries via 0x0B048C. */
#include "pb_auto.h"

/* ROM 0x0B048C: scan entries backwards from A4 + (0x41F788)*16, numbering active (bit 7 set) entries at +3 and updating 0x41F7B8/0x41F7BA. */
static int sPb_0B048C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4];                          /* 0x0B0492 movea.l a4, a2 */
    uint16_t d0w = rd16(m, 0x0041F788u);            /* 0x0B0494 move.w $41f788.l, d0 */
    uint16_t d1w = (uint16_t)(d0w << 4);            /* 0x0B049A..0x0B049C move.w d0, d1 ; lsl.w #$4, d1 */

    wr16(m, 0x0041F7B8u, 0u);                       /* 0x0B048C clr.w $41f7b8.l */
    a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)d1w); /* 0x0B049E adda.w d1, a2 */

    do {                                            /* 0x0B04A0..0x0B04BE */
        if ((rd8(m, a2) & 0x80u) != 0u) {           /* 0x0B04A0..0x0B04A4 btst.b #$7, (a2) ; beq.b $b04b8 */
            uint16_t cnt = rd16(m, 0x0041F7B8u);    /* 0x0B04A6 move.w $41f7b8.l, d1 */
            d1w = cnt;
            wr8(m, a2 + 3u, (uint8_t)cnt);          /* 0x0B04AC move.b d1, $3(a2) */
            wr16(m, 0x0041F7B8u, (uint16_t)(cnt + 1u)); /* 0x0B04B0 addi.w #$1, $41f7b8.l */
        }
        a2 -= 0x10u;                                /* 0x0B04B8 suba.l #$10, a2 */
    } while (d0w-- != 0u);                          /* 0x0B04BE dbra d0, $b04a0 */

    wr16(m, 0x0041F7BAu, 0u);                       /* 0x0B04C2 clr.w $41f7ba.l */
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B04C8 rts */
    return 0;
}

int Pb_0A1D3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;
    uint32_t a0;
    int rc;

    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A1D3C..0x0A1D44 cmpi.b #$1, $41f85e.l ; bne.w $a1d56 */
        /* 0x0A1D56 (no capture reaches it yet, not counted) */
        return Pb_0A1D56(m, r);
    }

    a4 = 0x00413610u;                               /* 0x0A1D48 lea.l $413610.l, a4 */
    a0 = 0x00413410u;                               /* 0x0A1D4E lea.l $413410.l, a0 */
    r->a[4] = a4;
    r->a[0] = a0;

    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A1D62 move.w $34(a0), $41f7b8.l */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A1D6A move.w $36(a0), $41f7ba.l */

    push_long(m, r, 0x000A1D78u);                   /* 0x0A1D72 jsr $b048c.l */
    if ((rc = sPb_0B048C(m, r)) < 0) {
        return rc;
    }

    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));      /* 0x0A1D78 move.w $41f7ba.l, $36(a0) */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));      /* 0x0A1D80 move.w $41f7b8.l, $34(a0) */
    r->a[7] += 4u;                                  /* 0x0A1D88 rts */
    return 0;
}
