/* ROM 0x003B9A: execute one opcode of the bytecode script stream pointed at by
 * A3 against the script context at A4. The opcode is the word at (A3)+, doubled
 * and used as a word index into the 12-entry handler-offset table at ROM
 * 0x3BA6; the offset is left in D0.w and the routine tail-jumps to
 * 0x3BA6+offset. Every handler consumes its operands from the stream, stores
 * them into the A4 context and ends at the shared exit 0x003DBE, which writes
 * the advanced script pointer to A4+0x1C and returns:
 *
 *   003B9A  301b            move.w (a3)+,d0
 *   003B9C  d040            add.w  d0,d0              ; opcode*2, 16-bit
 *   003B9E  303b 0006       move.w 6(pc,d0.w),d0      ; PC base = 0x3BA0 -> 0x3BA6
 *   003BA2  4efb 0002       jmp    2(pc,d0.w)         ; PC base = 0x3BA4 -> 0x3BA6
 *
 * Handler table at ROM 0x3BA6 (word offsets from 0x3BA6), opcode -> target:
 *   0:0x030 -> 3BD6   1:0x040 -> 3BE6   2:0x04e -> 3BF4   3:0x05c -> 3C02
 *   4:0x06a -> 3C10   5:0x078 -> 3C1E   6:0x07e -> 3C24   7:0x08e -> 3C34
 *   8:0x098 -> 3C3E   9:0x0a4 -> 3C4A  10:0x0b6 -> 3C5C  11:0x0c8 -> 3C6E
 * followed by 0xffff filler entries (target 0x3BA5, misaligned, never used).
 *
 * Only D0.w (the table entry), A3 (the script pointer) and the A4 context
 * change; the handler's `bra.w 0x3DBE` stores A3 at A4+0x1C and the rts there
 * pops the return address, so SP ends at entry SP + 4. */
#include "ea_auto.h"

/* ROM 0x003DC4: the "special value" check shared by opcodes 1..4 — a long
 * operand equal to 0x3B96 also flags word 1 at A4+0x44:
 *   003DC4  cmpi.l #$3b96,d0 ; bne.s 0x3DD2 ; move.w #$1,$44(a4) ; rts */
static void s_003DC4_FlagA4(const f3mem_t *m, uint32_t a4, uint32_t d0)
{
    if (d0 == 0x003B96u)
        wr16(m, a4 + 0x0044u, 1u);
}

int Ea_003B9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t sp = r->a[7];
    uint16_t op, ent;
    uint32_t tgt;

    op = rd16(m, a3);                                   /* 0x003B9A move.w (a3)+,d0 */
    a3 += 2u;
    op = (uint16_t)(op + op);                           /* 0x003B9C add.w d0,d0 */
    ent = rd16(m, (uint32_t)(0x3BA6 + (int32_t)(int16_t)op)); /* 0x003B9E */
    d0 = (d0 & 0xFFFF0000u) | ent;                      /* move.w into D0.w only */
    tgt = (uint32_t)(0x3BA6 + (int32_t)(int16_t)ent);   /* 0x003BA2 jmp, .w index */

    switch (tgt) {
    case 0x3BD6u: {                                     /* opcode 0: call the
                                                         * script-supplied
                                                         * callback at (A3)+ */
        uint32_t a0 = rd32(m, a3);                      /* 0x003BD6 movea.l (a3)+,a0 */
        a3 += 4u;
        wr32(m, a4 + 0x001Cu, a3);                      /* 0x003BD8 */
        (void)a0;
        /* 0x003BDC jsr (a0) calls a code pointer stored in the script; there is
         * no C target for it. No captured pair reaches this opcode. */
        return -1;
    }

    case 0x3BE6u:                                       /* opcode 1: long -> A4+0x0C */
        d0 = rd32(m, a3);                               /* 0x003BE6 move.l (a3)+,d0 */
        a3 += 4u;
        s_003DC4_FlagA4(m, a4, d0);                     /* 0x003BE8 bsr.w 0x3DC4 */
        wr32(m, a4 + 0x000Cu, d0);                      /* 0x003BEC move.l d0,$c(a4) */
        break;

    case 0x3BF4u:                                       /* opcode 2: long -> A4+0x10 */
        d0 = rd32(m, a3);                               /* 0x003BF4 */
        a3 += 4u;
        s_003DC4_FlagA4(m, a4, d0);                     /* 0x003BF6 */
        wr32(m, a4 + 0x0010u, d0);                      /* 0x003BFA */
        break;

    case 0x3C02u:                                       /* opcode 3: long -> A4+0x14 */
        d0 = rd32(m, a3);                               /* 0x003C02 */
        a3 += 4u;
        s_003DC4_FlagA4(m, a4, d0);                     /* 0x003C04 */
        wr32(m, a4 + 0x0014u, d0);                      /* 0x003C08 */
        break;

    case 0x3C10u:                                       /* opcode 4: long -> A4+0x18 */
        d0 = rd32(m, a3);                               /* 0x003C10 */
        a3 += 4u;
        s_003DC4_FlagA4(m, a4, d0);                     /* 0x003C12 */
        wr32(m, a4 + 0x0018u, d0);                      /* 0x003C16 */
        break;

    case 0x3C1Eu:                                       /* opcode 5: jump — the
                                                         * long at (A3) (not
                                                         * advanced) becomes the
                                                         * new script pointer */
        a3 = rd32(m, a3);                               /* 0x003C1E movea.l (a3),a3 */
        break;

    case 0x3C24u:                                       /* opcode 6: three words */
        wr16(m, a4 + 0x0070u, rd16(m, a3));             /* 0x003C24 move.w (a3)+,$70(a4) */
        a3 += 2u;
        wr16(m, a4 + 0x0072u, rd16(m, a3));             /* 0x003C28 */
        a3 += 2u;
        wr16(m, a4 + 0x0074u, rd16(m, a3));             /* 0x003C2C */
        a3 += 2u;
        break;

    case 0x3C34u:                                       /* opcode 7: word, then
                                                         * skip a word */
        wr16(m, a4 + 0x0096u, rd16(m, a3));             /* 0x003C34 move.w (a3)+,$96(a4) */
        a3 += 2u;
        (void)rd16(m, a3);                              /* 0x003C38 tst.w (a3)+ */
        a3 += 2u;
        break;

    case 0x3C3Eu:                                       /* opcode 8: two words */
        wr16(m, a4 + 0x0076u, rd16(m, a3));             /* 0x003C3E */
        a3 += 2u;
        wr16(m, a4 + 0x0078u, rd16(m, a3));             /* 0x003C42 */
        a3 += 2u;
        break;

    case 0x3C4Au: {                                     /* opcode 9: push the
                                                         * current stream pointer
                                                         * on the A4+0x20 stack,
                                                         * then jump to the long
                                                         * operand */
        uint32_t a0;
        d0 = rd32(m, a3);                               /* 0x003C4A move.l (a3)+,d0 */
        a3 += 4u;
        a0 = rd32(m, a4 + 0x0020u);                     /* 0x003C4C movea.l $20(a4),a0 */
        a0 -= 4u;                                       /* 0x003C50 move.l a3,-(a0) */
        wr32(m, a0, a3);
        wr32(m, a4 + 0x0020u, a0);                      /* 0x003C52 move.l a0,$20(a4) */
        r->a[0] = a0;
        a3 = d0;                                        /* 0x003C56 movea.l d0,a3 */
        break;
    }

    case 0x3C5Cu: {                                     /* opcode 10: pop the
                                                         * stream pointer back
                                                         * off the A4+0x20 stack */
        uint32_t a0 = rd32(m, a4 + 0x0020u);            /* 0x003C5C movea.l $20(a4),a0 */
        a3 = rd32(m, a0);                               /* 0x003C60 movea.l (a0)+,a3 */
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);                           /* 0x003C62 clr.l -$4(a0) */
        wr32(m, a4 + 0x0020u, a0);                      /* 0x003C66 move.l a0,$20(a4) */
        r->a[0] = a0;
        break;
    }

    case 0x3C6Eu:                                       /* opcode 11: word -> A4+0x44,
                                                         * skip a word, long -> A4+0x08 */
        wr16(m, a4 + 0x0044u, rd16(m, a3));             /* 0x003C6E move.w (a3)+,$44(a4) */
        a3 += 2u;
        a3 += 2u;                                       /* 0x003C72 addq.w #$2,a3 */
        wr32(m, a4 + 0x0008u, rd32(m, a3));             /* 0x003C74 move.l (a3)+,$8(a4) */
        a3 += 4u;
        break;

    default:
        /* filler table entries 12..14 (0xffff) and any stream that indexes past
         * the handler table land at 0x3BA5, an odd address the game never uses. */
        return -1;
    }

    wr32(m, a4 + 0x001Cu, a3);                          /* 0x003DBE move.l a3,$1c(a4) */
    r->d[0] = d0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* the rts pops the return address */
    return 0;
}
