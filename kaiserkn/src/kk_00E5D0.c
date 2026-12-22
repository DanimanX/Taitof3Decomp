/* ROM 0x00E5D0: reaction to a hit (A2+0x58 of the table at 0x00CD98): put on the opponent (pointer +0x6C), 0x24 pixels beside, thrown up at speed 8. */
#include "kk_auto.h"

int Kk_00E5D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00E5E6u: goto L_00E5E6;
    case 0x00E65Cu: goto L_00E65C;
    default: goto L_00E5D0;
    }
L_00E5D0:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E5D0 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00E5EC;                /* 0x00E5D6..0x00E5DA tst.b $3c25(a5) ; beq.w $e5ec */
    push_word(m, r, 0x0001u);                                          /* 0x00E5DE move.w #$1, -(a7) */
    push_long(m, r, 0x00E5E6u);                                        /* 0x00E5E2 jsr $a86.w (yield) */
    r->pc = 0x000A86u;
    return 0;
L_00E5E6:
    r->a[7] += 0x2u;                                                   /* 0x00E5E6..0x00E5E8 addq.l #$2, a7 ; bra.w $e5ec */
    goto L_00E5EC;
L_00E5EC:
    wr32(m, a2 + 0x04u, rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u));         /* 0x00E5EC move.l ([$6c, a2], $4), $4(a2) */
    wr32(m, a2 + 0x08u, rd32(m, rd32(m, a2 + 0x6Cu) + 0x08u));         /* 0x00E5F6 move.l ([$6c, a2], $8), $8(a2) */
    wr16(m, a2 + 0x08u, (uint16_t)(rd16(m, a2 + 0x08u) + 0x0008u));    /* 0x00E600 addq.w #$8, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E604 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E608 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x00E60C move.l #$80000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E614 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x00E61C move.w $20(a2), $1e(a2) */
    wr32(m, a2 + 0x7Cu, 0u);                                           /* 0x00E622 clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                           /* 0x00E626 clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E62A clr.w $62(a2) */
    if ((rd8(m, a2 + 0x84u) & 0x01u) == 0u) goto L_00E63E;             /* 0x00E62E..0x00E634 btst.b #$0, $84(a2) ; beq.b $e63e */
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + 0x0024u));    /* 0x00E636..0x00E63C addi.w #$24, $4(a2) ; bra.b $e64c */
    goto L_00E64C;
L_00E63E:
    wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) - 0x0024u));    /* 0x00E63E..0x00E644 subi.w #$24, $4(a2) ; bra.b $e64c */
    goto L_00E64C;
L_00E646:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_00E65E;              /* 0x00E646..0x00E64A tst.l $8(a2) ; ble.b $e65e */
L_00E64C:
    if (rd16(m, a2 + 0x62u) != 0x000Cu) goto L_00E658;                 /* 0x00E64C..0x00E652 cmpi.w #$c, $62(a2) ; bne.b $e658 */
    push_long(m, r, 0x00E658u);                                        /* 0x00E654 jsr $7c74.w */
    if (Kk_007C74(m, r) < 0) return -1;
L_00E658:
    push_long(m, r, 0x00E65Cu);                                        /* 0x00E658 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E65C:
    goto L_00E646;                                                     /* 0x00E65C bra.b $e646 */
L_00E65E:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xF7u));         /* 0x00E65E bclr.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x001Eu);                              /* 0x00E664..0x00E668 move.w #$1e, d0 ; bra.w $cd80 */
    r->pc = 0x00CD80u; return 0;
}
