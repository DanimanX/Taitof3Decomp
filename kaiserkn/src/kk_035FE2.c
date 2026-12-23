/* ROM 0x035FE2, 0x036000: CPU AI behaviour (pointer table 0x035F2A): set A2+0x58 = 1 and wait a frame in
   0x02A8A2 while the distance D2 is > 0x9A (leave to 0x0337C8 when A2+0x138 is clear), then issue command
   0x1F via 0x02A96A and, on an odd random draw, command 0x0F; ends at 0x0337C8.
   Task segments: entry 0x035FE2 and the resume points after each yielding call (0x035FEE, 0x036008,
   0x03601E) up to the next 0x000A86 or 0x0337C8. 0x036000 is Ghidra's bogus entry on the immediate word of
   the move.w #$1f,d0 at 0x035FFE (covered here). */
#include "kk_auto.h"

int Kk_035FE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x035FFEu: goto L_035FFE; /* from the table at 0x035F22 */
    case 0x035FE2u: goto L_035FE2;
    case 0x035FEEu: goto L_035FEE;
    case 0x036008u: goto L_036008;
    case 0x03601Eu: goto L_03601E;
    default: return -1;
    }

L_035FE2:
    wr16(m, a2 + 0x58u, 0x0001u);                                  /* 0x035FE2 move.w #$1,$58(a2) */
    push_long(m, r, 0x00035FEEu);                                  /* 0x035FE8 jsr $2a8a2.l */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_035FEE:                                                          /* resumes here when 0x02A8A2 returns */
    if (rd16(m, a2 + 0x138u) == 0u) {                              /* 0x035FEE tst.w $138(a2) ; 0x035FF2 beq.w $337c8 */
        r->pc = 0x0337C8u;
        return 0;
    }
    if ((uint16_t)r->d[2] > 0x009Au)                               /* 0x035FF6 cmpi.w #$9a,d2 ; 0x035FFA bhi.w $35fe2 */
        goto L_035FE2;
L_035FFE:
    r->d[0] = set_word(r->d[0], 0x001Fu);                          /* 0x035FFE move.w #$1f,d0 */
    push_long(m, r, 0x00036008u);                                  /* 0x036002 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);

L_036008:                                                          /* resumes here when 0x02A96A returns */
    push_long(m, r, 0x0003600Cu);                                  /* 0x036008 jsr $1ff4.w */
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    if (Kk_001FFA(m, r) < 0)                                       /* 0x001FFA falls through, rts to 0x03600C */
        return -1;
    if ((r->d[0] & 1u) == 0u) {                                    /* 0x03600C btst.b #$0,d0 ; 0x036010 beq.w $337c8 */
        r->pc = 0x0337C8u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], 0x000Fu);                          /* 0x036014 move.w #$f,d0 */
    push_long(m, r, 0x0003601Eu);                                  /* 0x036018 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);

L_03601E:
    r->pc = 0x0337C8u;                                             /* 0x03601E bra.w $337c8 */
    return 0;
}
