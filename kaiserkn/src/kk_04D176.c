/* ROM 0x04D176: darken D0+1 colors from A2 to A0 by 1/16, then queue their upload, waiting a frame while the queue is full (yields; resumes at 0x04D1B0) */
#include "kk_auto.h"

int Kk_04D176(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0004D1B0u: goto L_04D1B0;
    default: goto L_04D176;
    }

L_04D176:
    r->a[3] = r->a[0];                                                 /* 0x04D176 lea.l (a0), a3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                    /* 0x04D178 move.w d0, d3 */
L_04D17A:
    r->d[1] = rd32(m, r->a[2]);                                        /* 0x04D17A move.l (a2)+, d1 */
    r->a[2] += 4u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x04D17C move.b d1, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x04D17E move.b d1, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 4); /* 0x04D180 lsr.b #$4, d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - (uint8_t)r->d[2]); /* 0x04D182 sub.b d2, d1 */
    r->d[1] = (uint32_t)((r->d[1] >> 8) | (r->d[1] << 24));            /* 0x04D184 ror.l #$8, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x04D186 move.b d1, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 4); /* 0x04D188 lsr.b #$4, d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - (uint8_t)r->d[2]); /* 0x04D18A sub.b d2, d1 */
    r->d[1] = (uint32_t)((r->d[1] >> 8) | (r->d[1] << 24));            /* 0x04D18C ror.l #$8, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x04D18E move.b d1, d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[2] >> 4); /* 0x04D190 lsr.b #$4, d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - (uint8_t)r->d[2]); /* 0x04D192 sub.b d2, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x04D194 swap d1 */
    wr32(m, r->a[3], r->d[1]);                                         /* 0x04D196 move.l d1, (a3)+ */
    r->a[3] += 4u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x04D198 dbra d3, $4d17a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_04D17A;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D19C swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x04D19E clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D1A0 swap d0 */
L_04D1A2:
    push_long(m, r, 0x0004D1A6u);                                      /* 0x04D1A2..0x04D1A6 jsr $2cc2.w ; beq.b $4d1b4 */
    if (Kk_002CC2(m, r) < 0) return -1;
    if (r->d[1] == 0u) goto L_04D1B4;
    push_word(m, r, 0x0001u);                                          /* 0x04D1A8 move.w #$1, -(a7) */
    push_long(m, r, 0x0004D1B0u);                                      /* 0x04D1AC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04D1B0:
    r->a[7] += 2u;                                                     /* 0x04D1B0 addq.l #$2, a7 */
    goto L_04D1A2;                                                     /* 0x04D1B2 bra.b $4d1a2 */
L_04D1B4:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D1B4 rts  */
    return 0;
}
