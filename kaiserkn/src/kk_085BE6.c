#include "kk_auto.h"

/* ROM 0x085BE6: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_085BE6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00085BE6u: goto L085BE6;
    case 0x00085C18u: goto L085C18;
    case 0x00085C22u: goto L085C22;
    case 0x00085C2Au: goto L085C2A;
    case 0x00085C30u: goto L085C30;
    case 0x00085C3Eu: goto L085C3E;
    default: return -1;
    }
L085BE6:
    /* 0x085BE6 move.w $6(a3), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3] + 0x6u));
    /* 0x085BEA move.w $cc(a16, d0.w), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x00085CB8u + (uint32_t)(int16_t)r->d[0] * 1u));
    /* 0x085BF0 move.w (a3), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3]));
    /* 0x085BF2 move.w #$38, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x38u);
    /* 0x085BF6 move.l #$fffe, d4 */ r->d[4] = 0xFFFEu;
    /* 0x085BFC sub.w -$7ec4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EC4u));
    /* 0x085C00 muls.w $56f4(a5), d2 */ r->d[2] = (int32_t)(int16_t)(uint16_t)r->d[2] * (int16_t)rd16(m, r->a[5] + 0x56F4u);
    /* 0x085C04 asl.l #$4, d2 */ r->d[2] = (uint32_t)r->d[2] << 0x4u;
    /* 0x085C06 swap d2 */ r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    /* 0x085C08 addi.w #$a0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0xA0u);
    /* 0x085C0C move.w d2, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2]);
    /* 0x085C0E addi.w #$18, d6 */ r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0x18u);
    /* 0x085C12 cmpi.w #$170, d6 */ take = (uint16_t)r->d[6] >= 0x170u;
    /* 0x085C16 bcc.b $85c22 */ if (take) goto L085C22;
L085C18:
    /* 0x085C18 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x085C1C jsr $3e3c.l */ push_long(m, r, 0x00085C22u); r->pc = 0x3E3Cu; return 0;
L085C22:
    /* 0x085C22 btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) != 0u;
    /* 0x085C28 bne.b $85c50 */ if (take) goto L085C50;
L085C2A:
    /* 0x085C2A subq.w #$1, $4(a3) */ wr16(m, r->a[3] + 0x4u, rd16(m, r->a[3] + 0x4u) - 0x1u); take = (int16_t)rd16(m, r->a[3] + 0x4u) >= 0;
    /* 0x085C2E bpl.b $85c50 */ if (take) goto L085C50;
L085C30:
    /* 0x085C30 move.w $6(a3), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[3] + 0x6u));
    /* 0x085C34 addi.w #$6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x6u);
    /* 0x085C38 cmpi.w #$270, d0 */ take = (int16_t)((uint16_t)r->d[0]) < (int16_t)(0x270u);
    /* 0x085C3C blt.b $85c40 */ if (take) goto L085C40;
L085C3E:
    /* 0x085C3E moveq #$0, d0 */ r->d[0] = 0x0u;
L085C40:
    /* 0x085C40 move.w $85cb4(pc, d0.w), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x00085CB4u + (uint32_t)(int16_t)r->d[0] * 1u));
    /* 0x085C44 add.w d1, (a3) */ wr16(m, r->a[3], rd16(m, r->a[3]) + (uint16_t)r->d[1]);
    /* 0x085C46 move.w $85cb6(pc, d0.w), $4(a3) */ wr16(m, r->a[3] + 0x4u, rd16(m, 0x00085CB6u + (uint32_t)(int16_t)r->d[0] * 1u));
    /* 0x085C4C move.w d0, $6(a3) */ wr16(m, r->a[3] + 0x6u, (uint16_t)r->d[0]);
L085C50:
    /* 0x085C50 addq.w #$8, a3 */ r->a[3] = r->a[3] + (int16_t)0x8u;
    /* 0x085C52 cmpa.l a4, a3 */ take = r->a[3] < r->a[4];
    /* 0x085C54 bcs.w $85be6 */ if (take) goto L085BE6;
    /* 0x085C58 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
