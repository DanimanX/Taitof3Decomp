/* ROM 0x00C1F2: select default EEPROM header block by region word at 0x1FFFFE, copy 16 words to A5+0x314C, patch A5+0x3151, and write EEPROM via Kk_00C116. */
#include "kk_auto.h"

int Kk_00C1F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t region = rd16(m, 0x001FFFFEu);
    uint32_t a0;
    uint32_t a1 = a5 + 0x314Cu;
    uint16_t d0w = 0x000Fu;
    uint32_t ret_pc;

    if (region == 2u) {                                            /* 0x00C1F2..0x00C1FA cmpi.w #$2,$1ffffe.l ; beq.b $c224 */
        /* 0x00C224 (no capture reaches it yet, not counted) */
        a0 = 0x0000BF94u;                                          /* lea.l $bf94(pc), a0 */
        ret_pc = 0x0000C240u;
    } else if (region == 3u) {                                     /* 0x00C1FC..0x00C204 cmpi.w #$3,$1ffffe.l ; beq.b $c242 */
        a0 = 0x0000BFB4u;                                          /* 0x00C242 lea.l $bfb4(pc), a0 */
        ret_pc = 0x0000C25Eu;
    } else {
        /* 0x00C206 (no capture reaches it yet, not counted) */
        a0 = 0x0000BF74u;                                          /* lea.l $bf74(pc), a0 */
        ret_pc = 0x0000C222u;
    }

    do {                                                           /* 0x00C24A..0x00C24E moveq #$f,d0 ; move.w (a0)+,(a1)+ ; dbra d0 */
        wr16(m, a1, rd16(m, a0));
        a0 += 2u;
        a1 += 2u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = 0x0000FFFFu;
    wr8(m, a5 + 0x3151u, rd8(m, 0x001FFFFFu));                     /* 0x00C252 move.b $1fffff.l, $3151(a5) */

    push_long(m, r, ret_pc);                                       /* 0x00C25A jsr $c116(pc) */
    if (Kk_00C116(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x00C25E rts */
    return 0;
}
