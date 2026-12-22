/* ROM 0x050452: draw and move the 20 falling objects of A5+0x5FCE, a task body */
#include "kk_auto.h"

int Kk_050452(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00050452u: goto L_050452;
    case 0x00050474u: goto L_050474;
    default: goto L_050452;
    }

L_050452:
    r->a[6] = a5 + 0x5FCEu;                                            /* 0x050452 lea.l $5fce(a5), a6 */
    r->d[0] = set_word(r->d[0], 0x0063u);                              /* 0x050456 move.w #$63, d0 */
L_05045A:
    wr16(m, r->a[6], 0u);                                              /* 0x05045A clr.w (a6)+ */
    r->a[6] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05045C dbra d0, $5045a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05045A;
    r->a[6] = a5 + 0x5FCEu;                                            /* 0x050460 lea.l $5fce(a5), a6 */
    r->d[4] = 0u;                                                      /* 0x050464 moveq #$0, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)~((uint8_t)r->d[4]);  /* 0x050466 not.b d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                              /* 0x050468 move.w #$300, d5 */
L_05046C:
    push_word(m, r, 0x0001u);                                          /* 0x05046C move.w #$1, -(a7) */
    push_long(m, r, 0x00050474u);                                      /* 0x050470 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_050474:
    r->a[7] += 2u;                                                     /* 0x050474 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], 0x0013u);                              /* 0x050476 move.w #$13, d7 */
    r->a[4] = r->a[6];                                                 /* 0x05047A movea.l a6, a4 */
L_05047C:
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[4]);               /* 0x05047C..0x05047E move.b (a4), d6 ; beq.b $50484 */
    if ((uint8_t)r->d[6] == 0u) goto L_050484;
    wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) - 0x01u));               /* 0x050480..0x050482 subq.b #$1, (a4) ; bne.b $5048e */
    if (rd8(m, r->a[4]) != 0u) goto L_05048E;
L_050484:
    r->a[4] += 0xAu;                                                   /* 0x050484 lea.l $a(a4), a4 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x050488 dbra d7, $5047c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_05047C;
    goto L_05046C;                                                     /* 0x05048C bra.b $5046c */
L_05048E:
    wr8(m, r->a[4] + 0x1u, (uint8_t)(rd8(m, r->a[4] + 0x1u) - 0x01u)); /* 0x05048E..0x050492 subq.b #$1, $1(a4) ; bne.b $504b4 */
    if (rd8(m, r->a[4] + 0x1u) != 0u) goto L_0504B4;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));              /* 0x050494 move.w $2(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0004u)); /* 0x050498 addq.w #$4, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0004FD06u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x05049A..0x0504A0 move.w $f86a(a16, d0.w), d1 ; bpl.b $504aa */
    if ((int16_t)r->d[1] >= 0) goto L_0504AA;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x0504A2 add.w d1, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0004FD06u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x0504A4 move.w $f860(a16, d0.w), d1 */
L_0504AA:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));   /* 0x0504AA lsr.w #$8, d1 */
    wr8(m, r->a[4] + 0x1u, (uint8_t)r->d[1]);                          /* 0x0504AC move.b d1, $1(a4) */
    wr16(m, r->a[4] + 0x2u, (uint16_t)r->d[0]);                        /* 0x0504B0 move.w d0, $2(a4) */
L_0504B4:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x6u));              /* 0x0504B4 move.w $6(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x8u));              /* 0x0504B8 move.w $8(a4), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[4] + 0x4u))); /* 0x0504BC add.w $4(a4), d3 */
    wr16(m, r->a[4] + 0x8u, (uint16_t)r->d[3]);                        /* 0x0504C0 move.w d3, $8(a4) */
    wr16(m, r->a[4] + 0x4u, (uint16_t)(rd16(m, r->a[4] + 0x4u) - 0x0002u)); /* 0x0504C4 subq.w #$2, $4(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)((int16_t)r->d[3] >> 4));    /* 0x0504C8 asr.w #$4, d3 */
    if ((uint8_t)r->d[6] >= 0x14u) goto L_0504D8;                      /* 0x0504CA..0x0504CE cmpi.b #$14, d6 ; bcc.w $504d8 */
    if ((r->d[6] & 0x1u) == 0u) goto L_050484;                         /* 0x0504D2..0x0504D6 btst.b #$0, d6 ; beq.b $50484 */
L_0504D8:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x6172u))); /* 0x0504D8 sub.w $6172(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 + 0x6162u))); /* 0x0504DC sub.w $6162(a5), d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                    /* 0x0504E0 move.w d2, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x000Fu)); /* 0x0504E2 addi.w #$f, d1 */
    {                                                                  /* 0x0504E6..0x0504EA subi.w #$15f, d1 ; bcc.b $50484 */
        const uint16_t s = 0x015Fu, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d >= s) goto L_050484;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                    /* 0x0504EC move.w d3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0xFFFFu)); /* 0x0504EE addi.w #$ffff, d1 */
    {                                                                  /* 0x0504F2..0x0504F6 subi.w #$ff, d1 ; bcc.b $50484 */
        const uint16_t s = 0x00FFu, d = (uint16_t)r->d[1];
        r->d[1] = set_word(r->d[1], (uint16_t)(d - s));
        if (d >= s) goto L_050484;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x2u));              /* 0x0504F8 move.w $2(a4), d0 */
    r->d[0] = rd32(m, 0x0004FD06u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0504FC move.l $f808(a16, d0.w), d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050502 swap d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x050504 move.b d0, d5 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x050506 swap d0 */
    push_long(m, r, 0x0005050Cu);                                      /* 0x050508 jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) return -1;
    goto L_050484;                                                     /* 0x05050C bra.w $50484 */
}
