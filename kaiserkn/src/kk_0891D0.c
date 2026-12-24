#include "kk_auto.h"

/* ROM 0x0891D0: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0891D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000891D0u: goto L0891D0;
    case 0x0008922Eu: goto L08922E;
    case 0x0008925Au: goto L08925A;
    default: return -1;
    }
L0891D0:
    /* 0x0891D0 link.w a6, #$fef8 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 264u;
    /* 0x0891D4 clr.l -$108(a6) */ wr32(m, r->a[6] - 0x108u, 0u);
    /* 0x0891D8 clr.l -$104(a6) */ wr32(m, r->a[6] - 0x104u, 0u);
    /* 0x0891DC move.w #$3f, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x3Fu);
    /* 0x0891E0 move.l #$10000, d3 */ r->d[3] = 0x00010000u;
    /* 0x0891E6 lea.l -$100(a6), a0 */ r->a[0] = r->a[6] - 0x100u;
L0891EA:
    /* 0x0891EA move.l d3, d0 */ r->d[0] = r->d[3];
    /* 0x0891EC lsr.l #$8, d0 */ r->d[0] = (uint32_t)r->d[0] >> 0x8u;
    /* 0x0891EE move.l #$10000, d1 */ r->d[1] = 0x00010000u;
    /* 0x0891F4 divu.w d0, d1 */ { uint64_t v = (uint32_t)r->d[1], divisor = (uint16_t)(uint16_t)r->d[0]; if (!divisor) return -1; uint64_t q = v / divisor; if (q <= 65535u) r->d[1] = ((uint32_t)(v % divisor) << 16) | (uint16_t)q; } /* a zero divide is an endless trap of the game */
    /* 0x0891F6 neg.w d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[1]);
    /* 0x0891F8 addi.w #$100, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x100u);
    /* 0x0891FC move.w d1, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x0891FE lsl.w #$8, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[0] << 0x8u);
    /* 0x089200 move.b #$80, d0 */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0x80u);
    /* 0x089204 move.w d0, (a0)+ */ wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;
    /* 0x089206 mulu.w #$af, d1 */ r->d[1] = (uint32_t)(uint16_t)(uint16_t)r->d[1] * (uint16_t)0xAFu;
    /* 0x08920A not.b d1 */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(~(uint8_t)r->d[1]);
    /* 0x08920C asr.w #$2, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)r->d[1] >> 0x2u);
    /* 0x08920E move.w d1, (a0)+ */ wr16(m, r->a[0], (uint16_t)r->d[1]); r->a[0] += 2u;
    /* 0x089210 addi.l #$400, d3 */ r->d[3] = r->d[3] + 0x400u;
    /* 0x089216 dbra d4, $891ea */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); if ((uint16_t)r->d[4] != 0xFFFFu) goto L0891EA;
L08921A:
    /* 0x08921A move.l -$104(a6), -$108(a6) */ wr32(m, r->a[6] - 0x108u, rd32(m, r->a[6] - 0x104u));
    /* 0x089220 move.l -$7ecc(a5), -$104(a6) */ wr32(m, r->a[6] - 0x104u, rd32(m, r->a[5] - 0x7ECCu));
    /* 0x089226 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08922A jsr $a86.w */ push_long(m, r, 0x0008922Eu); r->pc = 0xA86u; return 0;
L08922E:
    /* 0x08922E addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089230 move.w -$108(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x108u));
    /* 0x089234 neg.w d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[5]);
    /* 0x089236 move.w d5, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5]);
    /* 0x089238 addi.w #$2f, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + 0x2Fu);
    /* 0x08923C addi.w #$b0, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0xB0u);
    /* 0x089240 lea.l $62a400.l, a1 */ r->a[1] = 0x0062A400u;
    /* 0x089246 adda.w -$7ef8(a5), a1 */ r->a[1] = r->a[1] + (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    /* 0x08924A lea.l -$100(a6), a0 */ r->a[0] = r->a[6] - 0x100u;
    /* 0x08924E move.w #$3f, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x3Fu);
    /* 0x089252 move.w #$df, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0xDFu);
L089256:
    /* 0x089256 cmp.w d3, d5 */ take = (uint16_t)r->d[5] > (uint16_t)r->d[3];
    /* 0x089258 bhi.b $89266 */ if (take) goto L089266;
L08925A:
    /* 0x08925A move.w (a0), $e000(a1, d5.w * 2) */ wr16(m, r->a[1] - 0x2000u + (uint32_t)(int16_t)r->d[5] * 2u, rd16(m, r->a[0]));
    /* 0x089260 move.w $2(a0), (a1, d5.w * 2) */ wr16(m, r->a[1] + (uint32_t)(int16_t)r->d[5] * 2u, rd16(m, r->a[0] + 0x2u));
L089266:
    /* 0x089266 cmp.w d3, d6 */ take = (uint16_t)r->d[6] > (uint16_t)r->d[3];
    /* 0x089268 bhi.b $89276 */ if (take) goto L089276;
    /* 0x08926A move.w (a0), $e000(a1, d6.w * 2) */ wr16(m, r->a[1] - 0x2000u + (uint32_t)(int16_t)r->d[6] * 2u, rd16(m, r->a[0]));
    /* 0x089270 move.w $2(a0), (a1, d6.w * 2) */ wr16(m, r->a[1] + (uint32_t)(int16_t)r->d[6] * 2u, rd16(m, r->a[0] + 0x2u));
L089276:
    /* 0x089276 subq.w #$1, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] - 0x1u);
    /* 0x089278 addq.w #$1, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x1u);
    /* 0x08927A addq.l #$4, a0 */ r->a[0] = r->a[0] + 0x4u;
    /* 0x08927C dbra d4, $89256 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); if ((uint16_t)r->d[4] != 0xFFFFu) goto L089256;
    /* 0x089280 bra.b $8921a */ goto L08921A;
}
