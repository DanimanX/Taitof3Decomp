/* ROM 0x03F2E8: aim the object at its parent (A4+0x78) every 8th frame -- the
 * atan2 angle goes to +0xC0/+0xC2 -- then ease the facing direction +0x62
 * toward +0xC0 by at most 0x580. D7.b = 0xFF when the easing just arrived. */
#include "gl_auto.h"

int Gl_03F2E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[7] = 0u;                                                      /* 0x03F2E8 moveq #$0, d7 */
    wr16(m, a4 + 0xCCu, (uint16_t)(rd16(m, a4 + 0xCCu) + 1u));         /* 0x03F2EA addq.w #$1, $cc(a4) */
    if ((rd16(m, a4 + 0xCCu) & 7u) == 0u) {                            /* 0x03F2EE..0x03F2F6 move.w ; andi.w #$7 ; bne */
        uint32_t a1 = rd32(m, a4 + 0x78u);

        r->a[1] = a1;                                                  /* 0x03F2F8 movea.l $78(a4), a1 */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x03F2FC move.l $8(a4), d0 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x03F300 move.l $c(a4), d1 */
        r->d[2] = rd32(m, a1 + 0x08u);                                 /* 0x03F304 move.l $8(a1), d2 */
        r->d[3] = rd32(m, a1 + 0x0Cu);                                 /* 0x03F308 move.l $c(a1), d3 */
        push_long(m, r, 0x03F312u);                                    /* 0x03F30C jsr $afa4.l */
        Gl_00AFA4(m, r);
        wr8(m, a4 + 0xC0u, (uint8_t)r->d[0]);                          /* 0x03F312 move.b d0, $c0(a4) */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[1]);                        /* 0x03F316 move.w d1, $c2(a4) */
    }

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0xC0u);            /* 0x03F31A move.b $c0(a4), d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[2];              /* 0x03F31E move.b d2, d4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0580u;                       /* 0x03F320 move.w #$580, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);           /* 0x03F324 move.w $62(a4), d0 */
    push_long(m, r, 0x03F32Eu);                                        /* 0x03F328 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);                            /* 0x03F32E move.w d0, $62(a4) */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0xCCu) & 7u); /* 0x03F332..0x03F33A beq.b $3f342 */
    if ((uint16_t)r->d[1] != 0u) {
        uint8_t b;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[0] & 0xFFFFu) >> 8); /* 0x03F33C asr.w #$8, d0 */
        b = (uint8_t)((uint8_t)r->d[0] - (uint8_t)r->d[4]);            /* 0x03F33E sub.b d4, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (b == 0u ? 0xFFu : 0x00u); /* 0x03F340 seq.b d7 */
    }

    r->a[7] += 4u;                                                     /* 0x03F342 rts */
    return 0;
}
