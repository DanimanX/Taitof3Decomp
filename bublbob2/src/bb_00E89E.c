/* ROM 0x00E89E: queue two 16-cell text RAM tile writes through 0x01C724:
 * tile 0x7002 at the cell Line-A 0xA038 maps for row 0x701 and tile 0x7001 for
 * row 0x702 (column from the flip table at 0x64D4 indexed by the flip/scroll
 * word at 0x400000). Nothing but the text RAM changes; every register is
 * restored.
 * Fixed (Codewhale, stack check): stack frame writes corrected.
 */

#include "bb_auto.h"

/* ROM 0x0EA2BC -> Bb_0EE180: Line-A 0xA038 text RAM address lookup. The
 * caller has pushed two words (SP+0 = column, SP+2 = row); the handler builds
 * a 68020 format-0 exception frame, saves D0/A0, calls Bb_0EE180 (which leaves
 * the text RAM address in D0's save slot), restores D0 (= address) and A0, and
 * then rte's back to the caller with SP untouched. */
static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                                  /* exception frame */
    wr16(m, r->a[7] + 0u, 0x2708u);           /* SR: S, IPL 7, X set */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;                          /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr $0EE180 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);               /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                    /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame_a6 + 12u;
    return 0;
}

/* ROM 0x01C724: resolve the text cell for the pushed arguments (string.l at
 * SP+4, row.w at SP+8) with Line-A 0xA038 and copy the descriptor's tile
 * blocks into it: word n = repeat count, one tile word, then the next count
 * (a zero count word ends the list). */
static int h_01C724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint16_t col, tile, count;
    uint32_t a0, a1;

    r->a[7] = sp - 20u;                             /* 0x01C724 movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_a0);
    wr32(m, r->a[7] + 16u, sv_a1);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u); /* 0x01C728 */
    /* 0x01C72C move.w $64D4(a0,d0.w*2),d0 — full-format index word 0x03B0:
     * D0.w index, scale 2, base suppressed, 32-bit base displacement 0x64D4 */
    col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 2));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | col;

    a1 = rd32(m, r->a[7] + 0x18u);                  /* 0x01C734 movea.l $18(a7),a1 */
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7] + 0x1Cu); /* 0x01C738 */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x01C73C move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x01C73E move.w d0,-(a7) */
    if (line_a_a038(m, r, 0x0001C744u) < 0)         /* 0x01C740 dc.w $a038 */
        return -1;
    r->a[7] += 4u;                                  /* 0x01C744 adda.w #4,a7 */
    a0 = r->d[0];                                   /* 0x01C748 movea.l d0,a0 */
    r->a[0] = a0;

    for (;;) {                                      /* 0x01C74A */
        count = rd16(m, a1);                        /* 0x01C74A move.w (a1)+,d1 */
        a1 += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0u)                            /* 0x01C74C beq */
            break;
        count = (uint16_t)(count - 1u);             /* 0x01C74E subq.w #1,d1 */
        tile = rd16(m, a1);                         /* 0x01C750 move.w (a1)+,d2 */
        a1 += 2u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | tile;
        for (;;) {
            wr16(m, a0, tile);                      /* 0x01C752 move.w d2,(a0)+ */
            a0 += 2u;
            if (count == 0u) {                      /* 0x01C754 dbra d1,$1C752 */
                count = 0xFFFFu;
                break;
            }
            count--;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count; /* dbra left 0xFFFF */
    }
    r->a[0] = a0;
    r->a[1] = a1;

    r->d[0] = sv_d0;                                /* 0x01C75A movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                              /* 0x01C75E rts */
    return 0;
}

int Bb_00E89E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_word(m, r, 0x0701u);                       /* 0x00E89E move.w #$701,-(a7) */
    push_long(m, r, 0x0000E8C4u);                   /* 0x00E8A2 pea.l $E8C4(pc) */
    push_long(m, r, 0x0000E8ACu);                   /* 0x00E8A6 jsr $01C724 */
    if (h_01C724(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x00E8AC adda.w #6,a7 */

    push_word(m, r, 0x0702u);                       /* 0x00E8B0 move.w #$702,-(a7) */
    push_long(m, r, 0x0000E8CAu);                   /* 0x00E8B4 pea.l $E8CA(pc) */
    push_long(m, r, 0x0000E8BEu);                   /* 0x00E8B8 jsr $01C724 */
    if (h_01C724(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                  /* 0x00E8BE adda.w #6,a7 */

    r->a[7] = sp + 4u;                              /* 0x00E8C2 rts */
    return 0;
}
