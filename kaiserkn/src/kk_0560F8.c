/* ROM 0x0560F8: task: moves the screen 16 pixels up and down, 14 times; 0x056188: shake step (nothing refers to it) */
#include "kk_auto.h"



int Kk_0560F8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000560F8u: goto L_0560F8;
    case 0x0005612Eu: goto L_05612E;
    case 0x0005613Cu: goto L_05613C;
    case 0x00056170u: goto L_056170;
    case 0x0005617Eu: goto L_05617E;
    case 0x00056188u: goto L_056188;
    default: return -1;
    }

L_0560F8:
    r->d[1] = set_word(r->d[1], 0x000Du);                              /* 0x0560F8 move.w #$d, d1 */
L_0560FC:
    r->d[2] = set_word(r->d[2], 0x0003u);                              /* 0x0560FC move.w #$3, d2 */
    r->d[0] = 0u;                                                      /* 0x056100 moveq #$0, d0 */
L_056102:
    r->d[0] -= 0x00010000u;                                            /* 0x056102 subi.l #$10000, d0 */
    wr32(m, a5 - 0x7ECCu, rd32(m, a5 - 0x7ECCu) - 0x00010000u);        /* 0x056108 subi.l #$10000, -$7ecc(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EBCu) - 0x00010000u);        /* 0x056110 subi.l #$10000, -$7ebc(a5) */
    if (r->d[0] == 0xFFF00000u) goto L_056134;                         /* 0x056118..0x05611E cmpi.l #$fff00000, d0 ; beq.w $56134 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));             /* 0x056122 dbra d2, $56102 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_056102;
    push_word(m, r, 0x0001u);                                          /* 0x056126 move.w #$1, -(a7) */
    push_long(m, r, 0x0005612Eu);                                      /* 0x05612A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05612E:
    r->a[7] += 2u;                                                     /* 0x05612E addq.l #$2, a7 */
    goto L_056102;                                                     /* 0x056130 bra.w $56102 */
L_056134:
    push_word(m, r, 0x0001u);                                          /* 0x056134 move.w #$1, -(a7) */
    push_long(m, r, 0x0005613Cu);                                      /* 0x056138 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05613C:
    r->a[7] += 2u;                                                     /* 0x05613C addq.l #$2, a7 */
    r->d[2] = set_word(r->d[2], 0x0003u);                              /* 0x05613E move.w #$3, d2 */
    r->d[0] = 0u;                                                      /* 0x056142 moveq #$0, d0 */
L_056144:
    r->d[0] += 0x00010000u;                                            /* 0x056144 addi.l #$10000, d0 */
    wr32(m, a5 - 0x7ECCu, rd32(m, a5 - 0x7ECCu) + 0x00010000u);        /* 0x05614A addi.l #$10000, -$7ecc(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EBCu) + 0x00010000u);        /* 0x056152 addi.l #$10000, -$7ebc(a5) */
    if (r->d[0] == 0x00100000u) goto L_056176;                         /* 0x05615A..0x056160 cmpi.l #$100000, d0 ; beq.w $56176 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));             /* 0x056164 dbra d2, $56144 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_056144;
    push_word(m, r, 0x0001u);                                          /* 0x056168 move.w #$1, -(a7) */
    push_long(m, r, 0x00056170u);                                      /* 0x05616C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056170:
    r->a[7] += 2u;                                                     /* 0x056170 addq.l #$2, a7 */
    goto L_056144;                                                     /* 0x056172 bra.w $56144 */
L_056176:
    push_word(m, r, 0x0001u);                                          /* 0x056176 move.w #$1, -(a7) */
    push_long(m, r, 0x0005617Eu);                                      /* 0x05617A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05617E:
    r->a[7] += 2u;                                                     /* 0x05617E addq.l #$2, a7 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x056180 dbra d1, $560fc */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0560FC;
    push_long(m, r, 0x00056188u);                                      /* 0x056184 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_056188:
    r->d[2] += r->d[3];                                                /* 0x056188 add.l d3, d2 */
    if ((int32_t)r->d[2] > 1048576) goto L_0561AE;                     /* 0x05618A..0x056190 cmpi.l #$100000, d2 ; bgt.l $561ae */
    r->d[4] = r->d[3];                                                 /* 0x056196 move.l d3, d4 */
    if ((r->d[1] & 0x1u) != 0u) goto L_0561A0;                         /* 0x056198..0x05619C btst.b #$0, d1 ; bne.b $561a0 */
    r->d[4] = (uint32_t)(0u - r->d[4]);                                /* 0x05619E neg.l d4 */
L_0561A0:
    wr32(m, a5 - 0x7EDCu, rd32(m, a5 - 0x7EDCu) + r->d[4]);            /* 0x0561A0 add.l d4, -$7edc(a5) */
    wr32(m, a5 - 0x7ECCu, rd32(m, a5 - 0x7ECCu) + r->d[4]);            /* 0x0561A4 add.l d4, -$7ecc(a5) */
    wr32(m, a5 - 0x7EBCu, rd32(m, a5 - 0x7EBCu) + r->d[4]);            /* 0x0561A8 add.l d4, -$7ebc(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0561AC rts  */
    return 0;
L_0561AE:
    r->d[2] = 0u;                                                      /* 0x0561AE moveq #$0, d2 */
    r->d[1] = (uint32_t)(r->d[1] ^ 0x1u);                              /* 0x0561B0 bchg.b #$0, d1 */
    goto L_056188;                                                     /* 0x0561B4 bra.w $56188 */
}
