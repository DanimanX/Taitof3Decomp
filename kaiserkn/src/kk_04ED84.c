/* ROM 0x04ED84: last part of the glide step 0x04ED46 of the bird A2: move the vertical speed $18(a2) towards D0, add it to $8(a2) and draw */
#include "kk_auto.h"

/* ROM 0x04F0A0: draw object A2 sprite using frame table at 0x04ECB6 and tail-call Kk_003E3C. */
static int sKk_04F0A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0A0 movea.l -$8(a2),a3 */
    uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u)); /* 0x04F0A4..0x04F0A8 */
    uint16_t d0w = (uint16_t)(d2w + 0x0030u);                      /* 0x04F0AC..0x04F0AE */
    uint16_t d3w, d5w;

    r->a[3] = a3;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F0B2..0x04F0B6 cmpi.w #$1a0,d0 ; bhi.b $4f0f6 */
        r->a[7] += 4u;                                             /* 0x04F0F6 rts */
        return 0;
    }

    d3w = rd16(m, a2 + 8u);                                        /* 0x04F0B8 move.w $8(a2),d3 */
    if ((int16_t)d3w < 0x0060) {                                   /* 0x04F0BC..0x04F0C2 cmpi.w #$60,d3 ; bge.b $4f0c6 ; move.w #$60,d3 */
        d3w = 0x0060u;
    }
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04F0C6 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #$0,d4 ; move.w $2(a3),d4 */
    d5w = rd16(m, a3 + 4u);                                        /* 0x04F0D0 move.w $4(a3),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (rd8(m, a2 + 0x1Du) != 0u) {                                /* 0x04F0D4..0x04F0D8 tst.b $1d(a2) ; beq.b $4f0de */
        r->d[5] ^= 0x0100u;                                        /* 0x04F0DA bchg #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

int Kk_04ED84(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = rd32(m, r->a[2] + 0x18u);                                 /* 0x04ED84 move.l $18(a2),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x04ED88 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x04ED8A asr.l #4,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x04ED8C add.l d0,d1 */
    wr32(m, r->a[2] + 0x18u, r->d[1]);                                  /* 0x04ED8E move.l d1,$18(a2) */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);         /* 0x04ED92 add.l d1,$8(a2) */
    return sKk_04F0A0(m, r);                                           /* 0x04ED96 bra $4f0a0 */
}
