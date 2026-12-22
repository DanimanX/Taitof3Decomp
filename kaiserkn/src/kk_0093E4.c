/* ROM 0x0093E4: emit a bordered tilemap text row (string A2, attr D6 high byte) ending at A1 - 0x80. */
#include "kk_auto.h"

/* ROM 0x009400: step A1 back one row (-0x80), write right/left border tiles 0x851C/0x851D. */
static int sKk_009400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[1] - 0x80u;                                 /* 0x009400 lea.l -$80(a1),a0 */
    uint32_t a1 = a0;                                              /* 0x009404 movea.l a0,a1 */

    a0 -= 2u;                                                      /* 0x009406 move.w #$851c,-(a0) */
    wr16(m, a0, 0x851Cu);
    wr16(m, a1 + (uint32_t)(int32_t)(int16_t)r->d[4], 0x851Du);    /* 0x00940A move.w #$851d,(a1,d4.w) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x009410 rts */
    return 0;
}

int Kk_0093E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint8_t b;

    push_long(m, r, 0x000093E8u);                                  /* 0x0093E4 jsr $9400(pc) */
    sKk_009400(m, r);

    r->d[6] &= 0xFFFFFF00u;                                        /* 0x0093E8 clr.b d6 */
    r->a[0] -= 2u;                                                 /* 0x0093EA move.w d6,-(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);

    for (;;) {
        b = rd8(m, r->a[2]);                                       /* 0x0093EC move.b (a2)+,d6 */
        r->a[2] += 1u;
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0093EE beq.b $93f4 */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x0093F0 move.w d6,-(a0) ; 0x0093F2 bra.b $93ec */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }

    d0 = r->a[2] + 1u;                                             /* 0x0093F4..0x0093F6 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0xFFFEu);            /* 0x0093F8 andi.w #$fffe,d0 */
    r->d[0] = d0;
    r->a[2] = d0;                                                  /* 0x0093FC movea.l d0,a2 */
    r->a[7] += 4u;                                                 /* 0x0093FE rts */
    return 0;
}
