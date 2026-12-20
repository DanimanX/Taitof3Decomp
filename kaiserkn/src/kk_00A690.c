/* ROM 0x00A690: attract-mode banner loop; calls 0x00A770 (no-op on ROM 0x1FFFFE!=1), yields 1 frame at 0x000A86, then redraws "INSERT COIN" (D7!=0) or transitions to "GAME OVER" / credits display (D7==0). */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string at (SP) backwards as words (D6.w with char in low byte) to -(A0), returning past the even-aligned NUL. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];

    for (;;) {
        uint8_t ch = rd8(m, a1);                                   /* 0x0022B4 move.b (a1)+, d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C4 align return address */
    wr32(m, r->a[7], a1);
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x00A770: region-gated (ROM 0x1FFFFE == 1) helper; returns immediately on this ROM (0x0003). */
static int sKk_00A770(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 0x0001u) {                         /* 0x00A770..0x00A778 cmpi.w #$1, $1ffffe.l ; bne.b $a7ea */
        r->a[7] += 4u;                                             /* 0x00A7EA rts */
        return 0;
    }
    /* 0x00A77A..0x00A7E8 (no capture reaches it yet, not counted: ROM 0x1FFFFE is 0x0003) */
    return -1;
}

int Kk_00A690(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x0000A690u:
    case 0u:
        goto L_00A690;
    case 0x0000A69Cu:
        goto L_00A69C;
    case 0x0000A6D6u:
        /* 0x00A6D6..0x00A6DC (no capture reaches it yet) */
        r->a[7] += 2u;                                             /* 0x00A6D6 addq.l #$2, a7 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x00A6D8 dbra d7, $a6a6 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            goto L_00A6A6;
        }
        return -1;                                                 /* 0x00A6DC bra.b $a66e (outside routine) */
    default:
        return -1;
    }

L_00A690:
    push_long(m, r, 0x0000A694u);                                  /* 0x00A690 jsr $a770(pc) */
    if (sKk_00A770(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x00A694 move.w #$1, -(a7) */
    push_long(m, r, 0x0000A69Cu);                                  /* 0x00A698 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_00A69C:
    /* 0x00A69C..0x00A6D2 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x00A69C addq.l #$2, a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x00A69E dbra d7, $a672 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        /* 0x00A672..0x00A698 */
        r->d[6] = set_word(r->d[6], 0x8300u);                      /* 0x00A672 move.w #$8300, d6 */
        r->a[0] = 0x0061C538u;                                     /* 0x00A676 lea.l $61c538.l, a0 */
        push_long(m, r, 0x0000A680u);                              /* 0x00A67C jsr $22b2.w */
        sKk_0022B2(m, r);
        goto L_00A690;
    }

    r->d[7] = set_word(r->d[7], 0x001Du);                          /* 0x00A6A2 move.w #$1d, d7 */
L_00A6A6:
    if (rd32(m, r->a[5] - 0x1E8Cu) != 0u) {                        /* 0x00A6A6..0x00A6AA tst.l -$1e8c(a5) ; bne.b $a6de */
        /* 0x00A6DE..0x00A76E (no capture reaches it yet) */
        return -1;
    }
    r->d[6] = set_word(r->d[6], 0x8900u);                          /* 0x00A6AC move.w #$8900, d6 */
    r->a[0] = 0x0061C538u;                                         /* 0x00A6B0 lea.l $61c538.l, a0 */
    push_long(m, r, 0x0000A6BAu);                                  /* 0x00A6B6 jsr $22b2.w */
    sKk_0022B2(m, r);
    push_long(m, r, 0x0000A6CEu);                                  /* 0x00A6CA jsr $a770(pc) */
    if (sKk_00A770(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x00A6CE move.w #$1, -(a7) */
    push_long(m, r, 0x0000A6D6u);                                  /* 0x00A6D2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
