/* ROM 0x00A650: Attract/continue overlay task; clears D5 and 0x30C2(A5), prints "  INSERT COIN  " via 0x0022B2 to tilemap 0x61C538, calls 0x00A770, and yields via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0022B2: Print inline NUL-terminated string after JSR return address backwards to -(A0) with attribute high byte from D6. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint8_t ch;

    for (;;) {
        ch = rd8(m, a1++);                                         /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                                              /* 0x0022B6 beq.b $22bc */
            break;
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)(r->d[6] & 0xFFFFu));
    }
    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C6 align return PC to even */
    wr32(m, r->a[7], a1);
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x00A770: Coin/start indicator helper (returns immediately when region word 0x1FFFFE != 1). */
static int sKk_00A770(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00A770  cmpi.w #$1, $1ffffe.l */
    /* 0x00A778  bne.b $a7ea */
    if (rd16(m, 0x001FFFFEu) != 0x0001u) {
        r->a[7] += 4u;                                             /* 0x00A7EA rts */
        return 0;
    }
    /* 0x00A77A */
    return -1; /* not counted: impossible, the region word of this ROM is 3 */
}

int Kk_00A650(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00A660u) goto L_00A660;              /* the path of region 2 (ROM word 0x1FFFFE == 2) */
    /* 0x00A650  moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x00A652  sf.b $30c2(a5) */
    wr8(m, r->a[5] + 0x30C2u, 0x00u);
    /* 0x00A656  cmpi.w #$2, $1ffffe.l */
    /* 0x00A65E  bne.b $a672 */
    if (rd16(m, 0x001FFFFEu) == 0x0002u) {
L_00A660:
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[5] + 0x3158u) & 0xF0u);  /* 0x00A660 move.b $3158(a5), d0 ; 0x00A664 andi.b #$f0, d0 */
        if ((uint16_t)r->d[0] != 0x0010u) {             /* 0x00A668 cmpi.w #$10, d0 ; 0x00A66C bne.b $a6de */
            r->pc = 0x00A6DEu;
            return Kk_00A6CA(m, r);
        }
        r->d[7] = set_word(r->d[7], 0x001Du);           /* 0x00A66E move.w #$1d, d7 */
    }
    /* 0x00A672  move.w #$8300, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0x8300u;
    /* 0x00A676  lea.l $61c538.l, a0 */
    r->a[0] = 0x0061C538u;
    /* 0x00A67C  jsr $22b2.w */
    push_long(m, r, 0x0000A680u);
    sKk_0022B2(m, r);
    /* 0x00A690  jsr $a770(pc) */
    push_long(m, r, 0x0000A694u);
    if (sKk_00A770(m, r) != 0)
        return -1;
    /* 0x00A694  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x00A698  jsr $a86.w */
    push_long(m, r, 0x0000A69Cu);
    r->pc = 0x00000A86u;
    return 0;
}
