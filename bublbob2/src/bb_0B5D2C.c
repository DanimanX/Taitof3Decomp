/* ROM 0x0B5D2C: (task-body prefix) spawns the three "coin/score" sparkles of
 * the current counter through 0x0AFC24 using the word tables at 0x0B5DF6 /
 * 0x0B5E16, then for the two channels selected by the bit mask at A5+0x2A2
 * spawns the sprite at A5+0x6DBE+2*D0 and the +0x30 follow-up, clears the
 * per-channel byte A5+0x6DCA+D0, installs the handler pointer from the long
 * table 0x0B5E36 and rebuilds ranking line D6 through 0x0B66D8.
 * It never returns (it is entered with its "return address" as the stack
 * argument at SP+4, which `adda.w #4,a7` keeps): the body ends at the $A010
 * task yield at 0x0B5DE8 (the sound step at 0x0B5DF0 and the 0x1C87E call run
 * after the yield), so the capture's post state is taken at that instruction
 * and the draft stops there with A7 as the ROM has it.
 * Fix: publish the loop d0/d1 before each 0x0AFC24 call (its 0x0174B2 save
 * reads them) instead of leaving the stale entry values in the registers. */
#include "bb_auto.h"

int Bb_0B5D2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d6 = r->d[6];
    uint32_t a3 = r->a[3];
    uint32_t table;

    r->a[7] += 4u;                                       /* 0x0B5D2C adda.w #$4,a7 */
    d0 = set_word(d0, 2u);                               /* 0x0B5D30 move.w #$2,d0 */
    do {                                                 /* 0x0B5D34 loop */
        d1 = set_word(d1, rd16(m, 0x000B5DF6u + (uint16_t)d0 * 2u)); /* 0x0B5D34 */
        push_word(m, r, 0x0133u);                        /* 0x0B5D3A */
        push_word(m, r, 0x00A0u);                        /* 0x0B5D3E */
        push_word(m, r, (uint16_t)d1);                   /* 0x0B5D42 */
        push_long(m, r, 0x000B5D4Au);                    /* 0x0B5D44 jsr 0x0AFC24 */
        r->d[0] = d0; r->d[1] = d1;                      /* registers the callee saves */
        Bb_0AFC24(m, r);
        r->a[7] += 6u;                                   /* 0x0B5D4A lea.l $6(a7),a7 */
        if (!(r->sr & 1u)) {                             /* 0x0B5D4E bcs */
            a3 = r->a[3];
            wr16(m, a3 + 4u, rd16(m, 0x000B5E16u + (uint16_t)d0 * 2u)); /* 0x0B5D50 */
        }
        r->sr = (uint16_t)((r->sr & ~1u) | (r->sr & 1u)); /* carry preserved by dbra */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0B5D58 dbra */
    } while ((uint16_t)d0 != 0xFFFFu);

    d0 = set_word(d0, 1u);                               /* 0x0B5D5C move.w #$1,d0 */
    do {                                                 /* 0x0B5D60 loop */
        if (!(rd8(m, a5 + 0x02A2u) & (uint8_t)(1u << ((uint16_t)d0 & 7u))))
            goto next;                                   /* 0x0B5D60 beq 0x0B5DE0 */

        d1 = set_word(d1, rd16(m, 0x000B5E06u + (uint16_t)d0 * 2u)); /* 0x0B5D66 */
        wr16(m, a5 + 0x6DBEu + (uint16_t)d0 * 2u, 0u);   /* 0x0B5D6C */
        push_word(m, r, 0x0133u);                        /* 0x0B5D72 */
        push_word(m, r, 0x00A0u);                        /* 0x0B5D76 */
        push_word(m, r, (uint16_t)d1);                   /* 0x0B5D7A */
        push_long(m, r, 0x000B5D82u);                    /* 0x0B5D7C jsr 0x0AFC24 */
        r->d[0] = d0; r->d[1] = d1;                      /* registers the callee saves */
        Bb_0AFC24(m, r);
        r->a[7] += 6u;                                   /* 0x0B5D82 lea.l $6(a7),a7 */
        if (!(r->sr & 1u)) {                             /* 0x0B5D86 bcs */
            a3 = r->a[3];
            wr16(m, a3 + 4u, rd16(m, 0x000B5E2Eu + (uint16_t)d0 * 2u)); /* 0x0B5D88 */
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x30u)); /* 0x0B5D90 addi.w #$30,d1 */
        push_word(m, r, 0x0133u);                        /* 0x0B5D94 */
        push_word(m, r, 0x00A0u);                        /* 0x0B5D98 */
        push_word(m, r, (uint16_t)d1);                   /* 0x0B5D9C */
        push_long(m, r, 0x000B5DA4u);                    /* 0x0B5D9E jsr 0x0AFC24 */
        r->d[0] = d0; r->d[1] = d1;                      /* registers the callee saves */
        Bb_0AFC24(m, r);
        r->a[7] += 6u;                                   /* 0x0B5DA4 lea.l $6(a7),a7 */
        if (r->sr & 1u)                                  /* 0x0B5DA8 bcs */
            goto next;                                   /* -> 0x0B5DE0 dbra */

        d1 = set_word(d1, rd8(m, a5 + 0x6DC8u + (uint16_t)d0)); /* 0x0B5DAA */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x000Fu));  /* 0x0B5DB0 andi.w #$f,d1 */
        if ((uint16_t)d1 != 0u) {                        /* 0x0B5DB4 beq 0x0B5DD8 */
            uint32_t sd0 = d0, sd1 = d1, sa3 = a3;
            wr8(m, a5 + 0x6DCAu + (uint16_t)d0, 0u);     /* 0x0B5DBA clr.b */
            table = rd32(m, 0x000B5E36u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0B5DC0 */
            r->a[0] = table;
            wr32(m, a5 + 0x6D84u + (uint16_t)d0 * 4u, table); /* 0x0B5DC6 */
            d6 = set_word(d6, (uint16_t)d1);             /* 0x0B5DCC move.w d1,d6 */
            d6 = set_word(d6, (uint16_t)((uint16_t)d6 - 1u)); /* 0x0B5DCE subq.w #1,d6 */
            push_long(m, r, 0x000B5DD4u);                /* 0x0B5DD0 bsr 0x0B66D8 */
            Bb_0B66D8(m, r);
            d0 = sd0; d1 = sd1; a3 = sa3;                /* 0x0B5DD4 movem.l (a7)+ */
            r->d[0] = d0; r->d[1] = d1; r->a[3] = a3;
            r->d[6] = d6;
        }
        a3 = r->a[3];
        wr16(m, a3 + 4u, rd16(m, 0x000B5E1Eu + (uint16_t)d1 * 2u)); /* 0x0B5DD8 */
next:
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0B5DE0 dbra */
    } while ((uint16_t)d0 != 0xFFFFu);

    push_word(m, r, 2u);                                 /* 0x0B5DE4 move.w #$2,-(a7) */
    /* 0x0B5DE8 dc.w $a010: task yield for one frame; the capture's post state
     * is taken at this instruction. */
    r->d[0] = d0; r->d[1] = d1; r->d[6] = d6;
    return 0;
}
