/* ROM 0x00A6CA: Game Over / Insert Coin blink task body segment (calls 0x00A770, yields via 0x000A86; on resume at 0x00A6D6 decrements D7 and draws "   GAME OVER   ", "  INSERT COIN  ", or "INSERT <n> COINS TO START" to tilemap VRAM). */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string after return address to -(A0) as words with attribute D6.w (high byte), then return to aligned address past NUL. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                    /* 0x0022B2 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t ch = rd8(m, a1++);                     /* 0x0022B4 move.b (a1)+, d6 */
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                      /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }
    a1 = (a1 + 1u) & ~1u;                              /* 0x0022BC..0x0022C0 exg.l d6,a1 ; addq.l #1,d6 ; bclr.b #0,d6 */
    wr32(m, r->a[7], a1);                              /* 0x0022C4 move.l d6, (a7) */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    r->a[7] += 4u;                                     /* 0x0022C8 rts */
}

/* ROM 0x00233C: divide D4 by D7.w and emit one decimal digit (or leading pad D5.b when quotient is 0) to -(A0). */
static void sKk_00233C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t q = (uint16_t)(d4 / d7w);                 /* 0x00233C divu.w d7, d4 */
    uint16_t rem = (uint16_t)(d4 % d7w);
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d6w = (uint16_t)r->d[6];

    d4 = ((uint32_t)rem << 16) | q;
    if (q == 0u) {                                     /* 0x00233E bne.b $2344 */
        d6w = (uint16_t)((d6w & 0xFF00u) | (d5w & 0x00FFu)); /* 0x002340 move.b d5, d6 */
    } else {
        d5w = 0x0030u;                                 /* 0x002344 move.w #$30, d5 */
        d6w = (uint16_t)((d6w & 0xFF00u) | (q & 0x00FFu));   /* 0x002348 move.b d4, d6 */
        d6w = (uint16_t)(d6w + d5w);                   /* 0x00234A add.w d5, d6 */
    }
    r->a[0] -= 2u;                                     /* 0x00234C move.w d6, -(a0) */
    wr16(m, r->a[0], d6w);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);       /* 0x00234E swap d4 ; 0x002350 ext.l d4 */
    r->d[4] = d4;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[7] += 4u;                                     /* 0x002352 rts */
}

/* ROM 0x002344: emit units digit (D4.b + 0x30) to -(A0). */
static void sKk_002344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint16_t d5w = 0x0030u;                            /* 0x002344 move.w #$30, d5 */
    uint16_t d6w = (uint16_t)r->d[6];

    d6w = (uint16_t)((d6w & 0xFF00u) | (d4 & 0x00FFu)); /* 0x002348 move.b d4, d6 */
    d6w = (uint16_t)(d6w + d5w);                       /* 0x00234A add.w d5, d6 */
    r->a[0] -= 2u;                                     /* 0x00234C move.w d6, -(a0) */
    wr16(m, r->a[0], d6w);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);       /* 0x00234E swap d4 ; 0x002350 ext.l d4 */
    r->d[4] = d4;
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[7] += 4u;                                     /* 0x002352 rts */
}

/* ROM 0x0022F8: print unsigned byte D0.b as 3-digit decimal with space padding to -(A0). */
static void sKk_0022F8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                    /* 0x0022F8 movem.l d4-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    r->d[4] = r->d[0] & 0x000000FFu;                   /* 0x0022FC..0x0022FE move.l d0, d4 ; andi.l #$ff, d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);              /* 0x002304 move.w #$20, d5 */

    r->d[7] = 0x00000064u;                             /* 0x00232C moveq #$64, d7 */
    push_long(m, r, 0x00002330u);                      /* 0x00232E bsr.b $233c */
    sKk_00233C(m, r);

    r->d[7] = 0x0000000Au;                             /* 0x002330 moveq #$a, d7 */
    push_long(m, r, 0x00002334u);                      /* 0x002332 bsr.b $233c */
    sKk_00233C(m, r);

    push_long(m, r, 0x00002336u);                      /* 0x002334 bsr.b $2344 */
    sKk_002344(m, r);

    r->d[4] = rd32(m, r->a[7] + 0u);                   /* 0x002336 movem.l (a7)+, d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                     /* 0x00233A rts */
}

/* ROM 0x00A770: test-mode/region-1 helper (returns immediately when ROM word 0x1FFFFE != 1). */
static int sKk_00A770(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 0x0001u) {             /* 0x00A770..0x00A778 cmpi.w #$1, $1ffffe.l ; bne.b $a7ea */
        r->a[7] += 4u;                                 /* 0x00A7EA rts */
        return 0;
    }
    /* 0x00A77A */
    return -1; /* not counted: impossible, the region word of this ROM is 3 */
}

int Kk_00A6CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;

    switch (r->pc) {
    case 0x00A6CAu:
        break;
    case 0x00A6D6u:
        goto L_00A6D6;
    case 0x00A6DEu:
        goto L_00A6DE;
    default:
        return -1;
    }

L_00A6CA:
    push_long(m, r, 0x0000A6CEu);                      /* 0x00A6CA jsr $a770(pc) */
    if (sKk_00A770(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                          /* 0x00A6CE move.w #$1, -(a7) */
    push_long(m, r, 0x0000A6D6u);                      /* 0x00A6D2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00A6D6:
    r->a[7] += 2u;                                     /* 0x00A6D6 addq.l #$2, a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);          /* 0x00A6D8 dbra d7, $a6a6 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        if (rd32(m, a5 - 0x1E8Cu) != 0u) {             /* 0x00A6A6..0x00A6AA tst.l -$1e8c(a5) ; bne.b $a6de */
            uint8_t d0b;
L_00A6DE:
            d0b = (uint8_t)((r->d[0] & 0xFFu) >> 4);   /* 0x00A6DE lsr.b #$4, d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d0b;   /* 0x00A6E0 move.b d0, d1 */
            r->d[1] = set_word(r->d[1], d0b);          /* 0x00A6E2 andi.w #$ff, d1 */
            r->d[7] = set_word(r->d[7], 0x001Du);      /* 0x00A6E6 move.w #$1d, d7 */
            r->d[6] = set_word(r->d[6], 0x8300u);      /* 0x00A6EA move.w #$8300, d6 */
            r->a[0] = 0x0061C536u;                     /* 0x00A6EE lea.l $61c536.l, a0 */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x00A6F4 move.w d1, d0 */
            push_long(m, r, 0x0000A6FAu);              /* 0x00A6F6 jsr $22f8.w */
            sKk_0022F8(m, r);
            r->a[0] = 0x0061C540u;                     /* 0x00A6FA lea.l $61c540.l, a0 */
            push_long(m, r, 0x0000A704u);              /* 0x00A700 jsr $22b2.w ("INSERT") */
            sKk_0022B2(m, r);
            r->a[0] = 0x0061C530u;                     /* 0x00A70C lea.l $61c530.l, a0 */
            push_long(m, r, 0x0000A716u);              /* 0x00A712 jsr $22b2.w (" COINS TO START") */
            sKk_0022B2(m, r);
            push_word(m, r, 0x0001u);                  /* 0x00A726 move.w #$1, -(a7) */
            push_long(m, r, 0x0000A72Eu);              /* 0x00A72A jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
        r->d[6] = set_word(r->d[6], 0x8900u);          /* 0x00A6AC move.w #$8900, d6 */
        r->a[0] = 0x0061C538u;                         /* 0x00A6B0 lea.l $61c538.l, a0 */
        push_long(m, r, 0x0000A6BAu);                  /* 0x00A6B6 jsr $22b2.w ("   GAME OVER   ") */
        sKk_0022B2(m, r);
        goto L_00A6CA;
    }

    r->d[7] = set_word(r->d[7], 0x001Du);              /* 0x00A6DC bra.b $a66e ; 0x00A66E move.w #$1d, d7 */
    r->d[6] = set_word(r->d[6], 0x8300u);              /* 0x00A672 move.w #$8300, d6 */
    r->a[0] = 0x0061C538u;                             /* 0x00A676 lea.l $61c538.l, a0 */
    push_long(m, r, 0x0000A680u);                      /* 0x00A67C jsr $22b2.w ("  INSERT COIN  ") */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000A694u);                      /* 0x00A690 jsr $a770(pc) */
    if (sKk_00A770(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                          /* 0x00A694 move.w #$1, -(a7) */
    push_long(m, r, 0x0000A69Cu);                      /* 0x00A698 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
