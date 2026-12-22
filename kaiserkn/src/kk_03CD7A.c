/* ROM 0x03CD7A: compute facing/side index (0..3) in D0.w from fighter A3/A6/A2 X positions and facing flags. */
#include "kk_auto.h"

int Kk_03CD7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t bz;

    if ((rd8(m, r->a[3] + 0x1u) & 0x80u) != 0u) goto L_03CD92;          /* 0x03CD7A btst #7,$1(a3); 0x03CD80 bne $3cd92 */
    if ((r->d[7] & 0x00000100u) != 0u) goto L_03CD98;                   /* 0x03CD82 btst #8,d7; 0x03CD86 bne $3cd98 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xCu);         /* 0x03CD88 move.b $c(a3),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ 0x0001u)); /* 0x03CD8C eori.w #$1,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CD90 rts */
L_03CD92:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x4u));               /* 0x03CD92 move.w $4(a6),d0 */
    goto L_03CD9C;                                                      /* 0x03CD96 bra $3cd9c */
L_03CD98:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x4u));               /* 0x03CD98 move.w $4(a3),d0 */
L_03CD9C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[2] + 0x4u))); /* 0x03CD9C sub.w $4(a2),d0 */
    bz = (uint16_t)r->d[0];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((int16_t)(uint16_t)r->d[0] < 0) ? 0xFFu : 0u); /* 0x03CDA0 smi d0 */
    if (bz != 0u) goto L_03CDAC;                         /* 0x03CDA2 bne $3cdac */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (((rd8(m, r->a[2] + 0xCu) & 0x01u) != 0u) ? 0xFFu : 0u); /* 0x03CDA4 btst #0,$c(a2); 0x03CDAA sne d0 */
L_03CDAC:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x03CDAC andi.w #$1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x03CDB0 addq.w #2,d0 */
    r->a[7] += 4u; return 0;                                            /* 0x03CDB2 rts */
}
