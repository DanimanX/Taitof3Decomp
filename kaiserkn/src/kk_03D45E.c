/* ROM 0x03D45E: 8-slot sprite animation task; clears slots at A5+0x4488 to 0xFFFF, then loops yielding via 0x000A86 and updating/drawing active slots with Kk_003E34. */
#include "kk_auto.h"

int Kk_03D45E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003D45Eu: goto L_03D45E;
    case 0x0003D47Au: goto L_03D47A;
    default: return -1;
    }

L_03D45E:
    r->a[6] = r->a[5] + 0x4488u;                                        /* 0x03D45E lea $4488(a5),a6 */
    r->d[7] = 7u;                                                       /* 0x03D462 moveq #$7,d7 */
    r->d[4] = 0u;                                                       /* 0x03D464 moveq #$0,d4 */
    r->d[6] = 0xFFFFFFFFu;                                              /* 0x03D466 moveq #$ff,d6 */
L_03D468:
    wr16(m, r->a[6], (uint16_t)r->d[6]);                                /* 0x03D468 move.w d6,(a6) */
    r->a[6] = r->a[6] + 0x10u;                                          /* 0x03D46A lea $10(a6),a6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x03D46E dbra d7,$3d468 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_03D468;                    /* dbra taken */
L_03D472:
    push_word(m, r, 0x0001u);                                           /* 0x03D472 move.w #$1,-(a7) */
    push_long(m, r, 0x0003D47Au); r->pc = 0x00000A86u; return 0;        /* 0x03D476 jsr $a86.w */
L_03D47A:
    r->a[7] += 2u;                                                      /* 0x03D47A addq.l #2,a7 */
    r->d[7] = 7u;                                                       /* 0x03D47C moveq #$7,d7 */
    r->a[6] = r->a[5] + 0x4488u;                                        /* 0x03D47E lea $4488(a5),a6 */
L_03D482:
    r->d[4] = set_word(r->d[4], rd16(m, r->a[6]));                      /* 0x03D482 move.w (a6),d4 */
    if ((int16_t)(uint16_t)r->d[4] < 0) goto L_03D4C4;                  /* 0x03D484 bmi $3d4c4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + 0x0020u)); /* 0x03D486 addi.w #$20,d4 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x2u));               /* 0x03D48A move.w $2(a6),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[6] + 0x4u));               /* 0x03D48E move.w $4(a6),d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 0x6u));               /* 0x03D492 move.w $6(a6),d5 */
    r->a[0] = rd32(m, r->a[6] + 0x8u);                                  /* 0x03D496 movea.l $8(a6),a0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[0]); r->a[0] += 1u; /* 0x03D49A move.b (a0)+,d6 */
    r->d[0] = 0u;                                                       /* 0x03D49C moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); r->a[0] += 1u; /* 0x03D49E move.b (a0)+,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[6] + 0xCu))); /* 0x03D4A0 add.w $c(a6),d0 */
    wr8(m, r->a[6] + 0xEu, (uint8_t)(rd8(m, r->a[6] + 0xEu) + 0x01u));  /* 0x03D4A4 addq.b #1,$e(a6) */
    if ((uint8_t)r->d[6] >= rd8(m, r->a[6] + 0xEu)) goto L_03D4C0;      /* 0x03D4A8 cmp.b $e(a6),d6; 0x03D4AC bcc $3d4c0 */
    if ((int8_t)rd8(m, r->a[0]) < 0) goto L_03D4BC;                     /* 0x03D4AE tst.b (a0); 0x03D4B0 bmi $3d4bc */
    wr32(m, r->a[6] + 0x8u, r->a[0]);                                   /* 0x03D4B2 move.l a0,$8(a6) */
    wr8(m, r->a[6] + 0xEu, 0u);                                         /* 0x03D4B6 clr.b $e(a6) */
    goto L_03D4C0;                                                      /* 0x03D4BA bra $3d4c0 */
L_03D4BC:
    wr16(m, r->a[6], 0xFFFFu);                                          /* 0x03D4BC move.w #$ffff,(a6) */
L_03D4C0:
    push_long(m, r, 0x0003D4C4u); if (Kk_003E34(m, r) < 0) return -1;   /* 0x03D4C0 jsr $3e34.w */
L_03D4C4:
    r->a[6] = r->a[6] + 0x10u;                                          /* 0x03D4C4 lea $10(a6),a6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x03D4C8 dbra d7,$3d482 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_03D482;                    /* dbra taken */
    goto L_03D472;                                                      /* 0x03D4CC bra $3d472 */
}
