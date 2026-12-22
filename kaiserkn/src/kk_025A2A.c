/* ROM 0x025A2A: draws the round timer D6:D7 (blinks a warning below 20), waits one frame and returns to the timer task */
#include "kk_auto.h"

int Kk_025A2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00025A2Au: goto L_025A2A;
    case 0x00025AA4u: goto L_025AA4;
    default: return -1;
    }

L_025A2A:
    push_long(m, r, r->d[1]);                                          /* 0x025A2A movem.l d1, -(a7) */
    if (rd8(m, a5 + 0x139Au) != 0u) goto L_025A64;                     /* 0x025A2E..0x025A32 tst.b $139a(a5) ; bne.b $25a64 */
    if (rd8(m, a5 + 0x40C2u) != 0u) goto L_025A64;                     /* 0x025A34..0x025A38 tst.b $40c2(a5) ; bne.b $25a64 */
    if ((int16_t)r->d[6] > 1) goto L_025A64;                           /* 0x025A3A..0x025A3E cmpi.w #$1, d6 ; bgt.b $25a64 */
    r->a[4] += 1u;                                                     /* 0x025A40 addq.w #$1, a4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->a[4]);                    /* 0x025A42 move.w a4, d0 */
    if ((r->d[0] & 0x2u) != 0u) goto L_025A56;                         /* 0x025A44..0x025A48 btst.b #$1, d0 ; bne.b $25a56 */
    r->d[0] = 0x1580001Fu;                                             /* 0x025A4A move.l #$1580001f, d0 */
    push_long(m, r, 0x00025A54u);                                      /* 0x025A50 jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) return -1;
    goto L_025A64;                                                     /* 0x025A54 bra.b $25a64 */
L_025A56:
    r->d[0] = 0x1580001Eu;                                             /* 0x025A56 move.l #$1580001e, d0 */
    r->a[0] = 0x00025AA8u;                                             /* 0x025A5C lea.l $25aa8(pc), a0 */
    push_long(m, r, 0x00025A64u);                                      /* 0x025A60 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
L_025A64:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x025A64 move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1327u)); /* 0x025A66 addi.w #$1327, d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                              /* 0x025A6A move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], 0x00C8u);                              /* 0x025A6E move.w #$c8, d3 */
    r->d[4] = set_word(r->d[4], 0x00FFu);                              /* 0x025A72 move.w #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x0358u);                              /* 0x025A76 move.w #$358, d5 */
    push_long(m, r, 0x00025A7Eu);                                      /* 0x025A7A jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x025A7E move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1331u)); /* 0x025A80 addi.w #$1331, d0 */
    r->d[2] = set_word(r->d[2], 0x00A0u);                              /* 0x025A84 move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], 0x00C8u);                              /* 0x025A88 move.w #$c8, d3 */
    r->d[4] = set_word(r->d[4], 0x00FFu);                              /* 0x025A8C move.w #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x0358u);                              /* 0x025A90 move.w #$358, d5 */
    push_long(m, r, 0x00025A98u);                                      /* 0x025A94 jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x025A98 movem.l (a7)+, d1 */
    push_word(m, r, 0x0001u);                                          /* 0x025A9C move.w #$1, -(a7) */
    push_long(m, r, 0x00025AA4u);                                      /* 0x025AA0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_025AA4:
    r->a[7] += 2u;                                                     /* 0x025AA4 addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                     /* 0x025AA6 rts  */
    return 0;
}
