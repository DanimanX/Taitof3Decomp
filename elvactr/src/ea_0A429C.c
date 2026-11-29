/* ROM 0x0A429C: hand the eight task masks 0x10, 0x20, 0x40, 0x08, 0x80, 0x400,
 * 0x100 and 0x04 to the TRAP #2 handler (0x13B8), which drops them from the
 * kernel's task mask at A5-0x7D0C:
 *
 *   0A429C  move.l #mask,-(a7) ; trap #2 ; addq.l #4,a7    (x8)
 *   0A42EC  rts
 *
 * TRAP #2 (0x0013B8): raise IPL, save D0/D1, take the mask argument, clear the
 * bit of the running task (word A5-0x7D0E) and bit 0 from it, and AND its
 * complement into the mask at A5-0x7D0C; then rte. No other register or RAM
 * state survives the handler. */
#include "ea_auto.h"

/* .b write to a data register: only the low byte changes. */
static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | (uint32_t)v;
}

/* 0x0013B8: TRAP #2. `arg` is the long the caller pushed; the handler reads it
 * from its frame, clears the running task's bit and bit 0, and removes those
 * tasks from the mask at A5-0x7D0C. D0/D1 are saved and SR comes back through
 * the rte, so only that mask word changes. */
static void trap02_release(const f3mem_t *m, f3regs_t *r, uint32_t arg)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = arg;
    uint16_t d1 = rd16(m, a5 - 0x7D0Eu);              /* 0x0013C4 move.w -$7d0e(a5),d1 */

    d0 = set_byte(d0, (uint8_t)((uint8_t)d0 & (uint8_t)~(1u << (d1 & 7u)))); /* 0x0013C8 bclr.b */
    d0 &= 0xFFFFFFFEu;                                /* 0x0013CA andi.l #$fffffffe */
    d0 = ~d0;                                         /* 0x0013D0 not.l */
    wr32(m, a5 - 0x7D0Cu, rd32(m, a5 - 0x7D0Cu) & d0); /* 0x0013D2 and.l d0 */
}

int Ea_0A429C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    static const uint32_t masks[8] = {
        0x00000010u, 0x00000020u, 0x00000040u, 0x00000008u,
        0x00000080u, 0x00000400u, 0x00000100u, 0x00000004u
    };

    for (unsigned i = 0; i < 8u; i++) {
        push_long(m, r, masks[i]);                    /* 0x0A429C move.l #mask,-(a7) */
        trap02_release(m, r, masks[i]);               /* 0x0A42A2 trap #2 */
        r->a[7] += 4u;                                /* 0x0A42A4 addq.l #4,a7 */
    }
    r->a[7] = e + 4u;                                 /* 0x0A42EC rts */
    return 0;
}
