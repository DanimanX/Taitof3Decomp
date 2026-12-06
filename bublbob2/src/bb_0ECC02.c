/* ROM 0x0ECC02: debug line: push the three word arguments 0x0C, 0x0A and 0
 * and the format string 0x000ECC1C ("PUSH TEST SWITCH") and print it through
 * Line-A 0xA008 (0x0EE97E character-RAM row draw). The capture closes right
 * after the service returns (0x0ECC16), so the advanced text cursor
 * A5-0x78A8 and the character-RAM row are part of the pair. What follows
 * (0x0ECC16 lea 0xA(a7),a7, the 0x4A0000 port write/poll and the second
 * message) is not reached.
 * Fixed: Line-A frame SR is supervisor+Z (0x2004) and the stacked PC is
 * 0x0ECC16 (0x0EA2C8 skips opcode + extension word). The D1/A1 save below
 * still depends on Bb_0EE97E (0x0EE97E saves A1/D1 at the wrong depth). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA008 (same frame model as bb_0004BA.c /
 * bb_0012F4.c): the handler reads its arguments from A6+0xC and the
 * dispatcher restores D0/A0 from the frame, so only the handler's RAM
 * effects survive. */
static int line_a_a008(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;
    uint32_t args_sp = r->a[7];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    /* Supervisor SR (S set) with the Z flag the preceding move.w #$0,-(a7)
     * leaves behind. */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2004u));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000008u;                     /* 0x0EA2D0 opcode & 0x7f */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE97E */
    if (Bb_0EE97E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

int Bb_0ECC02(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x000Cu);                   /* 0x0ECC02 move.w #$c,-(a7) */
    push_word(m, r, 0x000Au);                   /* 0x0ECC06 move.w #$a,-(a7) */
    push_word(m, r, 0u);                        /* 0x0ECC0A move.w #$0,-(a7) */
    push_long(m, r, 0x000ECC1Cu);               /* 0x0ECC0E pea.l $ecc1c(pc) */
    /* The stacked PC is the 0xA008 word itself; the dispatcher skips the
     * opcode and its extension word, so the frame holds 0x0ECC16. */
    if (line_a_a008(m, r, 0x000ECC16u) < 0)     /* 0x0ECC12 dc.w $a008 */
        return -1;
    return 0;                                   /* capture exit: 0x0ECC16 */
}
