/* ROM 0x062686: frame tick of the A4 object's "explosion/flash" countdown:
 * decrements the word at A4+0x15C, advances the byte phase counter A4+0x273
 * and, while that counter is below 0x10, latches A4+0x272 = 0xFF when the
 * global gate A5-0x34EF is clear. Depending on the phase it arms the sub-state
 * word A4+0x158 (1 at 0x10 and 0x4C, 2 at 0x14), waits for 0x50 to clear the
 * state, or runs the per-frame spawn test:
 *
 *   0x062706  A4+0x8A == 0: index the 0x06272E byte table with (A4+0x273)-0x14
 *   0x062766  A4+0x8A != 0: same index, but only every 4th step inside the
 *             window [A4+0x273-0x14, (A5-0x05F0 word)+0x10)
 * both converge on 0x062788 (spawn/whatever 0x03A3B8 does) or on the rts.
 * The two captured pairs take the 0x062766 route and leave at the 0x06277E
 * "d0 >= d1" rts, so 0x062788 on is not reached yet.
 */
#include "gl_auto.h"

int Gl_062686(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;
    uint8_t b;

    w = rd16(m, a4 + 0x015Cu);                      /* 0x062686 tst.w $15c(a4) */
    if ((w & 0x8000u) != 0u) {                      /* 0x06268A bmi.w $627dc */
        r->a[7] = sp + 4u;
        return 0;
    }
    wr16(m, a4 + 0x015Cu, (uint16_t)(w - 1u));      /* 0x06268E subq.w #1,$15c(a4) */

    b = (uint8_t)(rd8(m, a4 + 0x0273u) + 1u);       /* 0x062692 addq.b #1,$273(a4) */
    wr8(m, a4 + 0x0273u, b);
    if ((uint8_t)(b - 0x10u) < 0x80u) {             /* 0x062696 cmpi.b #$10 ; 0x06269C bpl */
        if (rd8(m, a5 - 0x34EFu) == 0u) {           /* 0x06269E tst.b -$34ef(a5) */
            wr8(m, a4 + 0x0272u, 0xFFu);            /* 0x0626A2 seq.b $272(a4) */
        } else {
            wr8(m, a4 + 0x0272u, 0x00u);
        }
    }

    if (rd8(m, a4 + 0x0272u) != 0u) {               /* 0x0626A6 tst.b $272(a4) ; 0x0626AA bne $626f0 */
        /* 0x0626F0 */
        if (b >= 0x50u) {                           /* 0x0626F0 cmpi.b #$50,$273(a4) ; 0x0626F6 bmi.w */
            wr16(m, a4 + 0x0158u, 0u);              /* 0x0626FA clr.w $158(a4) */
            wr16(m, a4 + 0x0272u, 0u);              /* 0x0626FE clr.w $272(a4) */
        }
        r->a[7] = sp + 4u;                          /* 0x062702/0x0626F6 -> 0x0627DC rts */
        return 0;
    }

    if (b == 0x10u) {                               /* 0x0626AC cmpi.b #$10 ; 0x0626B2 bne */
        wr16(m, a4 + 0x0158u, 0x0001u);             /* 0x0626B4 move.w #$1,$158(a4) */
        r->a[7] = sp + 4u;                          /* 0x0626BA jmp $627dc */
        return 0;
    }
    if (b < 0x14u) {                                /* 0x0626BE cmpi.b #$14 ; 0x0626C4 bmi.w */
        r->a[7] = sp + 4u;                          /* 0x0627DC rts */
        return 0;
    }
    if (b == 0x14u) {                               /* 0x0626C8 cmpi.b #$14 ; 0x0626CE bne */
        wr16(m, a4 + 0x0158u, 0x0002u);             /* 0x0626D0 move.w #$2,$158(a4) */
    }
    if (b >= 0x4Cu) {                               /* 0x0626D6 cmpi.b #$4c ; 0x0626DC bmi.b $62706 */
        if (b == 0x4Cu) {                           /* 0x0626DE cmpi.b #$4c ; 0x0626E4 bne */
            wr16(m, a4 + 0x0158u, 0x0001u);         /* 0x0626E6 move.w #$1,$158(a4) */
            r->a[7] = sp + 4u;                      /* 0x0626EC jmp $627dc */
            return 0;
        }
        /* 0x0626F0 */
        if (b >= 0x50u) {                           /* 0x0626F0 cmpi.b #$50 ; 0x0626F6 bmi.w */
            wr16(m, a4 + 0x0158u, 0u);              /* 0x0626FA clr.w $158(a4) */
            wr16(m, a4 + 0x0272u, 0u);              /* 0x0626FE clr.w $272(a4) */
        }
        r->a[7] = sp + 4u;                          /* 0x062702 jmp $627dc */
        return 0;
    }

    /* 0x062706: b in 0x14..0x4B */
    if (rd8(m, a4 + 0x008Au) == 0u) {               /* 0x062706 tst.b $8a(a4) ; 0x06270A bne $62766 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0272u); /* 0x06270C move.w $272(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);   /* 0x062710 andi.w #$ff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)((r->d[0] & 0xFFFFu) - 0x0014u);       /* 0x062714 subi.w #$14,d0 */
        if ((r->d[0] & 0x8000u) != 0u) {            /* 0x062718 bmi.w $627dc */
            r->a[7] = sp + 4u;
            return 0;
        }
        if ((r->d[0] & 0xFFFFu) >= 0x004Cu) {       /* 0x06271C cmpi.w #$4c,d0 ; 0x062720 bpl.w */
            r->a[7] = sp + 4u;
            return 0;
        }
        /* 0x062724 move.b $6272e(pc,d0.w),d0  (brief ext: base 0x06272E, scale 1) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                | rd8(m, 0x06272Eu + (r->d[0] & 0xFFFFu));
        if ((r->d[0] & 0xFFu) == 0u) {              /* 0x062728 bne $62788 */
            r->a[7] = sp + 4u;                      /* 0x06272A jmp $627dc */
            return 0;
        }
    } else {
        /* 0x062766 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0272u); /* 0x062766 move.w $272(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);   /* 0x06276A andi.w #$ff,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)((r->d[0] & 0xFFFFu) - 0x0014u);       /* 0x06276E subi.w #$14,d0 */
        if ((r->d[0] & 0x8000u) != 0u) {            /* 0x062772 bmi.b $627dc */
            r->a[7] = sp + 4u;
            return 0;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u); /* 0x062774 move.w -$5cf0(a5),d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)((r->d[1] & 0xFFFFu) + 0x0010u);       /* 0x062778 addi.w #$10,d1 */
        if ((int16_t)(r->d[0] & 0xFFFFu) >= (int16_t)(r->d[1] & 0xFFFFu)) { /* 0x06277C cmp.w d1,d0 ; 0x06277E bpl */
            r->a[7] = sp + 4u;
            return 0;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x0003u);   /* 0x062780 andi.w #$3,d0 */
        if ((r->d[0] & 0xFFFFu) != 0u) {            /* 0x062784 bne.w $627dc */
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x062788: spawn path (no capture reaches it yet, not counted) */
    wr16(m, a4 + 0x015Eu, (uint16_t)(rd16(m, a4 + 0x015Eu) + 1u)); /* 0x062788 addq.w #1,$15e(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x06278C move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                /* 0x062790 move.l $c(a4),d1 */
    r->d[1] -= 0x00002000u;                         /* 0x062794 subi.l #$2000,d1 */
    r->d[2] = 0u;                                   /* 0x06279A moveq #$0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x004Fu;    /* 0x06279C move.w #$4f,d3 */
    r->d[4] = 0u;                                   /* 0x0627A0 moveq #$0,d4 */
    return -1;                                      /* 0x0627A2 jsr $3a3b8: not translated */
}
