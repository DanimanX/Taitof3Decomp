/* ROM 0x0055B6: mid-routine entry reached after a save of D0/D1/A0/A1:
 * redraw one tile row from the byte at A5-0x5D9B (0x402265) through the
 * shared hex-digit printer, restore the saved registers, count down the
 * low word of D0 and, if it did not go negative, yield via 0x14F2 and loop
 * back to 0x559C.  The captured calls all take the bmi -> rts exit. */
#include "gl_auto.h"

int Gl_0055B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint16_t w;

    /* 0x0055B6 move.w #$4600,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4600u;
    /* 0x0055BA lea.l $61C680.l,a0 */
    r->a[0] = 0x0061C680u;
    /* 0x0055C0 move.b -$5D9B(a5),d0 */
    d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x5D9Bu);
    r->d[0] = d0;

    /* 0x0055C4 jsr $1576? no: $1E50 -- push D2.w and count 1, ror.l #8,
     * then enter the shared digit loop 0x001E74. */
    push_long(m, r, 0x0055CAu);                       /* 0x0055C4 jsr $1E50 */
    push_word(m, r, (uint16_t)r->d[2]);               /* 0x001E50 move.w d2,-(a7) */
    push_word(m, r, 1u);                              /* 0x001E52 move.w #$1,-(a7) */
    d0 = (d0 >> 8) | (d0 << 24);                      /* 0x001E56 ror.l #$8,d0 */
    r->d[0] = d0;
    if (Gl_001E74(m, r) < 0)                          /* 0x001E58 bra.b $1e74 */
        return -1;

    /* 0x0055CA movem.l (a7)+,{d0 d1 a0 a1} */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x0055CE subq.w #$1,d0 */
    w = (uint16_t)((r->d[0] & 0xFFFFu) - 1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w < 0) {                             /* 0x0055D0 bmi.b $0055E0 */
        r->a[7] += 4u;                                /* 0x0055E0 rts */
        return 0;
    }

    /* 0x0055D2 move.w #$1,-(a7) ; 0x0055D6 jsr $14F2 */
    push_word(m, r, 1u);
    push_long(m, r, 0x0055DCu);
    if (Gl_0014F2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                    /* 0x0055DC addq.l #$2,a7 */
    return -1;                                        /* 0x0055DE bra.b $559C (no capture reaches it yet, not counted) */
}
