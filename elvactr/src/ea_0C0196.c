/* ROM 0x0C0196: per-frame target easing for the object at A4 — bail out to the
 * shared rts at 0x0C03CA when word A4+0x7E is set; otherwise optionally reload
 * the eight target words A4+0xE6..0xF4 from the packed signed-byte table
 * *(A4+0x9C)+0x18, mirror the A4+0xE2/0xE4 box corners into A4+0xF6..0x104,
 * then ease that box and its A4+0xA0-biased copy at A4+0x83E..0x844 halfway
 * towards the targets.
 *
 *   0C0196  tst.w $7e(a4) ; bne.w $c03ca
 *   0C019E  tst.w $80(a4) ; beq.w $c023a
 *   0C01A6  lea.l ([$9c,a4],$18),a0        ; a0 = long(A4+0x9C)+0x18
 *   0C01AE  four "move.b (a0)+,dX ; ext.w dX ; swap dX ; move.b (a0)+,dX ;
 *           ext.w dX" pairs -> D0..D3
 *   0C01D6  tst.w $6a(a4) ; beq.b $c0200   ; optional cell mirroring via D4
 *   0C0200  move.l D0..D3 -> A4+0xE6/0xEA/0xEE/0xF2
 *   0C0210  A4+0xF6/0xFE = ((e2-3):(e2+3)), A4+0xFA/0x102 = ((e4-6):e4)
 *   0C023A  twelve half-distance easing steps, each "src - dst ; beq ;
 *           bmi/asr.w #1,d0 or neg/asr/neg ; add.w d0,dst"
 *   0C03CA  rts
 *
 * The entry has no rts of its own: the fall-through at 0x0C019E belongs to the
 * same execution path, so its body is translated here up to the shared rts. */
#include "ea_auto.h"

/* .b/.w helpers: only the addressed half of the long changes, with 16-bit wrap. */
static uint32_t wset(uint32_t d, uint16_t w)
{
    return (d & 0xFFFF0000u) | (uint32_t)w;
}

static uint16_t wget(uint32_t d)
{
    return (uint16_t)(d & 0xFFFFu);
}

static uint16_t wneg(uint16_t v)
{
    return (uint16_t)(0u - (uint32_t)v);
}

static uint16_t wasr1(uint16_t v)        /* asr.w #1 : floor(v/2), sign kept */
{
    return (uint16_t)((int32_t)(int16_t)v >> 1);
}

static uint32_t wswap(uint32_t v)        /* swap Dn */
{
    return (v << 16) | (v >> 16);
}

/* ext.w after move.b: sign-extend the byte into the low word. */
static uint16_t sext8(uint8_t b)
{
    return (b & 0x80u) ? (uint16_t)(0xFF00u | (uint16_t)b) : (uint16_t)b;
}

/* Two sign-extended bytes as the long the ROM builds: hi in the high word. */
static uint32_t pack_sb(uint8_t hi, uint8_t lo)
{
    return ((uint32_t)sext8(hi) << 16) | (uint32_t)sext8(lo);
}

/* One easing block, e.g. 0x0C023A..0x0C0256:
 *   move.w src(a4),d0 ; [add.w $a0(a4),d0] ; sub.w dst(a4),d0 ; beq done
 *   bmi -> asr.w #1,d0 ; add.w d0,dst(a4)
 *   else -> neg.w d0 ; asr.w #1,d0 ; neg.w d0 ; add.w d0,dst(a4)
 * i.e. dst += diff/2 rounded away from zero; D0.w ends as that step. */
static uint32_t ease(const f3mem_t *m, uint32_t a4, uint32_t d0,
                     int32_t src_off, int32_t dst_off, uint16_t bias)
{
    uint16_t src = rd16(m, a4 + (uint32_t)src_off);
    uint16_t dst = rd16(m, a4 + (uint32_t)dst_off);
    uint16_t diff = (uint16_t)((uint16_t)(src + bias) - dst);
    uint16_t step;

    if (diff == 0u)                                   /* beq: D0.w is already 0 */
        return wset(d0, 0u);

    if (diff & 0x8000u)                               /* bmi taken */
        step = wasr1(diff);
    else
        step = wneg(wasr1(wneg(diff)));

    wr16(m, a4 + (uint32_t)dst_off, (uint16_t)(dst + step));
    return wset(d0, step);
}

int Ea_0C0196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0 = r->a[0];

    /* 0x0C0196 tst.w $7e(a4) ; 0x0C019A bne.w $c03ca - straight to the shared rts. */
    if (rd16(m, a4 + 0x07Eu) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0C019E tst.w $80(a4) ; 0x0C01A2 beq.w $c023a */
    if (rd16(m, a4 + 0x080u) != 0u) {
        /* 0x0C01A6 lea.l ([$9c,a4],$18),a0 - full format, index suppressed:
         * a0 = long (A4+0x9C) + word outer displacement 0x18. */
        a0 = rd32(m, a4 + 0x09Cu) + 0x18u;

        d0 = pack_sb(rd8(m, a0 + 0u), rd8(m, a0 + 1u)); /* 0x0C01AE..0x0C01B6 */
        d1 = pack_sb(rd8(m, a0 + 2u), rd8(m, a0 + 3u)); /* 0x0C01B8..0x0C01C0 */
        d2 = pack_sb(rd8(m, a0 + 4u), rd8(m, a0 + 5u)); /* 0x0C01C2..0x0C01CA */
        d3 = pack_sb(rd8(m, a0 + 6u), rd8(m, a0 + 7u)); /* 0x0C01CC..0x0C01D4 */
        a0 += 8u;                                      /* four (a0)+ pairs */

        /* 0x0C01D6 tst.w $6a(a4) ; 0x0C01DA beq.b $c0200 */
        if (rd16(m, a4 + 0x06Au) != 0u) {
            a0 = rd32(m, rd32(m, a4 + 0x09Cu));        /* 0x0C01DC movea.l ([$9c,a4]),a0:
                                                        * memory indirect - the long AT the
                                                        * animation pointer, not the pointer */

            /* 0x0C01E2..0x0C01EA: D4.w = (((word (a0+2)) + 1) << 4) - 1 */
            d4 = wset(d4, (uint16_t)(rd16(m, a0 + 2u) + 1u));
            d4 = wset(d4, (uint16_t)(wget(d4) << 4));
            d4 = wset(d4, (uint16_t)(wget(d4) - 1u));

            /* 0x0C01EC..0x0C01FE: mirror D0 and D2 inside a D4-sized cell. */
            d0 = wset(d0, (uint16_t)(wneg(wget(d0)) + wget(d4)));
            d2 = wset(d2, (uint16_t)(wneg(wget(d2)) + wget(d4)));
            d0 = wswap(d0);
            d2 = wswap(d2);
            d0 = wset(d0, (uint16_t)(wneg(wget(d0)) + wget(d4)));
            d2 = wset(d2, (uint16_t)(wneg(wget(d2)) + wget(d4)));
        }

        wr32(m, a4 + 0x0E6u, d0);                      /* 0x0C0200 */
        wr32(m, a4 + 0x0EAu, d1);                      /* 0x0C0204 */
        wr32(m, a4 + 0x0EEu, d2);                      /* 0x0C0208 */
        wr32(m, a4 + 0x0F2u, d3);                      /* 0x0C020C */

        {
            uint16_t e2 = rd16(m, a4 + 0x0E2u);        /* 0x0C0210 move.w $e2(a4),d0 */
            uint16_t e4 = rd16(m, a4 + 0x0E4u);        /* 0x0C021E move.w $e4(a4),d1 */

            d0 = wset(d0, (uint16_t)(e2 - 3u));        /* 0x0C0214 subq.w #3 */
            d0 = wswap(d0);                            /* 0x0C0216 */
            d0 = wset(d0, e2);                         /* 0x0C0218 move.w $e2(a4),d0 */
            d0 = wset(d0, (uint16_t)(wget(d0) + 3u));  /* 0x0C021C addq.w #3 */
            d1 = wset(d1, (uint16_t)(e4 - 6u));        /* 0x0C0222 subq.w #6 */
            d1 = wswap(d1);                            /* 0x0C0224 */
            d1 = wset(d1, e4);                         /* 0x0C0226 */
        }
        wr32(m, a4 + 0x0F6u, d0);                      /* 0x0C022A */
        wr32(m, a4 + 0x0FAu, d1);                      /* 0x0C022E */
        wr32(m, a4 + 0x0FEu, d0);                      /* 0x0C0232 */
        wr32(m, a4 + 0x102u, d1);                      /* 0x0C0236 */
    }

    /* 0x0C023A..0x0C033A: eight half-distance steps, A4+0xE6..0xF4 against the
     * mirrored box A4+0xF6..0x104. */
    d0 = ease(m, a4, d0, 0x0E6, 0x0F6, 0u);            /* 0x0C023A */
    d0 = ease(m, a4, d0, 0x0E8, 0x0F8, 0u);            /* 0x0C025A */
    d0 = ease(m, a4, d0, 0x0EA, 0x0FA, 0u);            /* 0x0C027A */
    d0 = ease(m, a4, d0, 0x0EC, 0x0FC, 0u);            /* 0x0C029A */
    d0 = ease(m, a4, d0, 0x0EE, 0x0FE, 0u);            /* 0x0C02BA */
    d0 = ease(m, a4, d0, 0x0F0, 0x100, 0u);            /* 0x0C02DA */
    d0 = ease(m, a4, d0, 0x0F2, 0x102, 0u);            /* 0x0C02FA */
    d0 = ease(m, a4, d0, 0x0F4, 0x104, 0u);            /* 0x0C031A */

    /* 0x0C033A..0x0C03C6: same step for the biased copy at A4+0x83E..0x844,
     * sources A4+0xE6/0xE8/0xEE/0xF0 plus the signed word $a0(a4). */
    d0 = ease(m, a4, d0, 0x0E6, 0x83E, rd16(m, a4 + 0x0A0u)); /* 0x0C033A */
    d0 = ease(m, a4, d0, 0x0E8, 0x840, rd16(m, a4 + 0x0A0u)); /* 0x0C035E */
    d0 = ease(m, a4, d0, 0x0EE, 0x842, rd16(m, a4 + 0x0A0u)); /* 0x0C0382 */
    d0 = ease(m, a4, d0, 0x0F0, 0x844, rd16(m, a4 + 0x0A0u)); /* 0x0C03A6 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                /* 0x0C03CA rts */
    return 0;
}
