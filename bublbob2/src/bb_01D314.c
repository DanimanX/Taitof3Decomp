/* ROM 0x01D314: main-game frame loop back edge — pop the $A010 yield word and
 * run one whole frame: clear A5+0x224, run the per-frame services (0x19414,
 * 0x17A6E, 0x0A7760, the 16-enemy 0x1D31A dispatch, 0x17E48/0x17D70/0x180DE/
 * 0x42ABE/0x17B9C/0x446A6/0x14FEC/0x17AF8/0x1BA24, the ending checks, 0x0AB9D8
 * and 0x1D3EE), then suspend at the 0x1D310 $A010 yield.
 *
 *   01D1CE 4A79 00000308    tst.w $308.l        (debug flag; 0 in the ROM)
 *   01D1D4 670A             beq.b 0x1D1E0
 *   01D1D6 23FC 00FFFFFF 004403BC  move.l #$ffffff,$4403bc.l
 *   01D1E0 2B7C 00000000 0224       move.l #$0,$224(a5)
 *   01D1E8 4EB9 00019414    jsr $19414.l
 *   01D1EE 4EB9 00017A6E    jsr $17a6e.l
 *   01D1F4 4EB9 000A7760    jsr $a7760.l
 *   (0x1D1FA, 0x1D210, 0x1D22A: tst.w $308.l / beq + debug palette writes)
 *   01D23C 4DED C948         lea -$3eb8(a5),a6
 *   01D240 323C 000F         move.w #$f,d1
 *   01D244 0816 0007         btst.b #$7,(a6) ; beq 0x1D25E
 *   01D24A 082E 0003 0002    btst.b #$3,$2(a6) ; bne 0x1D256
 *   01D252 6100 00C6         bsr.w 0x1D31A
 *   01D256 4DEE 0080         lea $80(a6),a6
 *   01D25A 51C9 FFE8         dbra d1,0x1D244
 *   (0x1D25E..0x1D280: two more debug palette writes)
 *   01D282..01D2D6         jsr $17e48/$17d70/$180de/$42abe/$17b9c/$446a6/
 *                          $14fec/$17af8/$1ba24
 *   01D2DC 6100 0054         bsr.w 0x1D332
 *   01D2E0 4EB9 000AB9D8     jsr $ab9d8.l
 *   01D2E6 6100 0106         bsr.w 0x1D3EE
 *   01D2EA 6100 0198         bsr.w 0x1D484
 *   01D2EE 4A6D 049C         tst.w $49c(a5) ; bne 0x1D2FA
 *   01D2F4 4EB9 00044AF2     jsr $44af2.l
 *   01D2FA tst.w $308.l / beq + 01D302 move.l #$0,$4403bc.l
 *   01D30C 3F3C 0001         move.w #$1,-(a7)
 *   01D310 A010              dc.w $a010          ($A010 yield)
 *   01D312 4E71              nop
 *   01D314 548F              addq.l #2,a7        (entry)
 *   01D316 6000 FEB6         bra.w 0x1D1CE
 *
 * The ROM word at 0x308 is 0, so every palette write on that gate is dead
 * code here (and no capture reaches them).
 *
 * Capture: F3_INJECT=01D314 F3_INJECT_AT=01B6E0 F3_EXIT=01D310 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: 5/5 pairs. */
#include "bb_auto.h"

int Bb_01D314(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6;
    uint16_t d1;

    r->a[7] += 2u;                              /* 0x01D314 addq.l #$2,a7 */

    /* 0x01D316 bra.w $1d1ce */
    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D1CE tst.w ; 0x01D1D4 beq */
        wr32(m, 0x004403BCu, 0x00FFFFFFu);      /* 0x01D1D6 (dead code) */
    wr32(m, a5 + 0x0224u, 0u);                  /* 0x01D1E0 move.l #$0,$224(a5) */

    push_long(m, r, 0x01D1EEu); if (Bb_019414(m, r) < 0) return -1; /* 0x01D1E8 */
    push_long(m, r, 0x01D1F4u); if (Bb_017A6E(m, r) < 0) return -1; /* 0x01D1EE */
    push_long(m, r, 0x01D1FAu); if (Bb_0A7760(m, r) < 0) return -1; /* 0x01D1F4 */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D1FA tst.w ; beq */
        wr32(m, 0x004403BCu, 0x00FF0000u);      /* 0x01D202 (dead code) */

    push_long(m, r, 0x01D212u); if (Bb_01B6E0(m, r) < 0) return -1; /* 0x01D20C */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D212 tst.w ; beq */
        wr32(m, 0x004403BCu, 0x0000FF00u);      /* 0x01D21A (dead code) */

    push_long(m, r, 0x01D22Au); if (Bb_0C9380(m, r) < 0) return -1; /* 0x01D224 */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D22A tst.w ; beq */
        wr32(m, 0x004403BCu, 0x000000FFu);      /* 0x01D232 (dead code) */

    a6 = a5 - 0x3EB8u;                          /* 0x01D23C lea -$3eb8(a5),a6 */
    d1 = 0x000Fu;                               /* 0x01D240 move.w #$f,d1 */
    for (;;) {                                  /* 0x01D244 .. 0x01D25A */
        r->a[6] = a6;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if ((rd8(m, a6) & 0x80u) != 0u) {       /* 0x01D244 btst.b #$7,(a6) ; beq */
            if ((rd8(m, a6 + 2u) & 0x08u) == 0u) { /* 0x01D24A btst.b #$3,$2(a6) ; bne */
                push_long(m, r, 0x01D256u);     /* 0x01D252 bsr.w $1d31a */
                if (Bb_01D31A(m, r) < 0)
                    return -1;
            }
        }
        a6 += 0x80u;                            /* 0x01D256 lea $80(a6),a6 */
        d1 = (uint16_t)(d1 - 1u);               /* 0x01D25A dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->a[6] = a6;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D25E tst.w ; beq */
        wr32(m, 0x004403BCu, 0x00FF0000u);      /* 0x01D266 (dead code) */
    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D270 tst.w ; beq */
        wr32(m, 0x004403BCu, 0x000000FFu);      /* 0x01D278 (dead code) */

    push_long(m, r, 0x01D288u); if (Bb_017E48(m, r) < 0) return -1; /* 0x01D282 */
    push_long(m, r, 0x01D28Eu); if (Bb_017D70(m, r) < 0) return -1; /* 0x01D288 */
    push_long(m, r, 0x01D294u); if (Bb_0180DE(m, r) < 0) return -1; /* 0x01D28E */
    push_long(m, r, 0x01D29Au); if (Bb_042ABE(m, r) < 0) return -1; /* 0x01D294 */
    push_long(m, r, 0x01D2A0u); if (Bb_017B9C(m, r) < 0) return -1; /* 0x01D29A */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D2A0 tst.w ; beq */
        wr32(m, 0x004403BCu, 0x00FF00FFu);      /* 0x01D2A8 (dead code) */

    push_long(m, r, 0x01D2B8u); if (Bb_0446A6(m, r) < 0) return -1; /* 0x01D2B2 */
    push_long(m, r, 0x01D2BEu); if (Bb_014FEC(m, r) < 0) return -1; /* 0x01D2B8 */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D2BE tst.w ; beq */
        wr32(m, 0x004403BCu, 0x00FFFF00u);      /* 0x01D2C6 (dead code) */

    push_long(m, r, 0x01D2D6u); if (Bb_017AF8(m, r) < 0) return -1; /* 0x01D2D0 */
    push_long(m, r, 0x01D2DCu); if (Bb_01BA24(m, r) < 0) return -1; /* 0x01D2D6 */
    push_long(m, r, 0x01D2E0u); if (Bb_01D332(m, r) < 0) return -1; /* 0x01D2DC */
    push_long(m, r, 0x01D2E6u); if (Bb_0AB9D8(m, r) < 0) return -1; /* 0x01D2E0 */
    push_long(m, r, 0x01D2EAu); if (Bb_01D3EE(m, r) < 0) return -1; /* 0x01D2E6 */
    push_long(m, r, 0x01D2EEu); if (Bb_01D484(m, r) < 0) return -1; /* 0x01D2EA */

    if (rd16(m, a5 + 0x049Cu) == 0u) {          /* 0x01D2EE tst.w $49c(a5) ; bne */
        push_long(m, r, 0x01D2FAu);             /* 0x01D2F4 jsr $44af2.l */
        if (Bb_044AF2(m, r) < 0)
            return -1;
    }

    if (rd16(m, 0x00000308u) != 0u)             /* 0x01D2FA tst.w ; beq */
        wr32(m, 0x004403BCu, 0u);               /* 0x01D302 (dead code) */

    push_word(m, r, 1u);                        /* 0x01D30C move.w #$1,-(a7) */
    r->sr = (uint16_t)(r->sr & 0xFF10u);        /* move.w #1,-(a7) preserves X, clears N/Z/V/C */
    /* 0x01D310 dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this trap. */
    return 0;
}
