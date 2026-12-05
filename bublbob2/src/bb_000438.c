/* ROM 0x000438: return point of the 0xA011 Line-A call — drop its eight
 * argument bytes and either yield again (bit 1 of A5-0x78CC still set) or
 * raise A5-0x7E62, run the 0x0004BA init chain and jump to 0x00EA5A4.
 *
 *   000438 508F            addq.l #8,a7
 *   00043A 6012            bra.b 0x44E
 *   00043C 3F3C 0001       move.w #$1,-(a7)       (the yield-loop branch)
 *   000440 A010            dc.w $a010
 *   000444 548F            addq.l #2,a7
 *   000446 526D 8002       addq.w #1,-$7FFE(a5)
 *   00044A 52AD 8006       addq.l #1,-$7FFA(a5)
 *   00044E 082D 0001 8734  btst.b #$1,-$78CC(a5)
 *   000454 66E6            bne.b 0x43C
 *   000456 50ED 819E       st.b -$7E62(a5)
 *   00045A 6100 005E       bsr.w 0x4BA
 *   00045E 4EF9 000EA5A4   jmp $ea5a4.l
 *
 * The 0x0004BA init chain is fully translated (Bb_0004BA), so the
 * bit-1-clear path is covered; the 0x00043C yield loop only pushes the
 * one-frame word and suspends, so it has no observable state to translate
 * (return 0 there, like the $A010 trap the capture would close on).
 *
 * Capture: F3_INJECT=000438 F3_INJECT_AT=01B6E0 F3_EXIT=0EA5A4 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=400734=00, state P_play2500: 1 pair
 * (the init chain clears the task tables and the character map). */
#include "bb_auto.h"

int Bb_000438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 8u;                              /* 0x000438 addq.l #8,a7 */
    /* 0x00043A bra.b $44e */
    if ((rd8(m, a5 - 0x78CCu) & 0x02u) != 0u) { /* 0x00044E btst.b #$1 ; 0x000454 bne */
        push_word(m, r, 1u);                    /* 0x00043C move.w #$1,-(a7) */
        /* 0x000440 dc.w $a010: task yield; nothing observable before it. */
        return 0;
    }
    wr8(m, a5 - 0x7E62u, 0xFFu);                /* 0x000456 st.b -$7e62(a5) */
    push_long(m, r, 0x0000045Eu);               /* 0x00045A bsr.w $4ba */
    if (Bb_0004BA(m, r) < 0)
        return -1;
    /* 0x00045E jmp $ea5a4.l: the capture's post state is taken at 0x0EA5A4. */
    return 0;
}
