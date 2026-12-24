/* ROM 0x00B2F4: task segment; end-of-round/bonus tilemap spinner using Kk_00B3D4/Kk_00B3D2/Kk_00B402 and sound 0x096D0A. */
#include "kk_auto.h"

static int sKk_00B2F4_sfx(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_pc)
{
    push_word(m, r, id);
    push_long(m, r, ret_pc);
    if (Kk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

int Kk_00B2F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d6w, d7w, d5w;

    switch (r->pc) {
    case 0x00B2F4u:
        goto L_00B2F4;
    case 0x00B346u:
        goto L_00B346;
    case 0x00B368u:
        goto L_00B368;
    case 0x00B376u:
        goto L_00B376;
    case 0x00B390u:
        goto L_00B390;
    case 0x00B3CCu:
        goto L_00B3CC;
    case 0x00B39Eu:
        goto L_00B39E;
    case 0x00B3B2u:
        goto L_00B3B2;
    case 0x00B3CAu:
        goto L_00B3CA;
    default:
        return -1;
    }

L_00B2F4:
    r->a[7] -= 20u;                                                /* 0x00B2F4 movem.l d4-d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    wr32(m, r->a[7] + 16u, r->a[4]);
    r->a[4] = 0x006101C4u;                                         /* 0x00B2F8 lea.l $6101c4.l,a4 */
    if ((int16_t)rd16(m, r->a[3] + 0x60u) < 0) {                   /* 0x00B2FE..0x00B302 tst.w $60(a3) ; bpl.b $b30a */
        r->d[4] = 0u;                                              /* 0x00B304 moveq #$0,d4 */
        r->d[5] = 0x10u;                                           /* 0x00B306 moveq #$10,d5 ; 0x00B308 bra.b $b30e */
    } else {
        r->d[4] = 0x10u;                                           /* 0x00B30A moveq #$10,d4 */
        r->d[5] = 0x04u;                                           /* 0x00B30C moveq #$4,d5 */
    }
    r->a[0] = 0x0000B27Cu + (uint32_t)((int32_t)(int16_t)r->d[4] * 2); /* 0x00B30E lea.l $b27c(pc,d4.w*2),a0 */
    d0w = rd16(m, r->a[3] + 0xEAu);                                /* 0x00B314 move.w $ea(a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[6] = 0xFFFFFFFFu;                                         /* 0x00B318 moveq #$ff,d6 */
    d6w = 0xFFFFu;
    do {
        d6w = (uint16_t)(d6w + 1u);                                /* 0x00B31A addq.w #$1,d6 */
    } while (d0w > rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d6w * 2))); /* 0x00B31C..0x00B320 cmp.w (a0,d6.w*2),d0 ; bhi.b $b31a */
    r->d[6] = set_word(r->d[6], d6w);
    if (sKk_00B2F4_sfx(m, r, 0x01E8u, 0x0000B32Cu) < 0) return -1;                    /* 0x00B322..0x00B32C move.w #$1e8,-(a7) ; jsr $96d0a.l ; addq.l #2,a7 */
    r->d[7] = 0x18u;                                               /* 0x00B32E moveq #$18,d7 */

L_00B330:
    d5w = (uint16_t)r->d[5];
    d0w = (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[7]);       /* 0x00B330..0x00B334 moveq #0,d0 ; move.w d6,d0 ; add.w d7,d0 */
    {
        uint32_t q = (uint32_t)d0w / (uint32_t)d5w;                /* 0x00B336 divu.w d5,d0 */
        uint32_t rem = (uint32_t)d0w % (uint32_t)d5w;
        r->d[0] = (q << 16) | rem;                                 /* 0x00B338 swap d0 */
    }
    push_long(m, r, 0x0000B33Eu);                                  /* 0x00B33A jsr $b3d4(pc) */
    if (Kk_00B3D4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 2u);                                           /* 0x00B33E move.w #$2,-(a7) */
    push_long(m, r, 0x0000B346u);                                  /* 0x00B342 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B346:
    /* 0x00B346..0x00B364 */
    r->a[7] += 2u;                                                 /* 0x00B346 addq.l #$2,a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x00B348 dbra d7,$b330 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_00B330;
    }
    wr16(m, a5 + 0x3144u, (uint16_t)r->d[4]);                      /* 0x00B34C move.w d4,$3144(a5) */
    wr16(m, a5 + 0x3144u, (uint16_t)(rd16(m, a5 + 0x3144u) + (uint16_t)r->d[6])); /* 0x00B350 add.w d6,$3144(a5) */
    if (sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B35Eu) < 0) return -1;                    /* 0x00B354..0x00B35E */
    push_word(m, r, 0x14u);                                        /* 0x00B360 move.w #$14,-(a7) */
    push_long(m, r, 0x0000B368u);                                  /* 0x00B364 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B368:
    /* 0x00B368..0x00B372 */
    r->a[7] += 2u;                                                 /* 0x00B368 addq.l #$2,a7 */
    push_long(m, r, 0x0000B36Eu);                                  /* 0x00B36A jsr $b402(pc) */
    if (Kk_00B402(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00B36E move.w #$a,-(a7) */
    push_long(m, r, 0x0000B376u);                                  /* 0x00B372 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B376:
    /* 0x00B376..0x00B38C */
    r->a[7] += 2u;                                                 /* 0x00B376 addq.l #$2,a7 */
    if (sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B382u) < 0) return -1;                    /* 0x00B378..0x00B382 */
    push_long(m, r, 0x0000B388u);                                  /* 0x00B384 jsr $b3d2(pc) */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x14u);                                        /* 0x00B388 move.w #$14,-(a7) */
    push_long(m, r, 0x0000B390u);                                  /* 0x00B38C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B390:
    /* 0x00B390..0x00B39A */
    r->a[7] += 2u;                                                 /* 0x00B390 addq.l #$2,a7 */
    push_long(m, r, 0x0000B396u);                                  /* 0x00B392 jsr $b402(pc) */
    if (Kk_00B402(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0Au);                                        /* 0x00B396 move.w #$a,-(a7) */
    push_long(m, r, 0x0000B39Eu);                                  /* 0x00B39A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B39E:
    r->a[7] += 2u;                                                 /* 0x00B39E addq.l #$2,a7 */
    if (sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B3AAu) < 0) return -1;                    /* 0x00B3A0..0x00B3AA */
    push_long(m, r, 0x0000B3B0u);                                  /* 0x00B3AC jsr $b3d2(pc) ; 0x00B3B0 bra.b $b3cc */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    goto L_00B3CC;

L_00B3B2:   /* another ending, that nothing in the ROM jumps to (it lies behind the bra.b at 0x00B3B0) */
    if (sKk_00B2F4_sfx(m, r, 0x01E9u, 0x0000B3BCu) < 0) return -1;                    /* 0x00B3B2 move.w #$1e9,-(a7) ; 0x00B3B6 jsr $96d0a.l ; 0x00B3BC addq.l #$2,a7 */
    push_long(m, r, 0x0000B3C2u);                                  /* 0x00B3BE jsr $b3d2(pc) */
    if (Kk_00B3D2(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x50u);                                        /* 0x00B3C2 move.w #$50,-(a7) */
    push_long(m, r, 0x0000B3CAu);                                  /* 0x00B3C6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00B3CA:
    r->a[7] += 2u;                                                 /* 0x00B3CA addq.l #$2,a7 */
L_00B3CC:
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x00B3CC movem.l (a7)+,d4-d7/a4 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->pc = rd32(m, r->a[7]);                                      /* 0x00B3D0 rts */
    r->a[7] += 4u;
    return 0;
}
