/* ROM 0x00ACF6: round-start sequence, first step. It clears the two message
 * lines (0x01C93C: the 0x201 line filled with 0xFFFF, the 0x202 line masked
 * with 0xFE00, A5+0x344 cleared) and then rewrites the whole round state,
 * rebuilds the display and starts the round task through Line-A services that
 * yield (0x00CE12 / 0x00CF84 upload the palette and $A010/$A011 wait a frame
 * and spawn). The capture is taken at 0x00ACFC (jsr 0x00CE12) because every
 * later exit crosses the VBlank, so the translation covers the message-line
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * reset only. */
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
    a0 = text_cell(m, r, 0x01C952u, 0x0201u, d0);           /* 0x01C948 */
    r->a[7] += 4u;                               /* 0x01C952 adda.w #4,a7 */
    r->a[0] = a0;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C958 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a1 = text_cell(m, r, 0x01C96Eu, 0x0202u, d0);           /* 0x01C964 */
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

int Bb_00ACF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0000ACFCu);                /* 0x00ACF6 jsr 0x01C93C */
    h_01C93C(m, r);
    r->a[7] = sp;                                /* back to the entry SP */
    return 0;                                    /* stop at 0x00ACFC (captured exit) */
}
