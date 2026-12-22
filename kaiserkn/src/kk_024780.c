/* ROM 0x024780: queue the sprite of object A2 for animation record A4 (tile +2, attributes +4) through 0x003E34; a projectile
 * (type 0x1D) at level > 3 with +1 set gets a second, trailing sprite from its position history (+0x24.., +0x44..). */
#include "kk_auto.h"

int Kk_024780(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));              /* 0x024780..0x024784 move.w $2(a4), d0 ; bmi.w $24802 */
    if ((int16_t)r->d[0] < 0) goto L_024802;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2] + 0x16u))); /* 0x024788 add.w $16(a2), d0 */
    wr16(m, r->a[2] + 0x18u, (uint16_t)r->d[0]);                       /* 0x02478C move.w d0, $18(a2) */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));              /* 0x024790 move.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x8u));              /* 0x024794 move.w $8(a2), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[2] + 0x4Cu))); /* 0x024798 add.w $4c(a2), d3 */
    r->d[4] = 0u;                                                      /* 0x02479C moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u));             /* 0x02479E move.w $10(a2), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x0247A2 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x0247A6 or.w $c(a2), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4u));              /* 0x0247AA move.w $4(a4), d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ (uint16_t)r->d[1])); /* 0x0247AE eor.w d1, d5 */
    push_long(m, r, 0x000247B4u);                                      /* 0x0247B0 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    if (rd16(m, r->a[2] + 0x14u) != 0x001Du) goto L_024802;            /* 0x0247B4..0x0247BA cmpi.w #$1d, $14(a2) ; bne.b $24802 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_024802;         /* 0x0247BC..0x0247C2 cmpi.w #$3, $58(a2) ; ble.b $24802 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_024802;                   /* 0x0247C4..0x0247C8 tst.b $1(a2) ; beq.b $24802 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x46u));             /* 0x0247CA move.w $46(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x26u));             /* 0x0247CE move.w $26(a2), d3 */
    if ((rd8(m, r->a[2] + 0x63u) & 0x1u) == 0u) goto L_0247E2;         /* 0x0247D2..0x0247D8 btst.b #$0, $63(a2) ; beq.b $247e2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4Au));             /* 0x0247DA move.w $4a(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x2Au));             /* 0x0247DE move.w $2a(a2), d3 */
L_0247E2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x18u));             /* 0x0247E2 move.w $18(a2), d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[2] + 0x4Cu))); /* 0x0247E6 add.w $4c(a2), d3 */
    r->d[4] = 0u;                                                      /* 0x0247EA moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[2] + 0x10u));             /* 0x0247EC move.w $10(a2), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x0247F0 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x0247F4 or.w $c(a2), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x4u));              /* 0x0247F8 move.w $4(a4), d1 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] ^ (uint16_t)r->d[1])); /* 0x0247FC eor.w d1, d5 */
    push_long(m, r, 0x00024802u);                                      /* 0x0247FE jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
L_024802:
    r->a[7] += 4u;                                                     /* 0x024802 rts  */
    return 0;
}
