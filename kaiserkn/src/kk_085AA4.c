#include "kk_auto.h"

/* ROM 0x085AA6: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_085AA4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00085AA6u: goto L085AA6;
    case 0x00085ABCu: goto L085ABC;
    case 0x00085AD6u: goto L085AD6;
    case 0x00085AD8u: goto L085AD8;
    case 0x00085AF2u: goto L085AF2;
    case 0x00085AF8u: goto L085AF8;
    case 0x00085AFAu: goto L085AFA;
    case 0x00085B14u: goto L085B14;
    case 0x00085B2Eu: goto L085B2E;
    case 0x00085B32u: goto L085B32;
    case 0x00085B3Au: goto L085B3A;   /* stored in -$c(a2) by 0x085A8C and 0x085B32 */
    default: return -1;
    }
L085AA6:
    /* 0x085AA6 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x085AA8 move.w #$e0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0xE0u);
    /* 0x085AAC lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x085AB2 lea.l $2(a2), a1 */ r->a[1] = r->a[2] + 0x2u;
    /* 0x085AB6 jsr $2a060.l */ push_long(m, r, 0x00085ABCu); r->pc = 0x0002A060u; return 0;
L085ABC:
    /* 0x085ABC move.w #$7d80, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7D80u);
    /* 0x085AC0 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x085AC2 move.w #$e0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0xE0u);
    /* 0x085AC6 lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x085ACC lea.l $102(a2), a1 */ r->a[1] = r->a[2] + 0x102u;
    /* 0x085AD0 jsr $2a060.l */ push_long(m, r, 0x00085AD6u); r->pc = 0x0002A060u; return 0;
L085AD6:
    /* 0x085AD6 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L085AD8:
    /* 0x085AD8 subq.w #$2, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) - 0x2u);
    /* 0x085ADA move.w #$7d00, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7D00u);
    /* 0x085ADE moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x085AE0 move.w (a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x085AE2 lea.l $85b3c.l, a0 */ r->a[0] = 0x00085B3Cu;
    /* 0x085AE8 lea.l $82(a2), a1 */ r->a[1] = r->a[2] + 0x82u;
    /* 0x085AEC jsr $2a060.l */ push_long(m, r, 0x00085AF2u); r->pc = 0x0002A060u; return 0;
L085AF2:
    /* 0x085AF2 cmpi.w #$70, (a2) */ take = rd16(m, r->a[2]) < 0x70u;
    /* 0x085AF6 bcs.b $85afa */ if (take) goto L085AFA;
L085AF8:
    /* 0x085AF8 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L085AFA:
    /* 0x085AFA move.w #$3800, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x3800u);
    /* 0x085AFE moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x085B00 move.w (a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x085B02 asl.w #$1, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[2] << 0x1u);
    /* 0x085B04 lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x085B0A lea.l $2(a2), a1 */ r->a[1] = r->a[2] + 0x2u;
    /* 0x085B0E jsr $2a060.l */ push_long(m, r, 0x00085B14u); r->pc = 0x0002A060u; return 0;
L085B14:
    /* 0x085B14 move.w #$7d80, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x7D80u);
    /* 0x085B18 moveq #$1f, d1 */ r->d[1] = 0x1Fu;
    /* 0x085B1A move.w (a2), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x085B1C asl.w #$1, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint32_t)(uint16_t)r->d[2] << 0x1u);
    /* 0x085B1E lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x085B24 lea.l $102(a2), a1 */ r->a[1] = r->a[2] + 0x102u;
    /* 0x085B28 jsr $2a060.l */ push_long(m, r, 0x00085B2Eu); r->pc = 0x0002A060u; return 0;
L085B2E:
    /* 0x085B2E tst.w (a2) */ take = rd16(m, r->a[2]) != 0u;
    /* 0x085B30 bne.b $85b3a */ if (take) goto L085B3A;
L085B32:
    /* 0x085B32 move.l #$85b3a, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00085B3Au);
L085B3A:
    /* 0x085B3A rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
