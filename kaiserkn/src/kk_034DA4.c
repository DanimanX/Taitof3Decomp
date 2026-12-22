/* ROM 0x034DA4: AI handlers 0x034DA4-0x034DE5 (targets of the weight table 0x03493E), ending in 0x0337C8, 0x034CBC, 0x03673E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034DA4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034DCAu: goto L_034DCA;   /* other entry of this span */
    case 0x034DD8u: goto L_034DD8;   /* other entry of this span */
    case 0x034DAEu: goto L_034DAE;
    case 0x034DD4u: goto L_034DD4;
    case 0x034DE2u: goto L_034DE2;
    default: goto L_034DA4;
    }

L_034DA4:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x034DA4 move.w #$1f, d0 */
    push_long(m, r, 0x034DAEu);                                        /* 0x034DA8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034DAE:
    if ((r->d[6] & 0x80000000u) != 0u) return leave(r, 0x0337C8u);     /* 0x034DAE btst.b #$1f, d6; 0x034DB2 bne.w $337c8 */
    if ((uint16_t)r->d[2] > 0x76u) return leave(r, 0x0337C8u);         /* 0x034DB6 cmpi.w #$76, d2; 0x034DBA bhi.w $337c8 */
    if ((uint16_t)r->d[2] > 0x71u) return leave(r, 0x03673Eu);         /* 0x034DBE cmpi.w #$71, d2; 0x034DC2 bhi.w $3673e */
    return leave(r, 0x034CBCu);                                        /* 0x034DC6 bra.w $34cbc */
L_034DCA:
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x034DCA move.w #$9, d0 */
    push_long(m, r, 0x034DD4u);                                        /* 0x034DCE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034DD4:
    return leave(r, 0x0337C8u);                                        /* 0x034DD4 bra.w $337c8 */
L_034DD8:
    r->d[0] = set_word(r->d[0], 0xBu);                                 /* 0x034DD8 move.w #$b, d0 */
    push_long(m, r, 0x034DE2u);                                        /* 0x034DDC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034DE2:
    return leave(r, 0x0337C8u);                                        /* 0x034DE2 bra.w $337c8 */
}
