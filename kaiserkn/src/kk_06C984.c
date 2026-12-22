/* ROM 0x06C984: count frames then signal bit 2 until bit 7 is set. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06C984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int nonzero;
    int borrow;
    switch (r->pc) {
    case 0x06C984u: goto L_06C984;
    case 0x06C994u: goto L_06C994;
    case 0x06C9B8u: goto L_06C9B8;
    default: return -1;
    }
L_06C984:
    r->d[0] = rd32(m, a5 + 0x6A64u);                             /* 0x06C984 move.l $6a64(a5), d0 */
    wr32(m, a5 + 0x6A68u, 0u);                                   /* 0x06C988 clr.l $6a68(a5) */
L_06C98C:
    push_word(m, r, 0x00000001u);                                /* 0x06C98C move.w #$1, -(a7) */
    push_long(m, r, 0x0006C994u);                                /* 0x06C990 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06C994:
    r->a[7] += 2u;                                               /* 0x06C994 addq.l #$2, a7 */
    wr32(m, a5 + 0x6A68u, rd32(m, a5 + 0x6A68u) + 1u);           /* 0x06C996 addq.l #$1, $6a68(a5) */
    borrow = r->d[0] == 0u; r->d[0]--;                           /* 0x06C99A subq.l #$1, d0 */
    if (!borrow) goto L_06C98C;                                  /* 0x06C99C bcc.b $6c98c */
    wr32(m, a5 + 0x6A64u, rd32(m, a5 + 0x6A64u) + 1u);           /* 0x06C99E addq.l #$1, $6a64(a5) */
L_06C9A2:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x06C9A2 bset.b #$2, $67c2(a5) */
    nonzero = (rd8(m, a5 + 0x67C2u) & 0x80u) != 0u;              /* 0x06C9A8 btst.b #$7, $67c2(a5) */
    if (nonzero) goto L_06C9C2;                                  /* 0x06C9AE bne.b $6c9c2 */
    push_word(m, r, 0x00000001u);                                /* 0x06C9B0 move.w #$1, -(a7) */
    push_long(m, r, 0x0006C9B8u);                                /* 0x06C9B4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06C9B8:
    r->a[7] += 2u;                                               /* 0x06C9B8 addq.l #$2, a7 */
    wr32(m, a5 + 0x6A68u, rd32(m, a5 + 0x6A68u) + 1u);           /* 0x06C9BA addq.l #$1, $6a68(a5) */
    goto L_06C9A2;                                               /* 0x06C9BE bra.w $6c9a2 */
L_06C9C2:
    push_long(m, r, 0x0006C9C6u);                                /* 0x06C9C2 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
