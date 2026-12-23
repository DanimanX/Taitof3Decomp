/* ROM 0x00609C: run fighter state 0x0F (stun/dizzy/mash-out) until mash timer A2+0x88 expires or interrupt, exiting via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_00609C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    wr16(m, a2 + 0x5Au, 0x000Fu);                                  /* 0x00609C move.w #$f,$5a(a2) */
    push_long(m, r, 0x000060A6u);                                  /* 0x0060A2 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x0060A6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0060AA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x0060AE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x0060B2 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x0060B6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0060BA move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x0060C0 move.w $bc(a2),$1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0060C6 move.w $20(a2),$1e(a2) */

    for (;;) {
        if ((rd8(m, a2 + 3u) & 0x10u) == 0u) {                     /* 0x0060CC..0x0060D2 btst.b #$4,$3(a2) ; bne.w $6148 */
            if (rd8(m, a5 + 0x139Au) != 0u) {                      /* 0x0060D6..0x0060DA tst.b $139a(a5) ; bne.b $60e4 */
                wr16(m, a2 + 0x58u, 0u);                           /* 0x0060E4 clr.w $58(a2) */
                break;
            }
            {
                int16_t rem = (int16_t)(rd16(m, a2 + 0x88u) - 2u); /* 0x0060DC subq.w #$2,$88(a2) */
                uint16_t prev = rd16(m, a2 + 0x88u);
                wr16(m, a2 + 0x88u, (uint16_t)rem);
                if ((int16_t)prev <= 2) {                          /* 0x0060E0 bgt.b $60fc */
                    break;                                         /* 0x0060E2 bra.b $60e8 */
                }
            }
            {
                uint8_t d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x0Fu); /* 0x0060FC..0x006104 */
                uint8_t d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x0Fu); /* 0x006100..0x006108 */
                if (d0b != d1b) {                                  /* 0x00610C..0x00610E */
                    wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006110 */
                    wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006114 */
                }
                d0b = (uint8_t)(rd8(m, a2 + 0x66u) & 0x70u);       /* 0x006118..0x006120 */
                d1b = (uint8_t)(rd8(m, a2 + 0x67u) & 0x70u);       /* 0x00611C..0x006124 */
                if (d0b != d1b) {                                  /* 0x006128..0x00612A */
                    wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x00612C */
                    wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006130 */
                }
                d0b = rd8(m, a2 + 0x68u);                          /* 0x006134 */
                d1b = rd8(m, a2 + 0x69u);                          /* 0x006138 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                if (d0b != d1b) {                                  /* 0x00613C..0x00613E */
                    wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006140 */
                    wr16(m, a2 + 0x88u, (uint16_t)(rd16(m, a2 + 0x88u) - 3u)); /* 0x006144 */
                }
            }
        }
        push_long(m, r, 0x0000614Cu);                              /* 0x006148 jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x00614C */
    }

    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x10u));          /* 0x0060E8 bclr.b #$4,$2(a2) */
    wr16(m, a2 + 0x88u, 0u);                                       /* 0x0060EE clr.w $88(a2) */
    wr16(m, a2 + 0x86u, 0u);                                       /* 0x0060F2 clr.w $86(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x0060F6 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x0060FA jmp (a0) (stack untouched) */
}
