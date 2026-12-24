/* ROM 0x061E52: task sliding A5+0x677E while stepping sprite animation slot 0 via 0x05FB8A, yielding 1 frame per step. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_061E52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    switch (r->pc) {
    case 0x061E52u: goto L_061E52;
    case 0x061EA8u: goto L_061EA8;
    default: return -1;
    }

L_061E52:
    r->d[1] = 0u;                                                  /* 0x061E52 moveq #$0,d1 */
    goto L_061E54;

L_061EA8:
    r->a[7] += 2u;                                                 /* 0x061EA8 addq.l #$2,a7 */
    /* 0x061EAA bra.w $61e54 */

L_061E54:
    d1 = r->d[1];
    d0 = (d1 >> 16) | (d1 << 16);                                  /* 0x061E54..0x061E56 move.l d1,d0 ; swap d0 */
    r->d[0] = d0;
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) {                    /* 0x061E58..0x061E5E btst.b #$3,$67c2(a5) ; bne.b $61e70 */
        if ((d0 & 0xFFFFu) != 0x00D0u) {                           /* 0x061E60..0x061E64 cmpi.w #$d0,d0 ; beq.w $61e7e */
            d1 += 0x0001A000u;                                     /* 0x061E68 addi.l #$1a000,d1 ; 0x061E6E bra.b $61e7e */
        }
    } else {
        if ((d0 & 0xFFFFu) == 0x0170u) {                           /* 0x061E70..0x061E74 cmpi.w #$170,d0 ; beq.w $61eae */
            wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x08u)); /* 0x061EAE bclr.b #$3,$67c2(a5) */
            push_long(m, r, 0x00061EB8u);                          /* 0x061EB4 jsr $cfe.w */
            return sKk_000CFE(m, r);
        }
        d1 += 0x00040000u;                                         /* 0x061E78 addi.l #$40000,d1 */
    }
    r->d[1] = d1;
    wr32(m, a5 + 0x677Eu, d1);                                     /* 0x061E7E move.l d1,$677e(a5) */
    push_long(m, r, d1);                                           /* 0x061E82 movem.l d1,-(a7) */
    r->d[0] = 7u;                                                  /* 0x061E86 moveq #$7,d0 */
    r->d[1] = (d1 & 0xFFFFFF00u) | 0xFFu;                          /* 0x061E88 move.b #$ff,d1 */
    r->d[4] = 2u;                                                  /* 0x061E8C moveq #$2,d4 */
    push_long(m, r, 0x00061E94u);                                  /* 0x061E8E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061E94 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x061E98 move.l #$0,$677e(a5) */
    push_word(m, r, 1u);                                           /* 0x061EA0 move.w #$1,-(a7) */
    push_long(m, r, 0x00061EA8u);                                  /* 0x061EA4 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
