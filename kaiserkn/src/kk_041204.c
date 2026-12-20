/* ROM 0x041204: fullscreen fade/zoom sprite effect task; yields 2 frames, initializes D6/D7/D0/D2/D3/D5, steps D7 down by accumulating D6 (+0x40000/frame), draws sprite via Kk_003E3C, yields 1 frame per tick, switches D5 to 0x3F4 when A5+0x4562 >= 0x11, and exits via 0x000CFE when A5+0x4562 >= 0x20. */
#include "kk_auto.h"

int Kk_041204(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00041204u: goto L_041204;
    case 0x0004120Cu: goto L_04120C;
    case 0x0004125Eu: goto L_04125E;
    default: return -1;
    }

L_041204:
    push_word(m, r, 0x0002u);                                      /* 0x041204 move.w #$2, -(a7) */
    push_long(m, r, 0x0004120Cu);                                  /* 0x041208 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_04120C:
    r->a[7] += 2u;                                                 /* 0x04120C addq.l #$2, a7 */
    r->d[6] = 0x000C0000u;                                         /* 0x04120E move.l #$c0000, d6 */
    r->d[7] = 0x00E80000u;                                         /* 0x041214 move.l #$e80000, d7 */
    r->d[0] = set_word(r->d[0], 0x1213u);                          /* 0x04121A move.w #$1213, d0 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                          /* 0x04121E move.w #$9f, d2 */
    r->d[3] = set_word(r->d[3], 0x007Fu);                          /* 0x041222 move.w #$7f, d3 */
    r->d[5] = set_word(r->d[5], 0x032Eu);                          /* 0x041226 move.w #$32e, d5 */
    goto L_04122A;

L_04125E:
    r->a[7] += 2u;                                                 /* 0x04125E addq.l #$2, a7 */
    if (rd8(m, a5 + 0x4562u) < 0x11u) {                            /* 0x041260..0x041266 cmpi.b #$11, $4562(a5) ; bcs.b $4122a */
        goto L_04122A;
    }
    r->d[5] = set_word(r->d[5], 0x03F4u);                          /* 0x041268 move.w #$3f4, d5 */
    if (rd8(m, a5 + 0x4562u) < 0x20u) {                            /* 0x04126C..0x041272 cmpi.b #$20, $4562(a5) ; bcs.b $4122a */
        goto L_04122A;
    }
    push_long(m, r, 0x00041278u);                                  /* 0x041274 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;

L_04122A:
    if (r->d[7] != 0u) {                                           /* 0x04122A..0x04122C tst.l d7 ; beq.b $41240 */
        r->d[6] += 0x00040000u;                                    /* 0x04122E addi.l #$40000, d6 */
        r->d[7] -= r->d[6];                                        /* 0x041234 sub.l d6, d7 */
        if ((int32_t)r->d[7] <= 0) {                               /* 0x041236..0x041238 beq.b $4123a ; bpl.b $41240 */
            r->d[7] = 0u;                                          /* 0x04123A moveq #$0, d7 */
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x04123C addq.w #$1, d2 */
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u)); /* 0x04123E addq.w #$1, d3 */
        }
    }
    {
        uint8_t b = (uint8_t)(r->d[7] >> 16);                      /* 0x041240..0x041248 swap d7 ; move.b/lsl.w/move.b d4 ; swap d7 */
        uint16_t hi = (uint16_t)(((uint16_t)b << 8) | b);
        r->d[4] = ((uint32_t)hi << 16) | 0xFB01u;                  /* 0x04124A..0x04124C swap d4 ; move.w #$fb01, d4 */
    }
    push_long(m, r, 0x00041256u);                                  /* 0x041250 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x041256 move.w #$1, -(a7) */
    push_long(m, r, 0x0004125Eu);                                  /* 0x04125A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
