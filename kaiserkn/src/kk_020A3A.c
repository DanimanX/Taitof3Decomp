/* ROM 0x020A3A: effect task: waits until frame 0x19 of the object A2, plays sound 0xD5 and shows the tiles of the table 0x020AA4, one word per frame */
#include "kk_auto.h"

/* DATA 0x020A1E-0x020A2B: tile word list of routine 0x02097E (lea at 020986), ends with FFFF */
/* DATA 0x020A2C-0x020A39: second list of the same routine (lea at 02098C), ends with FFFF */
/* DATA 0x020AA4-0x020AD3: tile word list read here through A4 (lea at 020A62), 0000 = blank frame, ends with FFFF */

int Kk_020A3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00020A3Au: goto L_020A3A;
    case 0x00020A4Cu: goto L_020A4C;
    case 0x00020A8Cu: goto L_020A8C;
    default: return -1;
    }

L_020A3A:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020A3A movea.l (a7)+, a2 */
    r->a[7] += 4u;
L_020A3C:
    if (rd16(m, r->a[2] + 0x62u) == 0x0019u) goto L_020A50;            /* 0x020A3C..0x020A42 cmpi.w #$19, $62(a2) ; beq.b $20a50 */
    push_word(m, r, 0x0001u);                                          /* 0x020A44 move.w #$1, -(a7) */
    push_long(m, r, 0x00020A4Cu);                                      /* 0x020A48 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020A4C:
    r->a[7] += 2u;                                                     /* 0x020A4C addq.l #$2, a7 */
    goto L_020A3C;                                                     /* 0x020A4E bra.b $20a3c */
L_020A50:
    push_long(m, r, r->d[0]);                                          /* 0x020A50 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00D5u);                              /* 0x020A54 move.w #$d5, d0 */
    push_long(m, r, 0x00020A5Eu);                                      /* 0x020A58 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020A5E movem.l (a7)+, d0 */
    r->a[4] = 0x00020AA4u;                                             /* 0x020A62 lea.l $20aa4(pc), a4 */
L_020A66:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x020A66..0x020A6A move.w (a4), d0 ; bmi.b $20aa0 ; beq.b $20a84 */
    if ((int16_t)r->d[0] < 0) goto L_020AA0;
    if ((uint16_t)r->d[0] == 0u) goto L_020A84;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12B1u)); /* 0x020A6C addi.w #$12b1, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));              /* 0x020A70 move.w $4(a2), d2 */
    r->d[3] = 0u;                                                      /* 0x020A74 moveq #$0, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u));             /* 0x020A76 move.w $10(a2), d4 */
    r->d[5] = 6u;                                                      /* 0x020A7A moveq #$6, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x020A7C or.w $c(a2), d5 */
    push_long(m, r, 0x00020A84u);                                      /* 0x020A80 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
L_020A84:
    push_word(m, r, 0x0001u);                                          /* 0x020A84 move.w #$1, -(a7) */
    push_long(m, r, 0x00020A8Cu);                                      /* 0x020A88 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020A8C:
    r->a[7] += 2u;                                                     /* 0x020A8C addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) goto L_020A66;                 /* 0x020A8E..0x020A92 tst.w $64(a2) ; bne.b $20a66 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020A66;            /* 0x020A94..0x020A9A btst.b #$0, $13a9(a5) ; bne.b $20a66 */
    r->a[4] += 2u;                                                     /* 0x020A9C addq.w #$2, a4 */
    goto L_020A66;                                                     /* 0x020A9E bra.b $20a66 */
L_020AA0:
    push_long(m, r, 0x00020AA4u);                                      /* 0x020AA0 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
