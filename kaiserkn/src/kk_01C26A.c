/* ROM 0x01C26A, 0x01C2DC, 0x01C2E0, 0x01C2E4, 0x01C2FC, 0x01C31A, 0x01C32E: moves 36, 37, 38, 39, 40, 41, 42 of the fighter
 * move table 0x01B8C6. */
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

int Kk_01C26A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C2DCu: goto L_01C2DC;
    case 0x01C2E0u: goto L_01C2E0;
    case 0x01C2E4u: goto L_01C2E4;
    case 0x01C2FCu: goto L_01C2FC;
    case 0x01C31Au: goto L_01C31A;
    case 0x01C32Eu: goto L_01C32E;
    default: goto L_01C26A;
    }
L_01C26A:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BFF2u; return 0; }      /* 0x01C26A..0x01C26C tst.b (a2) ; bpl.w $1bff2 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x520000) goto L_01C29E;        /* 0x01C270..0x01C278 cmpi.l #$520000, $8(a2) ; blt.b $1c29e */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_01C29E;             /* 0x01C27A..0x01C280 btst.b #$1, $3(a2) ; bne.b $1c29e */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x01C282 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01C29E;                        /* 0x01C286..0x01C28A btst.b #$0, d0 ; bne.b $1c29e */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01C28C move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01C290 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01C292 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x01C3B8u; return 0; }      /* 0x01C296..0x01C29A btst.b #$1, d0 ; bne.w $1c3b8 */
L_01C29E:
    if (play_sound(m, r, 0x6Au, 0x01C2ACu) < 0) return -1;             /* 0x01C29E..0x01C2AC jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01C2BEu) < 0) return -1;             /* 0x01C2B0..0x01C2BE jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01C2D2;                      /* 0x01C2C2..0x01C2C6 tst.l $34(a2) ; bne.b $1c2d2 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01C2C8..0x01C2CE move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01C2D2:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x01C2D2..0x01C2D8 move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01C2DC:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01C2DC jmp $5fa4.w */
L_01C2E0:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01C2E0 jmp $5fa4.w */
L_01C2E4:
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x01C2E4 move.w #$10, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0x1C342u);                                     /* 0x01C2EA move.l #$1c342, $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01C2F2..0x01C2F8 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01C2FC:
    push_word(m, r, 0x006Cu);                                          /* 0x01C2FC move.w #$6c, -(a7) */
    push_long(m, r, 0x01C304u);                                        /* 0x01C300 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x01C304 addq.l #$2, a7 */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x01C306 move.w #$11, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01C30C clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01C310..0x01C316 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01C31A:
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x01C31A move.w #$12, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01C320 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01C324..0x01C32A move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01C32E:
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x01C32E move.w #$13, $5a(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01C334 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01C338..0x01C33E move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
