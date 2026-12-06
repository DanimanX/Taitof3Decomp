/* ROM 0x00B64E: stage "over" sequence prefix. It clears the two message lines
 * (0x01C93C -- through the Line-A $A038 cell service), updates the sound
 * volume (0x0F456E) and then resets the round state, rebuilds the display and
 * continues with the rest of the sequence, which yields through Line-A $A010
 * at 0x00B7C0. The capture is taken at 0x00B65E (jsr 0x00CE12), so the
 * translation stops before that instruction; only 0x01C93C, 0x0F456E and the
 * bare rts at 0x00CF84 run.
 * Fixed (stack check): text_cell now writes the ROM SR 0x2700, the resume PC and the dispatcher A0; h_0F456E now saves/restores all 9 movem registers (a3 was missing, frame 36 bytes); the final bsr $CF84 return word is written. */
#include "bb_auto.h"

/* One `move.w #code,-(a7) ; move.w d0,-(a7) ; dc.w $a038` text-RAM service
 * (Line-A 0x0EA2BC -> 0x0EE180): returns the line-RAM cell in D0 and leaves
 * the two pushed words for the caller's `adda.w #4,a7`. */
static uint32_t text_cell(const f3mem_t *m, f3regs_t *r, uint32_t code, uint32_t row, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame, y, cell;

    push_word(m, r, (uint16_t)code);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR at the trap as the ROM runs it */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                           /* 0x0EA2C4-0x0EA2CC dispatcher: a0 = frame PC */
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* the cell 0x0EE180 stored at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C93C: clear the two message lines: the cell of message 0x201 (A0)
 * and 0x202 (A1), row = 16-word table 0x0064D4[A5-0x8000 word]; fill 0xE0
 * words of A0 with 0xFFFF and AND 0xE0 words of A1 with 0xFE00, then clear
 * A5+0x344. */
static void h_01C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, d0;
    int i;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C93C-0x01C940 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell(m, r, 0x0201u, d0, 0x0001C952u);           /* 0x01C948 */
    r->a[7] += 4u;                               /* 0x01C952 adda.w #4,a7 */
    r->a[0] = a0;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C958 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a1 = text_cell(m, r, 0x0202u, d0, 0x0001C96Eu);           /* 0x01C964 */
    r->a[7] += 4u;                               /* 0x01C96E */
    r->a[1] = a1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu; /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {                 /* 0x01C978-0x01C980 dbra */
        wr16(m, a0, 0xFFFFu);
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u));
        a1 += 2u;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C984 */
    r->a[7] += 4u;                               /* 0x01C988 rts */
}

/* ROM 0x0F456E: sound volume update: volume = DPRAM 0xC00480 >> 1; for each of
 * the 5 channels x 8 sub-slots flush the pending record of A5+0x8E06 (word) /
 * A5+0x8DE7 (byte) through 0x0F4238; finally write volume*2 to 0xC00480. */
static int h_0F456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                   /* 0x0F4572 lea $c00000.l,a1 */
    uint32_t d0, d1, d2, d3, d4, a2, a3;
    uint32_t sv[9];
    int i;

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3];
    sv[4] = r->d[4]; sv[5] = r->a[0]; sv[6] = r->a[1]; sv[7] = r->a[2];
    sv[8] = r->a[3];
    r->a[7] = sp - 36u;                          /* 0x0F456E movem.l d0-d4/a0-a3,-(a7) */
    for (i = 0; i < 9; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    d1 = rd16(m, a1 + 0x0480u);                  /* 0x0F4578 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((d1 >> 1) & 0xFFFFu); /* 0x0F457C lsr.w #1 */
    r->d[1] = d1;

    d2 = (r->d[2] & 0xFFFF0000u) | 0x0001u;      /* 0x0F45CA move.w #1,d2 */
    d4 = (r->d[4] & 0xFFFF0000u) | 0x0004u;      /* 0x0F45CE move.w #4,d4 */
    r->d[2] = d2; r->d[4] = d4;

    for (;;) {                                   /* 0x0F45D4 outer dbra d4 */
        d3 = (r->d[3] & 0xFFFF0000u) | 0x0001u;  /* 0x0F45D4 moveq #1,d3 */
        r->d[3] = d3;
        for (;;) {                               /* 0x0F45D6 inner */
            d0 = (d2 & 0xFFFFu) - 1u;            /* 0x0F45D6-0x0F45D8 subi.w #1,d0 */
            d0 = (d0 << 3) & 0xFFFFu;            /* 0x0F45DC asl.w #3,d0 */
            d0 = (d0 & 0xFF00u) | (((d0 & 0xFFu) + (d3 & 0xFFu)) & 0xFFu); /* 0x0F45DE add.b d3,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            a3 = (uint32_t)((int32_t)(a5 - 0x71FAu) + (int32_t)(int16_t)(uint16_t)d0 * 2);
            if (rd16(m, a3) != 0u) {             /* 0x0F45E6 tst.w (a3) */
                a2 = (uint32_t)((int32_t)(a5 - 0x7219u) + (int32_t)(int16_t)(uint16_t)d0);
                d0 = rd8(m, a2);                 /* 0x0F45F0 move.b (a2),d0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                if (d0 != 0u) {                  /* 0x0F45F2 beq */
                    wr16(m, a3, 0u);             /* 0x0F45F4 */
                    wr8(m, a2, 0u);              /* 0x0F45F6 */
                    a2 = a5 - 0x72C0u;           /* 0x0F45F8 */
                    wr16(m, a2, 0x058Fu);        /* 0x0F45FC */
                    wr8(m, a2 + 2u, (uint8_t)(d2 & 0xFFu)); /* 0x0F4600 */
                    wr8(m, a2 + 3u, (uint8_t)(d3 & 0xFFu)); /* 0x0F4602 */
                    wr8(m, a2 + 4u, (uint8_t)(d0 & 0xFFu)); /* 0x0F4604 */
                    push_long(m, r, 0x000F460Au); /* 0x0F4606 bsr.w $f4238 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);
                    r->a[1] = a1;
                    if (Bb_0F4238(m, r) < 0)
                        return -1;
                    d1 = (d1 & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
                    a1 = r->a[1];
                }
            }
            d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F460A */
            r->d[3] = d3;
            if ((d3 & 0xFFFFu) > 0x0008u)         /* 0x0F460C-0x0F4610 bls */
                break;
        }
        d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F4612 */
        r->d[2] = d2;
        d4 = (d4 - 1u) & 0xFFFFu;                 /* 0x0F4614 dbra d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        if (d4 == 0xFFFFu)
            break;
    }

    d1 = (d1 & 0xFFFF0000u) | (((d1 & 0xFFFFu) + (d1 & 0xFFFFu)) & 0xFFFFu); /* 0x0F4618 */
    r->d[1] = d1;
    wr16(m, a1 + 0x0480u, (uint16_t)d1);          /* 0x0F461A */

    for (i = 0; i < 9; i++)                       /* 0x0F461E movem.l (a7)+ */
        sv[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7];
    r->a[3] = sv[8];
    r->a[7] = sp + 4u;                            /* 0x0F4620 lea (a7),a7 ; rts */
    return 0;
}

int Bb_00B64E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0000B654u);                /* 0x00B64E jsr 0x01C93C */
    h_01C93C(m, r);
    r->a[7] = sp;

    push_long(m, r, 0x0000B65Au);                /* 0x00B654 jsr 0x0F456E */
    if (h_0F456E(m, r) < 0)
        return -1;
    r->a[7] = sp;

    /* 0x00B65A bsr.w 0x00CF84 is a bare rts: it pushes and pops 0x00B65E,
     * which stays on the stack below the exit SP. */
    push_long(m, r, 0x0000B65Eu);
    r->a[7] += 4u;
    return 0;                                    /* stop at 0x00B65E (captured exit) */
}
