/* ROM 0x0A2B78: select character-specific sound ID (with random variant for char 5) and play via Pb_003C72. */
#include "pb_auto.h"

int Pb_0A2B78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A2B78..0x0A2B80 cmpi.w #$3,$41f76c.l ; bne.b $a2b8c */
        d0 = rd8(m, 0x0041F874u);                   /* 0x0A2B82..0x0A2B8A moveq #0,d0 ; move.b $41f874.l,d0 */
    } else {
        d0 = rd8(m, r->a[0] + 0x3Fu);               /* 0x0A2B8C..0x0A2B8E moveq #0,d0 ; move.b $3f(a0),d0 */
    }

    if ((uint8_t)d0 == 5u) {                        /* 0x0A2B92..0x0A2B96 cmpi.b #$5,d0 ; bne.b $a2bac */
        uint16_t idx = (uint16_t)(rd16(m, 0x0041F84Cu) & 7u); /* 0x0A2B98..0x0A2B9E */
        d0 = set_word(d0, rd16(m, 0x000A2C3Cu + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x0A2BA2 */
    } else {
        d0 = set_word(d0, rd16(m, 0x000A2C2Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2))); /* 0x0A2BAC */
    }

    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x0A2BB4 move.w d0,-(a7) */
    push_long(m, r, 0x000A2BBCu);                   /* 0x0A2BB6 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                  /* 0x0A2BBC lea.l $2(a7),a7 */
    r->a[7] += 4u;                                  /* 0x0A2BC0 rts */
    return 0;
}
