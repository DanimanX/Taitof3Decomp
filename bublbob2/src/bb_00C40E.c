/* ROM 0x00C40E: clear the "player message" lines and start the per-player
 * Fixed: SP - the post-addq SP is entry+2 (capture stops at 0x00C42A), not entry-2.
 * in-game message state machine. It drops the caller's one-word argument
 * (addq.l #2,a7), clears both message lines (0x01C98A: the 0x201 line filled
 * with 0xBBBB, the 0x202 line OR-ed with 0x01FF, A5+0x344 cleared), then, when
 * the game is not in attract mode / mode 2, reloads the message id
 * A5+0x20C8 = 0x98 and plays it (0x045B5C). The rest of the routine walks the
 * two player slots A5-0x3280 and yields through Line-A services, so the
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * capture is taken at 0x00C42A (jsr 0x045B5C) and the translation stops there. */
#include "bb_auto.h"

/* One `move.w #code,-(a7) ; move.w d0,-(a7) ; dc.w $a038` text-RAM service
 * (Line-A 0x0EA2BC -> 0x0EE180): returns the line-RAM cell in D0 and leaves
 * the two pushed words for the caller's `adda.w #4,a7`. */
static uint32_t text_cell(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                          uint32_t code, uint32_t row)
{
    uint32_t sv_a6 = r->a[6], frame, y, cell;

    push_word(m, r, (uint16_t)code);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2704u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = 0u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* the cell 0x0EE180 stored at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C98A: reset both message lines: fill the 0x201 line with 0xBBBB and
 * OR 0x01FF into the 0x202 line (0xE0 words each), then clear A5+0x344. */
static void h_01C98A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, d0;
    int i;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C98A-0x01C98E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell(m, r, 0x01C9A0u, 0x0201u, d0);           /* 0x01C996 */
    r->a[7] += 4u;                               /* 0x01C9A0 adda.w #4,a7 */
    r->a[0] = a0;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C9A6-0x01C9AA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a1 = text_cell(m, r, 0x01C9BCu, 0x0202u, d0);           /* 0x01C9B2 */
    r->a[7] += 4u;                               /* 0x01C9BC */
    r->a[1] = a1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu; /* 0x01C9C2 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {                 /* 0x01C9C6-0x01C9CE dbra */
        wr16(m, a0, 0xBBBBu);
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu));
        a1 += 2u;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C9D2 clr.b $344(a5) */
}

int Bb_00C40E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    r->a[7] += 2u;                                /* 0x00C40E addq.l #$2,a7 */

    push_long(m, r, 0x0000C416u);                 /* 0x00C410 jsr 0x01C98A */
    h_01C98A(m, r);
    r->a[7] = sp + 2u;                            /* back to the SP the addq.l made (capture stops at 0x00C42A) */

    if (rd8(m, a5 + 0x021Cu) == 0u ||             /* 0x00C416 tst.b $21c(a5) ; beq */
        rd8(m, a5 - 0x326Bu) == 2u) {             /* 0x00C41C cmpi.b #2,-$326b(a5) ; bne */
        /* 0x00C424: only the beq path reaches here in the capture */
        wr16(m, a5 + 0x20C8u, 0x0098u);           /* 0x00C424 move.w #$98,$20c8(a5) */
    }
    return 0;                                     /* stop at 0x00C42A (captured exit) */
}
