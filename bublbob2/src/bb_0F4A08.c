/* ROM 0x0F4A08: resume point of the task body 0x0F49F2, right after the
 * $A010 at 0x0F4A04; it drops the word
 * argument a caller left below its return address, resets the sound board
 * through 0x0F41B8 (clear $C80000, zero the 2 KiB command DPRAM at
 * $C00000, point A5-0x7348 at the song table 0x0E8000 because the ROM word
 * at 0x324 is zero, clear the mute flag A5-0x7344) and pushes the 0x18-frame
 * delay for the Line-A $A010 task yield at 0x0F4A12.
 *
 * Captured region 0x0F4A08-0x0F4A12 (injection exit at the $A010 trap, which
 * suspends the task and never returns to this call); the rest of the body
 * resumes at 0x0F4A16 in a later frame and is not covered here. */
#include "bb_auto.h"

/* ROM 0x0F41B8: initialise the sound interface: clear the word at $C80000,
 * zero the 0x200-long command block at $C00000, then select the song/command
 * table from the boot flag at ROM 0x324 (0 = the built-in table 0x0E8000,
 * stored at A5-0x7348) and clear the mute byte A5-0x7344.  All registers are
 * saved and restored, so only the memory changes and the flags survive. */
static int h_0F41B8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;
    unsigned i;

    r->a[7] = sp - 60u;                        /* 0x0F41B8 movem.l d0-d7/a0-a6,-(a7) */
    for (i = 0; i < 8u; ++i)
        wr32(m, sp - 60u + 4u * i, r->d[i]);
    for (i = 0; i < 7u; ++i)
        wr32(m, sp - 28u + 4u * i, r->a[i]);

    wr16(m, 0x00C80000u, 0u);                  /* 0x0F41BC clr.w $c80000.l */
    a0 = 0x00C00000u;                          /* 0x0F41C2 lea $c00000.l,a0 */
    r->d[1] = 0u;                              /* 0x0F41CC moveq #0,d1 */
    for (d0 = 0x01FFu;;) {                     /* 0x0F41C8/0x0F41CE-0x0F41D0 */
        wr32(m, a0, r->d[1]);                  /* 0x0F41CE move.l d1,(a0)+ */
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;    /* dbra ends with D0.w = 0xFFFF */

    if (rd32(m, 0x00000324u) != 0u) {          /* 0x0F41D4 tst.l $324.w */
        /* 0x0F41DA-0x0F4224: the "TAITO" signature check and 0x0F4AFC
         * (no capture reaches it yet, not counted). */
        return -1;
    }
    wr32(m, r->a[5] - 0x7348u, 0x000E8000u);   /* 0x0F4226 move.l #$e8000,-$7348(a5) */
    wr8(m, r->a[5] - 0x7344u, 0u);             /* 0x0F422E clr.b -$7344(a5) */
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | 0x0004u); /* CLR sets Z, clears NVC */

    for (i = 0; i < 8u; ++i)                   /* 0x0F4232 movem.l (a7)+,d0-d7/a0-a6 */
        r->d[i] = rd32(m, sp - 60u + 4u * i);
    for (i = 0; i < 7u; ++i)
        r->a[i] = rd32(m, sp - 28u + 4u * i);
    r->a[7] = sp + 4u;                         /* 0x0F4236 rts */
    return 0;
}

int Bb_0F4A08(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x0F4A08 addq.l #2,a7 */
    push_long(m, r, 0x000F4A0Eu);              /* 0x0F4A0A jsr $f41b8(pc) */
    if (h_0F41B8(m, r) < 0)
        return -1;
    push_word(m, r, 0x0018u);                  /* 0x0F4A0E move.w #$18,-(a7) */
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | 0x0000u); /* MOVE.W #$18 sets NZ */
    /* exit PC 0x0F4A12 (dc.w $a010): SP points at the pushed delay word. */
    return 0;
}
