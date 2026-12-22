/* ROM 0x03C5DE: enqueue an object A2/A0 entry into the frame buffer at A5+0x42FC, priority-inserting from A5+0x42F4+0xC when bit 6 of A0+0x12 is set. */
#include "kk_auto.h"

int Kk_03C5DE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0002u);                               /* 0x03C5DE move.w #$2,d0 */
    if ((rd8(m, r->a[2] + 0x1u) & 0x40u) == 0u) goto L_03C5EE;          /* 0x03C5E2 btst #6,$1(a2); 0x03C5E8 beq $3c5ee */
    r->d[0] = set_word(r->d[0], 0x0001u);                               /* 0x03C5EA move.w #$1,d0 */
L_03C5EE:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x54u));              /* 0x03C5EE move.w $54(a2),d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] ^ (uint16_t)r->d[1])); /* 0x03C5F2 eor.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_03C652;                         /* 0x03C5F4 beq $3c652 */
    r->d[1] = rd32(m, r->a[0] + 0xCu);                                  /* 0x03C5F6 move.l $c(a0),d1 */
    if (r->d[1] == 0u) goto L_03C652;                                   /* 0x03C5FA beq $3c652 */
    r->d[1] = 0u;                                                       /* 0x03C5FC moveq #$0,d1 */
    r->a[1] = rd32(m, r->a[5] + 0x42FCu);                               /* 0x03C5FE movea.l $42fc(a5),a1 */
    push_long(m, r, r->a[1]);                                           /* 0x03C602 move.l a1,-(a7) */
    if ((rd8(m, r->a[0] + 0x12u) & 0x40u) == 0u) goto L_03C638;         /* 0x03C604 btst #14,$12(a0); 0x03C60A beq $3c638 */
    push_long(m, r, r->a[3]);                                           /* 0x03C60C move.l a3,-(a7) */
    r->a[3] = r->a[5] + 0x42F4u;                                        /* 0x03C60E lea $42f4(a5),a3 */
    r->d[1] = 0xFFFFFFFFu;                                              /* 0x03C612 moveq #$ff,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[2] + 0x62u))); /* 0x03C614 sub.w $62(a2),d1 */
L_03C618:
    r->a[3] = r->a[3] + 0xCu;                                           /* 0x03C618 lea $c(a3),a3 */
    if (r->a[1] == r->a[3]) goto L_03C636;                              /* 0x03C61C cmpa.l a3,a1; 0x03C61E beq $3c636 */
    if ((uint16_t)r->d[1] <= rd16(m, r->a[3] + 0x2u)) goto L_03C618;    /* 0x03C620 cmp.w $2(a3),d1; 0x03C624 bls $3c618 */
L_03C626:
    r->a[1] -= 4u; wr32(m, r->a[1] + 0xCu, rd32(m, r->a[1]));           /* 0x03C626 move.l -(a1),$c(a1) */
    r->a[1] -= 4u; wr32(m, r->a[1] + 0xCu, rd32(m, r->a[1]));           /* 0x03C62A move.l -(a1),$c(a1) */
    r->a[1] -= 4u; wr32(m, r->a[1] + 0xCu, rd32(m, r->a[1]));           /* 0x03C62E move.l -(a1),$c(a1) */
    if (r->a[1] != r->a[3]) goto L_03C626;                              /* 0x03C632 cmpa.l a3,a1; 0x03C634 bne $3c626 */
L_03C636:
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03C636 movea.l (a7)+,a3 */
L_03C638:
    wr16(m, r->a[1], (uint16_t)r->d[0]);                                /* 0x03C638 move.w d0,(a1) */
    wr16(m, r->a[1] + 0x2u, (uint16_t)r->d[1]);                         /* 0x03C63A move.w d1,$2(a1) */
    wr32(m, r->a[1] + 0x4u, r->a[2]);                                   /* 0x03C63E move.l a2,$4(a1) */
    wr32(m, r->a[1] + 0x8u, r->a[0]);                                   /* 0x03C642 move.l a0,$8(a1) */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03C646 movea.l (a7)+,a1 */
    r->a[1] = r->a[1] + 0xCu;                                           /* 0x03C648 lea $c(a1),a1 */
    wr32(m, r->a[5] + 0x42FCu, r->a[1]);                                /* 0x03C64C move.l a1,$42fc(a5) */
    wr8(m, r->a[1], 0xFFu);                                             /* 0x03C650 st (a1) */
L_03C652:
    r->a[7] += 4u; return 0;                                            /* 0x03C652 rts */
}
