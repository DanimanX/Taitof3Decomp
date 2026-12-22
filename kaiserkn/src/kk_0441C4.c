/* ROM 0x0441C4: move the shown value $4(a6) 5 steps toward the target $ec(a2) (capped at 0xC8), spawning a sound task once when the
 * target passes the cap. */
#include "kk_auto.h"

int Kk_0441C4(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], rd16(m, r->a[2] + 0xECu));              /* 0x0441C4 move.w $ec(a2),d6 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x4u));               /* 0x0441C8 move.w $4(a6),d1 */
    if ((uint16_t)r->d[6] <= 0x00C8u) goto L_0441F6;                    /* 0x0441CC cmpi.w #$c8,d6; 0x0441D0 bls $441f6 */
    r->d[6] = set_word(r->d[6], 0x00C8u);                               /* 0x0441D2 move.w #$c8,d6 */
    wr16(m, r->a[2] + 0xECu, (uint16_t)r->d[6]);                        /* 0x0441D6 move.w d6,$ec(a2) */
    if (rd8(m, r->a[6] + 0x10u) != 0u) goto L_0441F6;                   /* 0x0441DA tst.b $10(a6); 0x0441DE bne $441f6 */
    wr8(m, r->a[6] + 0x10u, 0xFFu);                                     /* 0x0441E0 st $10(a6) */
    push_long(m, r, rd32(m, 0x0004421Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u)); /* 0x0441E4 move.l $4421c(pc,d7.w*4),-(a7) */
    ;                                                                   /* 0x0441E8 nop */
    ;                                                                   /* 0x0441EA nop */
    push_word(m, r, 0x0003u);                                           /* 0x0441EC move.w #$3,-(a7) */
    push_long(m, r, 0x000441F4u); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x0441F0 jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x0441F4 addq.l #6,a7 */
L_0441F6:
    if ((uint16_t)r->d[1] == (uint16_t)r->d[6]) goto L_04421A;          /* 0x0441F6 cmp.w d6,d1; 0x0441F8 beq $4421a */
    if ((int16_t)r->d[1] < (int16_t)r->d[6]) goto L_04420E;             /* 0x0441FA blt $4420e */
    wr8(m, r->a[6] + 0x10u, 0u);                                        /* 0x0441FC sf $10(a6) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0005u)); /* 0x044200 subq.w #5,d1 */
    if ((int16_t)r->d[1] >= (int16_t)r->d[6]) goto L_044208;            /* 0x044202 cmp.w d6,d1; 0x044204 bge $44208 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);                     /* 0x044206 move.w d6,d1 */
L_044208:
    wr16(m, r->a[6] + 0x4u, (uint16_t)r->d[1]);                         /* 0x044208 move.w d1,$4(a6) */
    r->a[7] += 4u; return 0;                                            /* 0x04420C rts */
L_04420E:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0005u)); /* 0x04420E addq.w #5,d1 */
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[6]) goto L_044216;          /* 0x044210 cmp.w d6,d1; 0x044212 bls $44216 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);                     /* 0x044214 move.w d6,d1 */
L_044216:
    wr16(m, r->a[6] + 0x4u, (uint16_t)r->d[1]);                         /* 0x044216 move.w d1,$4(a6) */
L_04421A:
    r->a[7] += 4u; return 0;                                            /* 0x04421A rts */
}
