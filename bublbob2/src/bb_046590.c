/* ROM 0x046590: queue a DMA copy of 0x20 4-byte entries to palette RAM
 * 0x440800 from one of the two 0x80-byte halves of the table at 0x0465BE
 * (chosen by bit 0 of the word at A5-0x3272), via Line-A 0xA01F
 * (0x0EA2BC -> Bb_0ED85C, which fills the first free job slot at A5-0x7D5C).
 * Fixed (Codewhale, stack check): Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 * Fixed (r6): the frame SR word now keeps the caller's live interrupt mask
 * (r->sr) instead of a hard-coded 0x2700, so the routine is also right in a
 * context that runs unmasked (0x000BD6's chain needs 0x2000 there).
 */

#include "bb_auto.h"

int Bb_046590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x3272u) & 1u); /* 0x046590-0x046594 */
    uint32_t src, sv_d0, sv_a0, sv_a6, frame_a6;

    d0 = (uint16_t)(d0 << 7);                  /* 0x046598 lsl.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    src = 0x000465BEu + (uint32_t)(int32_t)(int16_t)d0;
    push_long(m, r, src);                      /* 0x04659A pea $465be(pc,d0.w) */
    push_long(m, r, 0x00440800u);              /* 0x04659E pea $440800.l */
    push_word(m, r, 0x0020u);                  /* 0x0465A4 */
    push_word(m, r, 4u);                       /* 0x0465A8 */
    push_word(m, r, 4u);                       /* 0x0465AC */
    push_word(m, r, 4u);                       /* 0x0465B0 */

    /* 0x0465B4 dc.w $a01f -> 0x0EA2BC -> Bb_0ED85C */
    sv_d0 = r->d[0];
    sv_a0 = r->a[0];
    sv_a6 = r->a[6];
    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    /* SR at the trap: the last flag-setting instruction is 0x0465B0
     * move.w #$4,-(a7) (MOVE sets N/Z from the source), so CCR = 0; the
     * interrupt mask is the live one, supervisor (S bit) set. */
    wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0xFF00u) | 0x2000u));
    wr32(m, r->a[7] + 2u, 0x000465B8u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2C8-0x0EA2D0 opcode & 0x7f */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, frame_a6 - 8u);          /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame_a6 - 4u);
    r->a[6] = rd32(m, frame_a6);               /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame_a6 + 12u;
    r->a[7] += 0x10u;                          /* 0x0465B8 adda.w #$10,a7 */
    r->a[7] += 4u;                             /* 0x0465BC rts */
    return 0;
}
