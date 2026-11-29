/* ROM 0x0A5968: enable nine IRQ/device bits in the mask long at A5-0x7D0C.
 * Each block pushes one mask bit, takes TRAP #2 and drops the argument again;
 * the kernel's TRAP #2 handler (0x0013B8) computes
 *
 *   D0 = (arg with bit (A5-0x7D0E & 7) of its low byte cleared) & ~1
 *   A5-0x7D0C &= ~D0
 *
 * and returns with D0/D1 restored, so only the mask long changes. The bits are
 * cleared in this order: 0x10 0x20 0x40 0x08 0x80 0x200 0x400 0x100 0x04. */
#include "ea_auto.h"

/* 0x0013B8 TRAP #2 handler: clear the argument's bits in the A5-0x7D0C mask.
 * The pushed long sits 8 bytes above the 8-byte format-0 exception frame, and
 * the handler reads A5-0x7D0E for the single bit that bclr.b skips. */
static void s_trap2_disable(const f3mem_t *m, uint32_t a5, uint32_t arg)
{
    uint32_t d0 = arg;
    uint32_t d1 = rd16(m, a5 - 0x7D0Eu);           /* 0x0013C4 move.w -$7d0e(a5),d1 */
    uint8_t lo = (uint8_t)(d0 & 0xFFu);

    lo = (uint8_t)(lo & ~(1u << (d1 & 7u)));       /* 0x0013C8 bclr.b d1,d0 */
    d0 = (d0 & 0xFFFFFF00u) | lo;
    d0 &= ~1u;                                     /* 0x0013CA andi.l #$fffffffe,d0 */
    d0 = ~d0;                                      /* 0x0013D0 not.l d0 */
    wr32(m, a5 - 0x7D0Cu, rd32(m, a5 - 0x7D0Cu) & d0); /* 0x0013D2 and.l d0,-$7d0c(a5) */
}

int Ea_0A5968(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    s_trap2_disable(m, a5, 0x00000010u);           /* 0x0A5968 move.l #$10,-(a7) ; trap #2 */
    s_trap2_disable(m, a5, 0x00000020u);           /* 0x0A5972 */
    s_trap2_disable(m, a5, 0x00000040u);           /* 0x0A597C */
    s_trap2_disable(m, a5, 0x00000008u);           /* 0x0A5986 */
    s_trap2_disable(m, a5, 0x00000080u);           /* 0x0A5990 */
    s_trap2_disable(m, a5, 0x00000200u);           /* 0x0A599A */
    s_trap2_disable(m, a5, 0x00000400u);           /* 0x0A59A4 */
    s_trap2_disable(m, a5, 0x00000100u);           /* 0x0A59AE */
    s_trap2_disable(m, a5, 0x00000004u);           /* 0x0A59B8 */
    r->a[7] += 4u;                                 /* 0x0A59C2 rts */
    return 0;
}
