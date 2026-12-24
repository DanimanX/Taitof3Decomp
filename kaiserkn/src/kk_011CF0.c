/* ROM 0x011CF0: enter fighter state 0x60 via Kk_0066D0/Kk_007C16(0x39), wait for air/Y==0, and tail-jump to recovery 0x005A74 (exits at 0x005B04). */
#include "kk_auto.h"

int Kk_011CF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x011D02u) goto L_011D02;
    if (r->pc == 0x011CFAu) {                                      /* second entry: the stronger form, move 0x61 */
        r->d[6] = 4u;                                              /* 0x011CFA moveq #$4,d6 */
        wr16(m, a2 + 0x5Au, 0x0061u);                              /* 0x011CFC move.w #$61,$5a(a2) */
    } else {
        r->d[6] = 3u;                                              /* 0x011CF0 moveq #$3,d6 */
        wr16(m, a2 + 0x5Au, 0x0060u);                              /* 0x011CF2..0x011CF8 move.w #$60,$5a(a2) ; bra.b $11d02 */
    }

L_011D02:
    push_long(m, r, 0x00011D06u);                                  /* 0x011D02 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x011D06 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0039u);                          /* 0x011D0A move.w #$39,d0 */
    push_long(m, r, 0x00011D14u);                                  /* 0x011D0E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x011D14 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x011D18 bclr.b #$2,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x011D1E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x011D22 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x011D26 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x011D2A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x011D2E clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x011D32 move.w #$b,$10(a2) */

    if (rd32(m, a2 + 8u) == 0u) {                                  /* 0x011D38..0x011D3C tst.l $8(a2) ; beq.w $11de2 */
        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));      /* 0x011DE2 bclr.b #$3,$2(a2) */
        return (r->pc = 0x005A74u, Kk_005A74(m, r));                                   /* 0x011DE8 jmp $5a74.w */
    }

    r->pc = 0x011D38u;                                             /* the loop head again, 0x8(a2) != 0 */
    return Kk_011D38(m, r);
}
