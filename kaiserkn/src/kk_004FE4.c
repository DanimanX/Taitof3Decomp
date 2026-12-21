/* ROM 0x004FE4: if bit 6 of A5+0x3161 is clear and word A5+0x13A4 equals 4, call 0x097068(A5+0x13AC, 0x3C, A5+0x13AE, 0).
 * ROM 0x005008: Ghidra's separate entry for the low operand word ($7068) of the jsr $97068.l at 0x005004, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

int Kk_004FE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 + 0x3161u) & 0x40u) == 0u &&           /* 0x004FE4..0x004FEA btst.b #$6,$3161(a5) ; bne.b $500c */
        rd16(m, a5 + 0x13A4u) == 0x0004u) {               /* 0x004FEC..0x004FF2 cmpi.w #$4,$13a4(a5) ; bne.b $500c */
        push_word(m, r, 0x0000u);                         /* 0x004FF4 move.w #$0,-(a7) */
        push_word(m, r, rd16(m, a5 + 0x13AEu));           /* 0x004FF8 move.w $13ae(a5),-(a7) */
        push_word(m, r, 0x003Cu);                         /* 0x004FFC move.w #$3c,-(a7) */
        push_word(m, r, rd16(m, a5 + 0x13ACu));           /* 0x005000 move.w $13ac(a5),-(a7) */
        push_long(m, r, 0x0000500Au);                     /* 0x005004 jsr $97068.l */
        if (Kk_097068(m, r) < 0) {
            return -1;
        }
        r->a[7] += 8u;                                    /* 0x00500A addq.l #$8,a7 */
    }
    r->a[7] += 4u;                                        /* 0x00500C rts */
    return 0;
}
