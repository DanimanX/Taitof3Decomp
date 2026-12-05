/* ROM 0x01D1B2: per-frame game driver prefix. Loads the video chip's debug
 * colour register between subsystems, clears A5+0x224/0x228/0x22C, sets
 * A5+0x1FA, then runs the subsystem ticks in order (0x19414 player, 0x17A6E,
 * 0x0A7760 particles, 0x01B6E0 enemy runner, 0x0C9380, ...). At A5+0x3EB8 the
 * 16 enemy records are walked; for each live one whose +2 bit 3 is clear the
 * helper 0x01D31A compares +6 with +$1A and sets/clears bit 1 of +0.
 * The capture is taken at 0x01D330 (the rts of 0x01D31A, first enemy slot),
 * so this translation stops there, with the bsr's return address on the
 * stack: a[7] = entry SP - 4. The 0x0F545C Line-A $a01B upload is modelled
 * as its stack effect only (it leaves character RAM unchanged in the capture). */
#include "bb_auto.h"

/* ROM 0x0F545C: queue the 0x1000-unit copy of ROM 0x0F5480 to 0x61E000
 * through the OS service $a01B; no register survives except SP. */
static void sBb_0F545C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, sp - 4u, 0x000F5480u);                 /* 0x0F545C pea $f5480(pc) */
    wr32(m, sp - 8u, 0x0061E000u);                 /* 0x0F5460 pea $61e000 */
    wr16(m, sp - 10u, 0x1000u);                    /* 0x0F5466 move.w #$1000 */
    wr32(m, sp - 14u, 0x00020002u);                /* 0x0F546A move.l #$20002 */
    wr16(m, sp - 16u, 0x0002u);                    /* 0x0F5470 move.w #$2 */
    /* 0x0F5474 dc.w $a01b (Line-A: copy), 0x0F5478 lea 0x10(a7),a7 */
    r->a[7] = sp;                                  /* 0x0F5478 */
    r->a[7] = sp + 4u;                             /* 0x0F547A rts */
}

int Bb_01D1B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    int i;

    push_long(m, r, 0x0001D1B8u);                  /* 0x01D1B2 jsr 0x0F545C */
    sBb_0F545C(m, r);

    wr32(m, a5 + 0x22Cu, 0u);                      /* 0x01D1B8 */
    wr32(m, a5 + 0x228u, 0u);                      /* 0x01D1C0 */
    wr8(m, a5 + 0x1FAu, 1u);                       /* 0x01D1C8 */

    if (rd16(m, 0x000308u) != 0u)                  /* 0x01D1CE tst.w $308 */
        wr32(m, 0x4403BCu, 0x00FFFFFFu);           /* 0x01D1D6 */

    wr32(m, a5 + 0x224u, 0u);                      /* 0x01D1E0 */

    push_long(m, r, 0x0001D1EAu);                  /* 0x01D1E8 jsr 0x019414 */
    if (Bb_019414(m, r) < 0) return -1;
    push_long(m, r, 0x0001D1F0u);                  /* 0x01D1EE jsr 0x017A6E */
    if (Bb_017A6E(m, r) < 0) return -1;
    push_long(m, r, 0x0001D1F6u);                  /* 0x01D1F4 jsr 0x0A7760 */
    if (Bb_0A7760(m, r) < 0) return -1;

    if (rd16(m, 0x000308u) != 0u)                  /* 0x01D1FA */
        wr32(m, 0x4403BCu, 0x00FF0000u);           /* 0x01D202 */

    push_long(m, r, 0x0001D20Eu);                  /* 0x01D20C jsr 0x01B6E0 */
    if (Bb_01B6E0(m, r) < 0) return -1;

    if (rd16(m, 0x000308u) != 0u)                  /* 0x01D212 */
        wr32(m, 0x4403BCu, 0x0000FF00u);           /* 0x01D21A */

    push_long(m, r, 0x0001D226u);                  /* 0x01D224 jsr 0x0C9380 */
    if (Bb_0C9380(m, r) < 0) return -1;

    if (rd16(m, 0x000308u) != 0u)                  /* 0x01D22A */
        wr32(m, 0x4403BCu, 0x000000FFu);           /* 0x01D232 */

    /* 0x01D23C: walk the 16 enemy records at A5-0x3EB8 */
    a6 = a5 - 0x3EB8u;
    r->a[6] = a6;
    for (i = 0x0F; i >= 0; i--) {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;   /* 0x01D240 move.w #$f,d1 */
        if ((rd8(m, a6) & 0x80u) == 0u)            /* 0x01D244 btst #7,(a6) ; beq */
            break;
        if ((rd8(m, a6 + 2u) & 0x08u) == 0u) {     /* 0x01D24A btst #3,2(a6) ; bne skip */
            uint32_t d0v;
            int32_t n;
            /* 0x01D252 bsr 0x01D31A -- the capture's post is this routine's
             * rts (0x01D330), so its body is inlined and the bsr's return
             * address stays on the stack. */
            push_long(m, r, 0x0001D256u);
            d0v = rd32(m, a6 + 6u);                /* 0x01D31A move.l 6(a6),d0 */
            r->d[0] = d0v;
            n = (int32_t)d0v - (int32_t)rd32(m, a6 + 0x1Au); /* 0x01D31E cmp.l 1a(a6),d0 */
            if (n != 0) {
                if (n < 0)                         /* 0x01D324 bmi -> 0x01D32C */
                    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x02u));   /* 0x01D32C bset #1,(a6) */
                else
                    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x02u));  /* 0x01D326 bclr #1,(a6) */
            }
            return 0;                              /* stop at 0x01D330 (captured exit) */
        }
        a6 += 0x80u;                               /* 0x01D256 lea 0x80(a6),a6 */
        r->a[6] = a6;
    }
    return 0;
}
