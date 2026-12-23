/* ROM 0x00E2C8: warp fighter A2 within 0x50 pixels of opponent (A2+0x6C) if |dx| > 0x70, run animation via Kk_0066DE, set state 0x14, and tail-jump to (A2+0x78). */
#include "kk_auto.h"

int Kk_00E2C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x00E2C8 bclr.b #$7,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00E2CE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00E2D2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00E2D6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00E2DA clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00E2DE clr.w $62(a2) */

    d0w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, rd32(m, a2 + 0x6Cu) + 4u)); /* 0x00E2E2..0x00E2E6 move.w $4(a2),d0 ; sub.w ([$6c,a2],$4),d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x00E2EE bpl.b $e2f2 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x00E2F0 neg.w d0 */
    }
    if ((int16_t)d0w > 0x0070) {                                   /* 0x00E2F2..0x00E2F6 cmpi.w #$70,d0 ; ble.b $e314 */
        wr16(m, a2 + 4u, rd16(m, rd32(m, a2 + 0x6Cu) + 4u));       /* 0x00E2F8 move.w ([$6c,a2],$4),$4(a2) */
        d0w = 0x0050u;                                             /* 0x00E302 move.w #$50,d0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x00E306..0x00E30C btst.b #$0,$c(a2) ; bne.b $e310 */
            d0w = (uint16_t)(-(int16_t)d0w);                       /* 0x00E30E neg.w d0 */
        }
        wr16(m, a2 + 4u, (uint16_t)(rd16(m, a2 + 4u) + d0w));      /* 0x00E310 add.w d0,$4(a2) */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x00E314..0x00E318 tst.w $5e(a2) ; bne.b $e320 */
        push_long(m, r, 0x0000E31Eu);                              /* 0x00E31A jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x00E31E */
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00E320 clr.w $5e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                  /* 0x00E324 move.w #$14,$a6(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00E32A movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x00E32E jmp (a0) (stack untouched) */
}
