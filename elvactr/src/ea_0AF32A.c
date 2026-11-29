/* ROM 0x0AF32A: ladder/ledge behaviour tick for an object in A4. It first
 * rejects off-screen objects (0x0049F2), then snaps the object to the floor
 * under it (0x004466: probe 0x0BD9F2, copy the floor record's four words into
 * A4+0xC0..0xC6 and step A4+0x4A by +0x18000 up / -0x10000 down when the
 * floor is not level with the object), then picks the next state function at
 * A4+0x1C from the horizontal distance to the ledge (0x00443C / 0x004412 tile
 * probes) and re-arms the animation (A4+0x20 = A4+0x34, A4+0x44 = 0) before
 * the tail jmp 0x003FE4 -> jmp ([A4+0x18]).
 *
 * The recipe drives the "floor above the object" path, which is the one the
 * injected state reaches with a live tilemap (A5+0x984..0x99E point at the
 * stage-2 map the stage loader 0x0C9628 installs); every savestate has those
 * globals zeroed, so the recipe pokes them. */
#include "ea_auto.h"

/* 0x004456E-style helper: probe the ledge top under the object twice, keeping
 * the higher/lower results. 0x00456E pushes three words, calls 0x0BDB38 and
 * returns its shared word in D0 plus the two other words packed in A0. */
static void Sub_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    uint16_t d0 = rd16(m, a4 + 0x46u);               /* 0x00456E */
    uint16_t d1 = rd16(m, a4 + 0x4Au);               /* 0x004572 */
    uint16_t d2 = d1;                                /* 0x004576 */

    d1 = (uint16_t)(d1 - 0x28u);                     /* 0x004578 subi.w #$28 */
    d2 = (uint16_t)(d2 - 2u);                        /* 0x00457C subq.w #$2 */
    push_word(m, r, d2);                             /* 0x00457E */
    push_word(m, r, d1);                             /* 0x004580 */
    push_word(m, r, d0);                             /* 0x004582 */
    push_long(m, r, 0x000458Au);                     /* 0x004584 jsr $bdb38 */
    Ea_0BDB38(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);       /* 0x00458A move.w (a7)+,d0 */
    r->a[0] = rd32(m, r->a[7] + 2u);                 /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] = sp + 4u;                               /* 0x00458E rts */
}

/* 0x004590: the same probe through 0x0BDD0E (the lower ledge). */
static void Sub_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp = r->a[7];
    uint16_t d0 = rd16(m, a4 + 0x46u);               /* 0x004590 */
    uint16_t d1 = rd16(m, a4 + 0x4Au);               /* 0x004594 */
    uint16_t d2 = d1;                                /* 0x004598 */

    d1 = (uint16_t)(d1 - 0x28u);                     /* 0x00459A */
    d2 = (uint16_t)(d2 - 2u);                        /* 0x00459E */
    push_word(m, r, d2);                             /* 0x0045A0 */
    push_word(m, r, d1);                             /* 0x0045A2 */
    push_word(m, r, d0);                             /* 0x0045A4 */
    push_long(m, r, 0x00045ACu);                     /* 0x0045A6 jsr $bdd0e */
    Ea_0BDD0E(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);       /* 0x0045AC */
    r->a[0] = rd32(m, r->a[7] + 2u);                 /* 0x0045AE */
    r->a[7] = sp + 4u;                               /* 0x0045B0 rts */
}

/* 0x004466: snap the object to the floor. */
static void Sub_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t y = rd16(m, a4 + 0x4Au);
    uint32_t d0, a0;

    push_long(m, r, 0x00000000u);                    /* 0x004466..0x004472 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(y - 8u);
    push_long(m, r, 0x000447Cu);                     /* 0x004476 jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0xBEu, (uint16_t)d0);               /* 0x00447C */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 0u));           /* 0x004480 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 2u));           /* 0x004484 */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 4u));           /* 0x00448A */
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 6u));           /* 0x004490 */
    r->a[7] += 4u;                                    /* 0x004496..0x00449A (the pushed 0) */

    if ((uint16_t)d0 != y) {                         /* 0x004496 cmp / beq */
        if ((int16_t)(uint16_t)d0 < (int16_t)y) {     /* 0x00449C blt */
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        } else {
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
        }
    }

    push_long(m, r, d0);                             /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x00044B8u);                     /* 0x0044B4 bsr $456e */
    Sub_456E(m, r);
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0xC0u))  /* 0x0044B8 */
        wr16(m, a4 + 0xC0u, (uint16_t)d0);           /* 0x0044BE */

    push_long(m, r, 0x00044C6u);                     /* 0x0044C2 bsr $4590 */
    Sub_4590(m, r);
    d0 = r->d[0];
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0xC2u))  /* 0x0044C6 */
        wr16(m, a4 + 0xC2u, (uint16_t)d0);           /* 0x0044CC */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);       /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x0044D4 rts */
}

/* 0x0BD5B6 / 0x0BD620 (not in ea_auto.h yet): walk the tilemap column at the
 * (D0 = y-2, D1 = x) cell and return the row's platform word in D0 with the row
 * payload in A0; a miss returns 0x8000 / 0x7FFF with A0 = 0x0BD5AE. The map
 * base is A5+0x98C for 0xBD5B6 (scans while the row word is above D1) and
 * A5+0x990 for 0xBD620 (scans while it is below D1). D2 is preserved. */
static void Sub_BD5B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1], d2;
    uint32_t a0;

    d0 = (uint16_t)((uint16_t)(d0 - rd16(m, a5 + 0x09Au)) >> 1); /* 0x0BD5B8 asr.w #1 */
    d2 = (uint16_t)((uint16_t)(d1 - rd16(m, a5 + 0x098u)) >> 2); /* 0x0BD5C6 asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x09Eu) || d2 >= rd16(m, a5 + 0x09Cu)) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x8000u;          /* 0x0BD612 */
        r->a[0] = 0x000BD5AEu;
        return;
    }
    a0 = rd32(m, a5 + 0x098Cu);                               /* 0x0BD5D2 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - rd16(m, a0 + 2u * (uint32_t)d0)) - 2u;
    while ((int16_t)rd16(m, a0) > (int16_t)d1)                /* 0x0BD606 cmp/blt */
        a0 += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);          /* 0x0BD60A */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
}

static void Sub_BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1], d2;
    uint32_t a0;

    d0 = (uint16_t)((uint16_t)(d0 - rd16(m, a5 + 0x09Au)) >> 1); /* 0x0BD622 asr.w #1 */
    d2 = (uint16_t)((uint16_t)(d1 - rd16(m, a5 + 0x098u)) >> 2); /* 0x0BD630 asr.w #2 */
    if (d0 >= rd16(m, a5 + 0x09Eu) || d2 >= rd16(m, a5 + 0x09Cu)) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;          /* 0x0BD67C */
        r->a[0] = 0x000BD5AEu;
        return;
    }
    a0 = rd32(m, a5 + 0x0990u);                               /* 0x0BD63C */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - rd16(m, a0 + 2u * (uint32_t)d0)) - 2u;
    while ((int16_t)rd16(m, a0) < (int16_t)d1)                /* 0x0BD672 cmp/bgt */
        a0 += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);          /* 0x0BD674 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
}

/* 0x004412 / 0x00443C: tile probe against the object's own column; returns 1
 * when the probe reports a solid cell (the ROM branches on the flags its last
 * move.w leaves, so a non-zero return means "bail out"). */
static int Sub_4412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x004418..0x004422 exg */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    Sub_BD5B6(m, r);                                 /* 0x004424 jsr $bd5b6 */
    {
        uint16_t probe = (uint16_t)r->d[0];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;       /* movem.l (a7)+,d0-d2 restores */
        return (int16_t)d2 > (int16_t)probe ? 1 : 0;  /* 0x00442A cmp / 0x00442C ble */
    }
}

static int Sub_443C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x004442..0x00444C exg */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    Sub_BD620(m, r);                                 /* 0x00444E jsr $bd620 */
    {
        uint16_t probe = (uint16_t)r->d[0];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;
        return (int16_t)d2 < (int16_t)probe ? 1 : 0;  /* 0x004454 cmp / 0x004456 bge */
    }
}

int Ea_0AF32A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1, d2 = 0u;
    int bail;

    /* 0x0AF32A jsr $49f2 ; 0x0AF32E tst.w d0 ; 0x0AF330 bne $af452 */
    push_long(m, r, 0x000AF32Eu);
    Ea_0049F2(m, r);
    d0 = (uint16_t)r->d[0];
    if (d0 != 0u)
        goto exit;

    /* 0x0AF334 jsr $4466 ; 0x0AF338 cmp.w $4a(a4),d0 ; 0x0AF33C ble $af34a */
    push_long(m, r, 0x000AF338u);
    Sub_4466(m, r);
    d0 = (uint16_t)r->d[0];
    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x4Au)) {
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00002000u); /* 0x0AF33E */
        goto exit;
    }

    /* 0x0AF34A tst.w $cc(a4) ; 0x0AF34E bne $af452 */
    if (rd16(m, a4 + 0xCCu) != 0u)
        goto exit;

    /* 0x0AF352 jsr $471a ; 0x0AF356 sub.w $4a(a4),d1 ; 0x0AF35A bge ;
     * 0x0AF35C neg.w d1 ; 0x0AF35E cmpi.w #$10,d1 ; 0x0AF362 bgt $af452 */
    push_long(m, r, 0x000AF356u);
    Ea_00471A(m, r);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au));
    if ((int16_t)d1 < 0)
        d1 = (uint16_t)(0u - d1);
    if (d1 > 0x0010u)
        goto exit;

    /* 0x0AF366 clr.w d2 ; 0x0AF368 cmp.w $46(a4),d0 ; 0x0AF36C blt $af38a */
    d2 = 0u;
    if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x46u))
        goto ledge_left;

    /* 0x0AF36E bchg.b #$0,d2 ; 0x0AF372 jsr $443c ; 0x0AF376 bne $af452 */
    d2 = (uint16_t)(d2 ^ 1u);
    push_long(m, r, 0x000AF376u);
    bail = Sub_443C(m, r);
    d0 = (uint16_t)r->d[0];
    if (bail)
        goto exit;
    /* 0x0AF37A tst.w $c6(a4) ; 0x0AF37E bge $af3a0 ;
     * 0x0AF380 cmp.w $c2(a4),d0 ; 0x0AF384 bgt $af452 */
    if ((int16_t)rd16(m, a4 + 0xC6u) < 0 &&
        (int16_t)d0 > (int16_t)rd16(m, a4 + 0xC2u))
        goto exit;
    goto pick_state;

ledge_left:
    /* 0x0AF38A jsr $4412 ; 0x0AF38E bne $af452 ; 0x0AF392 tst.w $c4(a4) ;
     * 0x0AF396 bge $af3a0 ; 0x0AF398 cmp.w $c0(a4),d0 ; 0x0AF39C blt $af452 */
    push_long(m, r, 0x000AF38Eu);
    bail = Sub_4412(m, r);
    d0 = (uint16_t)r->d[0];
    if (bail)
        goto exit;
    if ((int16_t)rd16(m, a4 + 0xC4u) < 0 &&
        (int16_t)d0 < (int16_t)rd16(m, a4 + 0xC0u))
        goto exit;

pick_state:
    /* 0x0AF3A0 cmp.w $ac(a4),d2 ; 0x0AF3A4 beq $af3b2 ;
     * 0x0AF3A6 move.l #$af5cc,$1c(a4) */
    if (rd16(m, a4 + 0xACu) != d2) {
        wr32(m, a4 + 0x1Cu, 0x000AF5CCu);
        goto anim;
    }
    /* 0x0AF3B2 cmp.w $46(a4),d0 ; 0x0AF3B6 blt $af3c8 ;
     * 0x0AF3B8 cmp.w $c2(a4),d0 ; 0x0AF3BC ble $af3d8 ;
     * 0x0AF3BE move.l #$af590,$1c(a4) */
    if ((int16_t)d0 >= (int16_t)rd16(m, a4 + 0x46u)) {
        if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0xC2u)) {
            wr32(m, a4 + 0x1Cu, 0x000AF590u);
            goto anim;
        }
    } else {
        /* 0x0AF3C8 cmp.w $c0(a4),d0 ; 0x0AF3CC bge $af3d8 ;
         * 0x0AF3CE move.l #$af590,$1c(a4) */
        if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0xC0u)) {
            wr32(m, a4 + 0x1Cu, 0x000AF590u);
            goto anim;
        }
    }

    /* 0x0AF3D8 bfset $5e(a4){13:1} -> bit 2 of the word (offset 13 from the
     * MSB of the first byte), then the step animation */
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x0004u));
    wr16(m, a4 + 0xCCu, 0x0046u);                    /* 0x0AF3DE */
    wr32(m, a4 + 0x68u, 0xFFFE2000u);                /* 0x0AF3E4 */
    wr32(m, a4 + 0x64u, 0x0001C000u);                /* 0x0AF3EC */
    /* 0x0AF3F4 sub.w $46(a4),d0 ; 0x0AF3F8 move.w d0,d1 ;
     * 0x0AF3FA bge ; 0x0AF3FC neg.w d0 ; 0x0AF3FE neg.w d1 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x46u));
    d1 = d0;
    if ((int16_t)d0 < 0) {
        d0 = (uint16_t)(0u - d0);
        d1 = (uint16_t)(0u - d1);
    }
    /* 0x0AF400 cmpi.w #$30,d0 ; 0x0AF404 bgt $af424 ;
     * 0x0AF406 cmpi.w #$20,d0 ; 0x0AF40A bgt $af43e */
    if (d0 > 0x0030u) {
        wr32(m, a4 + 0x68u, 0u);                     /* 0x0AF424 */
        wr32(m, a4 + 0x64u, 0u);                     /* 0x0AF42C */
        wr32(m, a4 + 0x1Cu, 0x000AF5B4u);            /* 0x0AF434 */
        goto anim;
    }
    if (d0 > 0x0020u) {
        wr32(m, a4 + 0x1Cu, 0x000AF6E0u);            /* 0x0AF43E */
        goto anim;
    }
    /* 0x0AF40C andi.l #$ffff,d1 ; swap d1 ; asr.l #$6,d1 ; 0x0AF416 */
    d1 = (uint16_t)d1;                               /* andi.l #$ffff */
    d1 = (d1 << 16) | (d1 >> 16);                    /* swap d1 */
    d1 = (uint32_t)((int32_t)d1 >> 6);               /* asr.l #$6 */
    wr32(m, a4 + 0x64u, d1);
    wr32(m, a4 + 0x1Cu, 0x000AF6AAu);                /* 0x0AF41A */

anim:
    /* 0x0AF446 lea.l $34(a4),a0 ; 0x0AF44A move.l a0,$20(a4) ; 0x0AF44E clr.w $44(a4) */
    wr32(m, a4 + 0x20u, a4 + 0x34u);
    wr16(m, a4 + 0x44u, 0u);

exit:
    /* 0x0AF452 jmp $3fe4.w -> 0x003FE4 jmp ([$18,a4]) */
    if (rd32(m, a4 + 0x18u) == 0x00003FF0u) {
        Ea_003FF0(m, r);                             /* clr.l (a4) ; rts */
        return 0;
    }
    return -1;                                       /* a tail target we do not have */
}
