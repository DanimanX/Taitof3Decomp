/* ROM 0x042E4C: ease-in bar width and emit foreground/background HUD sprite for layer 1 or 3 via Kk_003E3C. */
#include "kk_auto.h"

int Kk_042E4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = rd16(m, a6 - 4u);                               /* 0x042E4C move.w -$4(a6),d0 */
    uint32_t ptr = rd32(m, 0x0003F1ACu + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x042E50 move.w ([$4f1ac,pc,d0.w*4],$6),d0 */
    uint32_t d4, d5;
    int32_t diff;
    uint16_t d1w, d2w, d3w;

    d0w = rd16(m, ptr + 6u);
    r->d[0] = set_word(r->d[0], d0w);

    d4 = rd32(m, a6 - 0x10u);                                      /* 0x042E5E move.l -$10(a6),d4 */
    diff = (int32_t)(0xFFF00000u - d4);                            /* 0x042E58..0x042E62 move.l #$fff00000,d5 ; sub.l d4,d5 */
    d5 = (uint32_t)(diff >> 2);                                    /* 0x042E64 asr.l #$2,d5 */
    d4 += d5;                                                      /* 0x042E66 add.l d5,d4 */
    if ((int32_t)d4 < 0) {                                         /* 0x042E68 bpl.b $42e6c */
        d4 = 0u;                                                   /* 0x042E6A moveq #0,d4 */
    }
    wr32(m, a6 - 0x10u, d4);                                       /* 0x042E6C move.l d4,-$10(a6) */
    r->d[4] = set_word(d4, 0xC000u);                               /* 0x042E70 move.w #$c000,d4 */

    if (rd16(m, a6 - 0x20u) == 0u) {                               /* 0x042E74..0x042E78 tst.w -$20(a6) ; bne.b $42e88 */
        d2w = 0x0108u;                                             /* 0x042E7A move.w #$108,d2 */
        d3w = 0x0048u;                                             /* 0x042E7E move.w #$48,d3 */
        r->d[5] = set_word(d5, 0x0320u);                           /* 0x042E82 move.w #$320,d5 */
    } else {
        d2w = 0x0038u;                                             /* 0x042E88 move.w #$38,d2 */
        d3w = 0x0048u;                                             /* 0x042E8C move.w #$48,d3 */
        r->d[5] = set_word(d5, 0x0322u);                           /* 0x042E90 move.w #$322,d5 */
    }

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    if (rd32(m, a6 - 0x0Cu) == 0u) {                               /* 0x042E94..0x042E98 tst.l -$c(a6) ; beq.l $3e3c */
        return Kk_003E3C(m, r);
    }

    /* 0x042E9E (no capture reaches it yet, not counted) */
    d1w = rd16(m, a6 - 0x0Cu);
    r->d[1] = set_word(r->d[1], d1w);
    d3w = (uint16_t)(d3w - d1w);
    if (rd16(m, a6 - 0x20u) == 0u) {
        d1w = (uint16_t)(-(int16_t)d1w);
        r->d[1] = set_word(r->d[1], d1w);
    }
    d2w = (uint16_t)(d2w + d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    return Kk_003E3C(m, r);                                        /* 0x042EAE jmp $3e3c.w */
}
