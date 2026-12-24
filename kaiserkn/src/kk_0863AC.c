#include "kk_auto.h"

/* ROM 0x0863AE: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0863AC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000863AEu: goto L0863AE;
    case 0x000863BCu: goto L0863BC;
    case 0x000863ECu: goto L0863EC;
    default: return -1;
    }
L0863AE:
    /* 0x0863AE move.w (a2), d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x0863B0 move.w #$c8, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0xC8u);
L0863B4:
    /* 0x0863B4 move.w d6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6]);
    /* 0x0863B6 jsr $2a182.l */ push_long(m, r, 0x000863BCu); r->pc = 0x0002A182u; return 0;
L0863BC:
    /* 0x0863BC move.l d0, d1 */ r->d[1] = r->d[0];
    /* 0x0863BE move.w d0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x0863C0 asr.w #$4, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)r->d[2] >> 0x4u);
    /* 0x0863C2 add.w d5, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[5]);
    /* 0x0863C4 muls.w d2, d0 */ r->d[0] = (int32_t)(int16_t)(uint16_t)r->d[0] * (int16_t)(uint16_t)r->d[2];
    /* 0x0863C6 swap d0 */ r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x0863C8 add.w (a3)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3])); r->a[3] += 2u;
    /* 0x0863CA eori.w #$3f, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] ^ 0x3Fu);
    /* 0x0863CE move.w d0, (a4)+ */ wr16(m, r->a[4], (uint16_t)r->d[0]); r->a[4] += 2u;
    /* 0x0863D0 divs.w d7, d1 */ { int64_t v = (int32_t)r->d[1], divisor = (int16_t)(uint16_t)r->d[7]; if (!divisor) return -1; int64_t q = v / divisor; if (q >= -32768 && q <= 32767) r->d[1] = ((uint32_t)(v % divisor) << 16) | (uint16_t)q; } /* a zero divide is an endless trap of the game */
    /* 0x0863D2 addi.b #$80, d1 */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x80u);
    /* 0x0863D6 move.b d1, $1(a1) */ wr8(m, r->a[1] + 0x1u, (uint8_t)r->d[1]);
    /* 0x0863DA addq.w #$2, a1 */ r->a[1] = r->a[1] + (int16_t)0x2u;
    /* 0x0863DC subi.w #$14, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 0x14u);
    /* 0x0863E0 dbra d4, $863b4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); if ((uint16_t)r->d[4] != 0xFFFFu) goto L0863B4;
    /* 0x0863E4 btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) != 0u;
    /* 0x0863EA bne.b $863ee */ if (take) goto L0863EE;
L0863EC:
    /* 0x0863EC addq.w #$2, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + 0x2u);
L0863EE:
    /* 0x0863EE rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
