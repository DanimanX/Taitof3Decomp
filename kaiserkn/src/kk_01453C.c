/* ROM 0x01453C: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x01453C
 * (animation 0x3C/0x46, sound 0xAE/0x19), 0x0145AE, 0x0145B2, 0x0145B6 (animation 0x10), 0x0145E0 (animation 0x11),
 * 0x01460A (animation 0x12), 0x01461E (animation 0x13). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01453C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0145AEu: goto L_0145AE;
    case 0x0145B2u: goto L_0145B2;
    case 0x0145B6u: goto L_0145B6;
    case 0x0145E0u: goto L_0145E0;
    case 0x01460Au: goto L_01460A;
    case 0x01461Eu: goto L_01461E;
    default: goto L_01453C;
    }
L_01453C:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x014246u; return 0; }      /* 0x01453C..0x01453E tst.b (a2) ; bpl.w $14246 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_014570;        /* 0x014542..0x01454A cmpi.l #$4c0000, $8(a2) ; blt.b $14570 */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_014570;             /* 0x01454C..0x014552 btst.b #$1, $3(a2) ; bne.b $14570 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x014554 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_014570;                        /* 0x014558..0x01455C btst.b #$0, d0 ; bne.b $14570 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01455E move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x014562 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x014564 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x0146CAu; return 0; }      /* 0x014568..0x01456C btst.b #$1, d0 ; bne.w $146ca */
L_014570:
    if (play_sound(m, r, 0xAEu, 0x01457Eu) < 0) return -1;             /* 0x014570..0x01457E jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x19u, 0x014590u) < 0) return -1;             /* 0x014582..0x014590 jsr $7c16.l, sound 0x19 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_0145A4;                      /* 0x014594..0x014598 tst.l $34(a2) ; bne.b $145a4 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01459A..0x0145A0 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_0145A4:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x0145A4..0x0145AA move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_0145AE:
    r->pc = 0x005FA4u; return 0;                                       /* 0x0145AE jmp $5fa4.w */
L_0145B2:
    r->pc = 0x005FA4u; return 0;                                       /* 0x0145B2 jmp $5fa4.w */
L_0145B6:
    wr32(m, a2 + 0xB8u, 0x14632u);                                     /* 0x0145B6 move.l #$14632, $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x0145BE move.w #$c, $10(a2) */
    if (rd16(m, 0x1FFFFEu) == 0x0001u) goto L_0145D6;                  /* 0x0145C4..0x0145CC cmpi.w #$1, $1ffffe.l ; beq.b $145d6 */
    wr32(m, a2 + 0xB8u, 0x14638u);                                     /* 0x0145CE move.l #$14638, $b8(a2) */
L_0145D6:
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x0145D6..0x0145DC move.w #$10, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_0145E0:
    wr32(m, a2 + 0xB8u, 0x1463Eu);                                     /* 0x0145E0 move.l #$1463e, $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x0145E8 move.w #$c, $10(a2) */
    if (rd16(m, 0x1FFFFEu) == 0x0001u) goto L_014600;                  /* 0x0145EE..0x0145F6 cmpi.w #$1, $1ffffe.l ; beq.b $14600 */
    wr32(m, a2 + 0xB8u, 0x14644u);                                     /* 0x0145F8 move.l #$14644, $b8(a2) */
L_014600:
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x014600..0x014606 move.w #$11, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01460A:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01460A clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01460E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x014614..0x01461A move.w #$12, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01461E:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01461E clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x014622 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x014628..0x01462E move.w #$13, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
