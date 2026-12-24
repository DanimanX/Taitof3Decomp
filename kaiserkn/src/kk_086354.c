#include "kk_auto.h"

/* ROM 0x086356: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_086354(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00086356u: goto L086356;
    case 0x00086364u: goto L086364;
    case 0x00086396u: goto L086396;
    default: return -1;
    }
L086356:
    /* 0x086356 move.w (a2), d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x086358 move.w #$c8, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0xC8u);
L08635C:
    /* 0x08635C move.w d6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6]);
    /* 0x08635E jsr $2a182.l */ push_long(m, r, 0x00086364u); r->pc = 0x0002A182u; return 0;
L086364:
    /* 0x086364 move.l d0, d1 */ r->d[1] = r->d[0];
    /* 0x086366 move.w d0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x086368 asr.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)r->d[2] >> 0x4u);
    /* 0x08636A add.w d5, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[5]);
    /* 0x08636C muls.w d2, d0 */ r->d[0] = (int32_t)(int16_t)(uint16_t)r->d[0] * (int16_t)(uint16_t)r->d[2];
    /* 0x08636E swap d0 */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x086370 neg.w d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]);
    /* 0x086372 add.w (a3)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3])); r->a[3] += 2u;
    /* 0x086374 eori.w #$3f, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] ^ 0x3Fu);
    /* 0x086378 move.w d0, (a4)+ */ wr16(m, r->a[4], (uint16_t)r->d[0]); r->a[4] += 2u;
    /* 0x08637A divs.w d7, d1 */ { int64_t v = (int32_t)r->d[1], divisor = (int16_t)(uint16_t)r->d[7]; if (!divisor) return -1; int64_t q = v / divisor; if (q >= -32768 && q <= 32767) r->d[1] = ((uint32_t)(v % divisor) << 16) | (uint16_t)q; } /* a zero divide is an endless trap of the game */
    /* 0x08637C addi.b #$80, d1 */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x80u);
    /* 0x086380 move.b d1, $1(a1) */ wr8(m, r->a[1] + 0x1u, (uint8_t)r->d[1]);
    /* 0x086384 addq.w #$2, a1 */ r->a[1] = r->a[1] + (int16_t)0x2u;
    /* 0x086386 subi.w #$14, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 0x14u);
    /* 0x08638A dbra d4, $8635c */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); if ((uint16_t)r->d[4] != 0xFFFFu) goto L08635C;
    /* 0x08638E btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) != 0u;
    /* 0x086394 bne.b $86398 */ if (take) goto L086398;
L086396:
    /* 0x086396 addq.w #$2, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + 0x2u);
L086398:
    /* 0x086398 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
