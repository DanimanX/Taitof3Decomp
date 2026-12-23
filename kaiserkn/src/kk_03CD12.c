/* ROM 0x03CD12: also translated in this file (lines with its addresses) */
/* ROM 0x0211F6: enqueue scrolling score/effect popup entry into A5+0x3FEE table. */
#include "kk_auto.h"

int Kk_03CD12(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[7] >> 16) & 0x1Fu;                                  /* 0x03CD12 bfextu d7{11:5},d0 */
    if (r->d[0] != 0u) goto L_03CD44;                                   /* 0x03CD16 bne $3cd44 */
    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) == 0u) goto L_03CD22;          /* 0x03CD18 btst #7,$1(a3); 0x03CD1E beq $3cd22 */
    r->a[7] += 4u; return 0;                                            /* 0x03CD20 rts */
L_03CD22:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);         /* 0x03CD22 move.b $c(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x03CD26 andi.w #$1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CD2A swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x03CD2C move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x03CD2E andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03CD32 add.w d0,d0 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x40u) == 0u) goto L_03CD3E;          /* 0x03CD34 btst #6,$1(a2); 0x03CD3A beq $3cd3e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03CD3C addq.w #1,d0 */
L_03CD3E:
    return Kk_03D3EE(m, r);                                             /* 0x03CD3E jmp $3d3ee.l */
L_03CD44:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CD44 swap d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);         /* 0x03CD46 move.b $c(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x03CD4A andi.w #$1,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03CD4E swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x03CD50 add.w d0,d0 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x40u) == 0u) goto L_03CD5C;          /* 0x03CD52 btst #6,$1(a2); 0x03CD58 beq $3cd5c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x03CD5A addq.w #1,d0 */
L_03CD5C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x03CD5C addi.w #$10,d0 */
    return Kk_03D3EE(m, r);                                             /* 0x03CD60 jmp $3d3ee.l */
}
