/* ROM 0x0432DE: stage-3 boss phase tick.  D0 = A5-0x2964 (phase clock) +
 * $C(A4) (X) - $14(A4) (Z); while it is below 0x2000 it goes straight to the
 * shared boss finish 0x0444D4 (draw callback at $7C(A4) then the 0x0445EA
 * tick).  Otherwise it arms the next state 0x04331A with callback 0x044560,
 * clears $1C(A4), sets $8C(A4) = 0x20 and the $62(A4) countdown to 0x20, flags
 * $70(A4), and on the first tick (countdown != 0) advances X by A5-0x294C
 * before running the same finish.  All 30 captured calls take the blt path at
 * 0x0432F0; the timer-expired path (0x04331E bmi -> 0x04332C, the stage-3
 * boss script) is not reached by any capture. */
#include "gl_auto.h"

/* ROM 0x0444D4: shared boss finish: call the draw callback stored at $7C(A4)
 * (return address 0x0444DA) and tail-jump into the 0x0445EA body. */
static int boss_finish_0432DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t cb;

    push_long(m, r, 0x000444DAu);                  /* 0x0444D4 jsr ([$7c,a4]) */
    cb = rd32(m, a4 + 0x7Cu);
    if (cb == 0x00044580u) {
        if (Gl_044580(m, r))
            return -1;
    } else if (cb == 0x00044560u) {
        if (Gl_044560(m, r))
            return -1;
    } else if (cb == 0x000445BCu) {
        if (Gl_0445BC(m, r))
            return -1;
    } else if (cb == 0x000445DAu) {
        r->d[0] = rd32(m, a4 + 0x18u);             /* 0x0445DA movem.l $18(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x0445E0 add.l d0,$8(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x0445E4 add.l d1,$c(a4) */
        r->a[7] += 4u;                             /* 0x0445E8 rts */
    } else {
        return -1;                                 /* callback not translated */
    }

    return Gl_0445EA(m, r);                        /* 0x0444DA bra.w $445ea */
}

int Gl_0432DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, a5 - 0x2964u) + rd32(m, a4 + 0x0Cu) - rd32(m, a4 + 0x14u); /* 0x0432DE..0x0432E6 */
    r->d[0] = d0;
    if ((int32_t)d0 < 0x2000)                      /* 0x0432EA cmpi.l; 0x0432F0 blt.w */
        return boss_finish_0432DE(m, r);

    wr32(m, a4 + 0x04u, 0x0004331Au);              /* 0x0432F4 move.l #$4331a,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044560u);              /* 0x0432FC move.l #$44560,$7c(a4) */
    wr32(m, a4 + 0x1Cu, 0u);                       /* 0x043304 clr.l $1c(a4) */
    wr32(m, a4 + 0x8Cu, 0x00000020u);              /* 0x043308 move.l #$20,$8c(a4) */
    wr16(m, a4 + 0x62u, 0x0020u);                  /* 0x043310 move.w #$20,$62(a4) */
    wr8(m, a4 + 0x70u, 0xFFu);                     /* 0x043316 st.b $70(a4) */

    {   /* 0x04331A subq.w #$1,$62(a4) */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
        wr16(m, a4 + 0x62u, w);
        if ((int16_t)w < 0) {                      /* 0x04331E bmi.b $4332c */
            /* 0x04332C: the stage-3 boss script (0x04332C..0x043976), no
             * capture reaches it yet, not counted. */
            return -1;
        }
    }

    d0 = rd32(m, a5 - 0x294Cu);                    /* 0x043320 move.l -$294c(a5),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x043324 add.l d0,$c(a4) */
    return boss_finish_0432DE(m, r);               /* 0x043328 bra.w $444d4 */
}
