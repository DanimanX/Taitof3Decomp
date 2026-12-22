/* ROM 0x029BAE: title/logo screen: clear the layers, draw the map at 0x10D38E, fade it in and out with 0x029C6E */
#include "kk_auto.h"

/* ROM 0x001FC4/0x001FC6: fill D1 bytes (D1/2 words) at A0 with D0.w (0 for 0x001FC4). */
static void sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1, d1 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t cnt = (uint16_t)((uint16_t)d1 - 1u);                  /* 0x001FC8 subq.w #$1, d1 */

    for (;;) {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0, (a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1, $1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    r->d[1] = (d1 & 0xFFFF0000u) | cnt;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
}

/* ROM 0x0024D6: zero 0x1000 bytes at 0x610000 and fill 0x200 bytes at 0x62A000 with word 0x003F. */
static void sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    r->d[0] &= 0xFFFF0000u;                                        /* 0x001FC4 clr.w d0 */
    sKk_001FC6(m, r);

    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    sKk_001FC6(m, r);                                              /* 0x0024F8 jmp $1fc6.l */
}

int Kk_029BAE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00029BAEu: goto L_029BAE;
    case 0x00029BCEu: goto L_029BCE;
    case 0x00029BDCu: goto L_029BDC;
    case 0x00029BF4u: goto L_029BF4;
    case 0x00029C08u: goto L_029C08;
    case 0x00029C32u: goto L_029C32;
    case 0x00029C44u: goto L_029C44;
    case 0x00029C56u: goto L_029C56;
    case 0x00029C68u: goto L_029C68;
    default: goto L_029BAE;                                            /* the older captures start here without a PC */
    }

L_029BAE:
    r->d[0] = 0u;                                                      /* 0x029BAE moveq #$0, d0 */
    wr32(m, a5 - 0x7EE4u, r->d[0]);                                    /* 0x029BB0 move.l d0, -$7ee4(a5) */
    wr32(m, a5 - 0x7EE0u, r->d[0]);                                    /* 0x029BB4 move.l d0, -$7ee0(a5) */
    wr32(m, a5 - 0x7EECu, r->d[0]);                                    /* 0x029BB8 move.l d0, -$7eec(a5) */
    push_long(m, r, 0x00029BC0u);                                      /* 0x029BBC jsr $24d6.w */
    sKk_0024D6(m, r);
    push_long(m, r, 0x00029BC6u);                                      /* 0x029BC0 jsr $276a.l */
    if (Kk_00276A(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                          /* 0x029BC6 move.w #$2, -(a7) */
    push_long(m, r, 0x00029BCEu);                                      /* 0x029BCA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029BCE:
    r->a[7] += 2u;                                                     /* 0x029BCE addq.l #$2, a7 */
    push_long(m, r, 0x00029BD4u);                                      /* 0x029BD0 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x029BD4 move.w #$1, -(a7) */
    push_long(m, r, 0x00029BDCu);                                      /* 0x029BD8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029BDC:
    r->a[7] += 2u;                                                     /* 0x029BDC addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                          /* 0x029BDE link.w a6, #$ff80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;
    r->d[0] = 0x0E00000Fu;                                             /* 0x029BE2 move.l #$e00000f, d0 */
    push_long(m, r, 0x00029BECu);                                      /* 0x029BE8 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x029BEC move.w #$1, -(a7) */
    push_long(m, r, 0x00029BF4u);                                      /* 0x029BF0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029BF4:
    r->a[7] += 2u;                                                     /* 0x029BF4 addq.l #$2, a7 */
    r->d[0] = 0x0E00000Fu;                                             /* 0x029BF6 move.l #$e00000f, d0 */
    push_long(m, r, 0x00029C00u);                                      /* 0x029BFC jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x029C00 move.w #$1, -(a7) */
    push_long(m, r, 0x00029C08u);                                      /* 0x029C04 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029C08:
    r->a[7] += 2u;                                                     /* 0x029C08 addq.l #$2, a7 */
    push_word(m, r, 0xC4E0u);                                          /* 0x029C0A move.w #$c4e0, -(a7) */
    push_long(m, r, 0x00610638u);                                      /* 0x029C0E pea.l $610638.l */
    push_long(m, r, 0x0010D38Eu);                                      /* 0x029C14 pea.l $10d38e.l */
    push_long(m, r, 0x00029C1Eu);                                      /* 0x029C1A jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) return -1;
    r->a[7] += 0xAu;                                                   /* 0x029C1E adda.l #$a, a7 */
    r->d[7] = 0u;                                                      /* 0x029C24 moveq #$0, d7 */
L_029C26:
    push_long(m, r, 0x00029C2Au);                                      /* 0x029C26 jsr $29c6e(pc) */
    if (Kk_029C6E(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x029C2A move.w #$1, -(a7) */
    push_long(m, r, 0x00029C32u);                                      /* 0x029C2E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029C32:
    r->a[7] += 2u;                                                     /* 0x029C32 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0004u)); /* 0x029C34 addq.w #$4, d7 */
    if ((uint16_t)r->d[7] <= 0x0100u) goto L_029C26;                   /* 0x029C36..0x029C3A cmpi.w #$100, d7 ; bls.b $29c26 */
    push_word(m, r, 0x001Eu);                                          /* 0x029C3C move.w #$1e, -(a7) */
    push_long(m, r, 0x00029C44u);                                      /* 0x029C40 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029C44:
    r->a[7] += 2u;                                                     /* 0x029C44 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], 0x0100u);                              /* 0x029C46 move.w #$100, d7 */
L_029C4A:
    push_long(m, r, 0x00029C4Eu);                                      /* 0x029C4A jsr $29c6e(pc) */
    if (Kk_029C6E(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x029C4E move.w #$1, -(a7) */
    push_long(m, r, 0x00029C56u);                                      /* 0x029C52 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029C56:
    r->a[7] += 2u;                                                     /* 0x029C56 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0002u)); /* 0x029C58..0x029C5A subq.w #$2, d7 ; bpl.b $29c4a */
    if ((int16_t)r->d[7] >= 0) goto L_029C4A;
    push_long(m, r, 0x00029C60u);                                      /* 0x029C5C jsr $24d6.w */
    sKk_0024D6(m, r);
    push_word(m, r, 0x0001u);                                          /* 0x029C60 move.w #$1, -(a7) */
    push_long(m, r, 0x00029C68u);                                      /* 0x029C64 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_029C68:
    r->a[7] += 2u;                                                     /* 0x029C68 addq.l #$2, a7 */
    r->a[7] = r->a[6];                                                 /* 0x029C6A unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                     /* 0x029C6C rts  */
    return 0;
}
