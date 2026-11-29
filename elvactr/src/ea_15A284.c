/* ROM 0x15A284: per-frame tick of the 40-entry particle table hanging off the
 * A4 object's +0xDE pointer (entries at table+2, stride 0x24):
 *
 *   15A284  A1 = *(A4+0xDE) ; A0 = A1+2 ; D5 = 0x27
 *   15A290  for each entry: if (A0) == 0 -> next
 *   15A296    --+0x16 ; if +0x16 > 4 -> next
 *   15A2A4    0x15A314 (physics/level probe on the entry)
 *   15A2A8    D2 = +0x02 - A5+0x1BC4 ; D1 = +0x06 - A5+0x1BC6
 *   15A2B8    if +0x16 <= 0: 0x15A478 (reload the animation record at +0x12)
 *   15A2C4    D2 -= 8 ; D1 -= 8
 *   15A2C8    if A5+0x1CF6: push {0,0,0x6C,D1,D2,0,0,+0x0E} on the sprite
 *             queue at A5+0x1D0C and decrement the count
 *   15A2F2    --+0x20 ; if <= 0: (A0) = 0 and --A1+0x5AE
 *   15A300  A0 += 0x24 ; dbra D5
 *   15A30A  0x15AA38 (add the scroll delta to A4+0xDC)
 *   15A30E  jmp 0x3AA6 (A4+0x18 tail call, not part of this routine)
 *
 * The tail jump is taken as the capture's exit, so the file ends at 0x15A30E.
 *
 * Capture note: 0x15A314 is already in ea_auto.h and is called here, but its
 * inlined 0x0BD516 tests bit 7 of the cell byte, while the ROM's `bftst
 * (a0){D0:1}` (used with the column index in D0) tests bit (col) of the byte
 * stream at the cell, MSB first. The two agree only at column 0 (x = A5+0x998
 * .. +0x99B), which is why the recipe puts every actor at x = 0xFFF0. */
#include "ea_auto.h"

/* ROM 0x15A478: reload the entry's animation from the record at +0x12:
 * +0x16 = (A2), +0x0E = long 2(A2), +0x0A = 6(A2), +0x0C = 8(A2), then
 * +0x12 += sign-extended word 0xE(A2). Pops its return address. */
static void sub_15A478(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = rd32(m, a0 + 0x12u);             /* 0x15A478 movea.l 0x12(a0),a2 */

    r->a[2] = a2;
    wr16(m, a0 + 0x16u, rd16(m, a2));              /* 0x15A47C */
    wr32(m, a0 + 0x0Eu, rd32(m, a2 + 2u));         /* 0x15A480 */
    wr16(m, a0 + 0x0Au, rd16(m, a2 + 6u));         /* 0x15A486 */
    wr16(m, a0 + 0x0Cu, rd16(m, a2 + 8u));         /* 0x15A48C */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | rd16(m, a2 + 0x0Eu);               /* 0x15A492 move.w 0xe(a2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x15A496 ext.l d0 */
    wr32(m, a0 + 0x12u, rd32(m, a0 + 0x12u) + r->d[0]); /* 0x15A498 add.l d0,0x12(a0) */
    r->a[7] += 4u;                                 /* 0x15A49C rts */
}

/* ROM 0x15AA38: add the emitter's scroll delta to A4+0xDC. The full-format
 * EAs ([$c6,a4],$18) and ([$c6,a4],$1A) are memory-indirect PREINDEXED with
 * the base a4, no index and no base displacement (extension word 0x0162:
 * BS=0, IS=1, BD=null, indirect 10): EA = *(A4+0xC6) + OD, i.e. the word at
 * +0x18 and +0x1A of the collision record that 0x14F550 kept at A4+0xC6.
 * Only while that long pointer is set; then A5+0x1BC6 - word A4+0xD6. */
static void sub_15AA38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd32(m, a4 + 0xC6u) != 0u) {               /* 0x15AA38 tst.l ; beq */
        uint32_t rec = rd32(m, a4 + 0xC6u);

        d0 = rd16(m, rec + 0x18u);                 /* 0x15AA40 move.w ([$c6,a4],$18) */
        d0 = (uint16_t)(d0 + d0);                  /* 0x15AA48 add.w d0,d0 (dead) */
        d0 = rd16(m, rec + 0x1Au);                 /* 0x15AA4A move.w ([$c6,a4],$1a) */
        wr16(m, a4 + 0xDCu, (uint16_t)(rd16(m, a4 + 0xDCu) + d0)); /* 0x15AA52 */
    }
    d0 = (uint16_t)(rd16(m, a5 + 0x1BC6u) - rd16(m, a4 + 0xD6u)); /* 0x15AA56..5A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0u)                                  /* 0x15AA5E tst.w ; beq */
        wr16(m, a4 + 0xDCu, (uint16_t)(rd16(m, a4 + 0xDCu) + d0)); /* 0x15AA64 */
    r->a[7] += 4u;                                 /* 0x15AA68 rts */
}

int Ea_15A284(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1, a0;
    uint16_t cnt;

    a1 = rd32(m, r->a[4] + 0xDEu);                 /* 0x15A284 movea.l 0xde(a4),a1 */
    r->a[1] = a1;
    a0 = a1 + 2u;                                  /* 0x15A288 lea 2(a1),a0 */
    r->a[0] = a0;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0027u;   /* 0x15A28C move.w #$27,d5 */
    cnt = 0x0027u;

    for (;;) {                                     /* 0x15A290 */
        if (rd16(m, a0) != 0u) {                   /* 0x15A290 tst.w (a0) ; beq */
            uint16_t t = (uint16_t)(rd16(m, a0 + 0x16u) - 1u);

            wr16(m, a0 + 0x16u, t);                /* 0x15A296 subq.w #1 */
            if ((int16_t)t <= 4) {                 /* 0x15A29A cmpi.w #4 ; bgt */
                r->a[0] = a0;
                push_long(m, r, 0x0015A2A8u);      /* 0x15A2A4 bsr 0x15A314 */
                (void)Ea_15A314(m, r);
                a0 = r->a[0];
                /* 0x15A2A8/0x15A2AC move.w 2(a0)/6(a0) touch only the words */
                r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a0 + 2u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a0 + 6u);
                r->d[2] = (r->d[2] & 0xFFFF0000u)
                          | (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 + 0x1BC4u));
                r->d[1] = (r->d[1] & 0xFFFF0000u)
                          | (uint16_t)((r->d[1] & 0xFFFFu) - rd16(m, a5 + 0x1BC6u));
                if ((int16_t)rd16(m, a0 + 0x16u) <= 0) {  /* 0x15A2B8 bgt */
                    r->a[0] = a0;
                    push_long(m, r, 0x0015A2C4u);  /* 0x15A2C0 bsr 0x15A478 */
                    sub_15A478(m, r);
                    a0 = r->a[0];
                }
                r->d[2] = (r->d[2] & 0xFFFF0000u)
                          | (uint16_t)((r->d[2] & 0xFFFFu) - 8u);   /* 0x15A2C4 */
                r->d[1] = (r->d[1] & 0xFFFF0000u)
                          | (uint16_t)((r->d[1] & 0xFFFFu) - 8u);   /* 0x15A2C6 */
                if (rd16(m, a5 + 0x1CF6u) != 0u) { /* 0x15A2C8 tst.w ; beq */
                    uint32_t a3 = rd32(m, a5 + 0x1D0Cu);

                    a3 -= 2u; wr16(m, a3, 0u);     /* 0x15A2D2 clr.w -(a3) */
                    a3 -= 2u; wr16(m, a3, 0u);     /* 0x15A2D4 */
                    a3 -= 2u; wr16(m, a3, 0x006Cu); /* 0x15A2D6 */
                    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]); /* 0x15A2DA */
                    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]); /* 0x15A2DC */
                    a3 -= 2u; wr16(m, a3, 0u);     /* 0x15A2DE */
                    a3 -= 2u; wr16(m, a3, 0u);     /* 0x15A2E2 */
                    a3 -= 4u; wr32(m, a3, rd32(m, a0 + 0x0Eu)); /* 0x15A2E6 */
                    wr16(m, a5 + 0x1CF6u,
                         (uint16_t)(rd16(m, a5 + 0x1CF6u) - 1u)); /* 0x15A2EA */
                    wr32(m, a5 + 0x1D0Cu, a3);     /* 0x15A2EE */
                    r->a[3] = a3;
                }
                wr16(m, a0 + 0x20u,
                     (uint16_t)(rd16(m, a0 + 0x20u) - 1u)); /* 0x15A2F2 */
                if ((int16_t)rd16(m, a0 + 0x20u) <= 0) { /* 0x15A2F6 bgt */
                    wr16(m, a0, 0u);               /* 0x15A2F8 */
                    wr16(m, a1 + 0x5AEu,
                         (uint16_t)(rd16(m, a1 + 0x5AEu) - 1u)); /* 0x15A2FC */
                }
            }
        }
        a0 += 0x24u;                               /* 0x15A300 adda.l #0x24,a0 */
        r->a[0] = a0;
        cnt = (uint16_t)(cnt - 1u);                /* 0x15A306 dbra d5 */
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0xFFFFu;
    push_long(m, r, 0x0015A30Eu);                  /* 0x15A30A bsr 0x15AA38 */
    sub_15AA38(m, r);
    /* 0x15A30E jmp $3aa6 : tail call through A4+0x18, ends the capture */
    return 0;
}
