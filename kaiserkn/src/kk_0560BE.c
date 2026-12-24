/* ROM 0x0560BE: task body rotating/zooming BG transform into A5-0x7EE4/0x7EEC and queueing DMA over 16 frames */
#include "kk_auto.h"

int Kk_0560BE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0560F6u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0560F6 rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000560BEu: goto L_0560BE;
    case 0x000560C8u: goto L_0560C8;
    default: return -1;
    }

L_0560BE:
    r->d[5] = 0u;                                               /* 0x0560BE moveq #$0, d5 */

L_0560C0:
    push_word(m, r, 0x0001u);                                   /* 0x0560C0 move.w #$1, -(a7) */
    push_long(m, r, 0x000560C8u);                               /* 0x0560C4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0560C8:
    r->a[7] += 2u;                                              /* 0x0560C8 addq.l #$2, a7 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 8u);/* 0x0560CA addq.b #$8, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0xF000u)); /* 0x0560CC addi.w #$f000, d5 */
    r->d[4] = (uint16_t)r->d[5];                                /* 0x0560D0 moveq #$0, d4 ; 0x0560D2 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0099u);                       /* 0x0560D4 move.w #$99, d2 */
    r->d[3] = set_word(r->d[3], 0x0080u);                       /* 0x0560D8 move.w #$80, d3 */
    push_long(m, r, 0x000560E2u);                               /* 0x0560DC jsr $481ee.l */
    Kk_0481EE(m, r);
    push_long(m, r, 0x000560E8u);                               /* 0x0560E2 jsr $48246.l */
    Kk_048246(m, r);
    wr32(m, a5 - 0x7EE4u, r->d[2]);                             /* 0x0560E8 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                             /* 0x0560EC move.l d3, -$7eec(a5) */
    if ((uint8_t)r->d[5] < 0x80u) {                             /* 0x0560F0 cmpi.b #$80, d5 ; 0x0560F4 bcs.b $560c0 */
        goto L_0560C0;
    }
    r->pc = 0x000560F6u;                                        /* Stop before the return instruction. */
    return 0;
}
