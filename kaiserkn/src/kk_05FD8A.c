/* ROM 0x05FD8A: unused fade of the text colors (nothing refers to it), task body; 0x05FDAE: one step more in every color until 0x0F0F */
#include "kk_auto.h"



int Kk_05FD8A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005FD8Au: goto L_05FD8A;
    case 0x0005FD9Au: goto L_05FD9A;
    case 0x0005FDA8u: goto L_05FDA8;
    case 0x0005FDAEu: goto L_05FDAE;
    case 0x0005FDDEu: goto L_05FDDE;
    default: return -1;
    }

L_05FD8A:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));     /* 0x05FD8A bset.b #$6, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));     /* 0x05FD90 bset.b #$5, $67c2(a5) */
    push_long(m, r, 0x0005FD9Au);                                      /* 0x05FD96 jsr $5fdae(pc) */
    goto L_05FDAE;
L_05FD9A:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u));    /* 0x05FD9A bclr.b #$5, $67c2(a5) */
    push_word(m, r, 0x0001u);                                          /* 0x05FDA0 move.w #$1, -(a7) */
    push_long(m, r, 0x0005FDA8u);                                      /* 0x05FDA4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05FDA8:
    r->a[7] += 2u;                                                     /* 0x05FDA8 addq.l #$2, a7 */
    push_long(m, r, 0x0005FDAEu);                                      /* 0x05FDAA jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_05FDAE:
    r->a[0] = 0x00626200u;                                             /* 0x05FDAE lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x05FDB4 adda.w -$7ef8(a5), a0 */
    r->a[0] += 0x80u;                                                  /* 0x05FDB8 adda.w #$80, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                              /* 0x05FDBC move.w #$80, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                     /* 0x05FDC0 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0F0Fu)); /* 0x05FDC2 andi.w #$f0f, d1 */
    if ((uint16_t)r->d[1] == 0x0F0Fu) goto L_05FDE4;                   /* 0x05FDC6..0x05FDCA cmpi.w #$f0f, d1 ; beq.w $5fde4 */
L_05FDCE:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + 0x0101u));          /* 0x05FDCE addi.w #$101, (a0)+ */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05FDD2 dbra d0, $5fdce */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05FDCE;
    push_word(m, r, 0x0004u);                                          /* 0x05FDD6 move.w #$4, -(a7) */
    push_long(m, r, 0x0005FDDEu);                                      /* 0x05FDDA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05FDDE:
    r->a[7] += 2u;                                                     /* 0x05FDDE addq.l #$2, a7 */
    goto L_05FDAE;                                                     /* 0x05FDE0 bra.w $5fdae */
L_05FDE4:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05FDE4 rts  */
    if (r->pc == 0x0005FD9Au) goto L_05FD9A;                       /* called from 0x05FD96 */
    return 0;
}
