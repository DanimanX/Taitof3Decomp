/* ROM 0x0A2BC2: select character-specific sound ID (variant table 2) and play via Pb_003C72. */
#include "pb_auto.h"

int Pb_0A2BC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A2BC2..0x0A2BCA cmpi.w #$3,$41f76c.l ; bne.b $a2bd6 */
        d0 = rd8(m, 0x0041F874u);                   /* 0x0A2BCC..0x0A2BD4 moveq #0,d0 ; move.b $41f874.l,d0 */
    } else {
        d0 = rd8(m, r->a[0] + 0x3Fu);               /* 0x0A2BD6..0x0A2BD8 moveq #0,d0 ; move.b $3f(a0),d0 */
    }

    if ((uint8_t)d0 == 5u) {                        /* 0x0A2BDC..0x0A2BE0 cmpi.b #$5,d0 ; bne.b $a2bf6 */
        uint16_t idx = (uint16_t)(rd16(m, 0x0041F84Cu) & 7u); /* 0x0A2BE2..0x0A2BE8 */
        d0 = set_word(d0, rd16(m, 0x000A2C1Cu + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x0A2BEC */
    } else {
        d0 = set_word(d0, rd16(m, 0x000A2C0Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2))); /* 0x0A2BF6 */
    }

    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x0A2BFE move.w d0,-(a7) */
    push_long(m, r, 0x000A2C06u);                   /* 0x0A2C00 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x0A2C06 lea.l $2(a7),a7 */
    r->a[7] += 4u;                                  /* 0x0A2C0A rts */
    return 0;
}
