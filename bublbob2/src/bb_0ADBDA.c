/* ROM 0x0ADBDA: splash/"letters" state: step the byte counter at A4+0x26;
 * every 6th tick pull the next long from the script 0x0B87CA into the
 * pointer at A5+0x6E14 and count +0x27 up; at 0x51 plays sound 0x54 and, past
 * 0x50 iterations, queues the round-clear command (0x51, only when no player
 * is alive or in the two-player ending) and frees the object. */
#include "bb_auto.h"

int Bb_0ADBDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t n;

    wr8(m, a4 + 0x26u, (uint8_t)(rd8(m, a4 + 0x26u) + 1u)); /* 0x0ADBDA addq.b */
    if (rd8(m, a4 + 0x26u) != 6u) {             /* 0x0ADBDE-0x0ADBE4 bne */
        r->a[7] += 4u;                          /* 0x0ADC0A rts */
        return 0;
    }
    wr8(m, a4 + 0x26u, 0u);                     /* 0x0ADBE6 clr.b */
    push_long(m, r, 0x000ADBF0u);               /* 0x0ADBEA jsr 0x0B87CA */
    if (Bb_0B87CA(m, r) < 0)
        return -1;
    n = (uint8_t)(rd8(m, a4 + 0x27u) + 1u);     /* 0x0ADBF0 addq.b */
    wr8(m, a4 + 0x27u, n);
    if ((int8_t)n > 0x50)                       /* 0x0ADBF4-0x0ADBFA bgt */
        goto finish;
    if (n != 0x50u) {                           /* 0x0ADBFC bne */
        r->a[7] += 4u;                          /* 0x0ADC0A rts */
        return 0;
    }
    push_word(m, r, 0x0054u);                   /* 0x0ADBFE */
    push_long(m, r, 0x000ADC08u);               /* 0x0ADC02 jsr 0x0F44B6 */
    if (Bb_0F44B6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                              /* 0x0ADC08 addq.l #2,a7 */
    r->a[7] += 4u;                              /* 0x0ADC0A rts */
    return 0;
finish:
    /* 0x0ADC0C: queue command 0x51 unless a player is alive in a normal game
     * (the ROM's `move.w #$51,-(SP) ; cmpi.w #$8b,(SP)` never matches, so the
     * queued-sound path below is the one that runs). */
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {           /* 0x0ADC0C-0x0ADC2C */
        wr16(m, a5 - 0x32B4u, 0x0051u);         /* 0x0ADC2E */
        push_word(m, r, 0x0051u);               /* 0x0ADC34 */
        push_long(m, r, 0x000ADC3Eu);           /* 0x0ADC38 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x0ADC3E addq.l #2,a7 */
    }
    wr32(m, a4, 0u);                            /* 0x0ADC40 clr.l (a4) */
    r->a[7] += 4u;                              /* 0x0ADC42 rts */
    return 0;
}
