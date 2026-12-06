/* ROM 0x00BAAE: tail of the stage-flow coroutine, resumed after the $A010
 * yield at 0x00BAAA (the `addq.l #2,a7` here discards that yield's argument):
 * clears both message lines through 0x01C93C, clears the "object list" long at
 * A5-0x3280 and the 12-slot active mask at A5+0x27E, copies that mask into the
 * sprite slots (0x00E93C), clears the sprite enable bits (0x00D294) and the
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * round-display flags (0x00D486), then yields again with argument 1. */
#include "bb_auto.h"

/* One `move.w #code,-(a7) ; move.w d0,-(a7) ; dc.w $a038` text-RAM service
 * (Line-A 0x0EA2BC -> 0x0EE180): returns the line-RAM cell of the (row,col)
 * pair in D0 and leaves the two pushed words on the stack for the caller's
 * `adda.w #4,a7`. */
static uint32_t text_cell_off(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                              uint32_t col, uint32_t row)
{
    uint32_t a6 = r->a[6], sv_a0 = r->a[0], frame, y;
    uint32_t cell;

    push_word(m, r, (uint16_t)col);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2708u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);             /* Line-A vector */
    push_long(m, r, a6);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* 0x0EA2DC: the cell 0x0EE180 stored at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                                /* back to the pushed arguments */
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C93C: clear the two message lines: get the cell of row/col from the
 * 16-word table at 0x0064D4 indexed by the word at A5-0x8000 for message 0x201
 * (A0) and 0x202 (A1), fill 0xE0 words of A0 with 0xFFFF and AND 0xE0 words of
 * A1 with 0xFE00, then clear the "text dirty" byte A5+0x344. */
static int h_01C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1;
    int i;

    d0 = rd16(m, a5 - 0x8000u);                         /* 0x01C93C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    d0 = rd16(m, 0x000064D4u + (uint32_t)(uint16_t)d0 * 2u); /* 0x01C940 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell_off(m, r, 0x01C952u, 0x0201u, d0);   /* 0x01C948-0x01C94E */
    r->a[7] += 4u;                                      /* 0x01C952 adda.w #4,a7 */
    r->a[0] = a0;                                       /* 0x01C956 movea.l d0,a0 */

    d0 = rd16(m, a5 - 0x8000u);                         /* 0x01C958 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    d0 = rd16(m, 0x000064D4u + (uint32_t)(uint16_t)d0 * 2u); /* 0x01C95C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a1 = text_cell_off(m, r, 0x01C96Eu, 0x0202u, d0);   /* 0x01C964-0x01C96A */
    r->a[7] += 4u;                                      /* 0x01C96E adda.w #4,a7 */
    r->a[1] = a1;                                       /* 0x01C972 movea.l d0,a1 */

    d1 = (r->d[1] & 0xFFFF0000u) | 0x00DFu;             /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {                        /* 0x01C978 .. 0x01C980 dbra */
        wr16(m, a0, 0xFFFFu);                           /* 0x01C978 move.w #$ffff,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); /* 0x01C97C andi.w #$fe00,(a1)+ */
        a1 += 2u;
    }
    d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;                  /* dbra ends at -1 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    wr8(m, a5 + 0x0344u, 0u);                           /* 0x01C984 clr.b $344(a5) */
    r->a[7] += 4u;                                      /* 0x01C988 rts */
    return 0;
}

int Bb_00BAAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                      /* 0x00BAAE addq.l #2,a7 */

    push_long(m, r, 0x0000BAB6u);                       /* 0x00BAB0 jsr $1c93c.l */
    if (h_01C93C(m, r) < 0)
        return -1;

    wr32(m, a5 - 0x3280u, 0u);                           /* 0x00BAB6 */
    wr32(m, a5 + 0x027Eu, 0u);                           /* 0x00BABE */

    push_long(m, r, 0x0000BACAu);                        /* 0x00BAC6 bsr.w $e93c */
    if (Bb_00E93C(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BACEu);                        /* 0x00BACA jsr $d294(pc) */
    if (Bb_00D294(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BAD2u);                        /* 0x00BACE bsr.w $d486 */
    if (Bb_00D486(m, r) < 0)
        return -1;

    push_word(m, r, 0x0001u);                            /* 0x00BAD2 move.w #1,-(a7) */
    /* 0x00BAD6 dc.w $a010: task yield, the captured segment ends here */
    return 0;
}
