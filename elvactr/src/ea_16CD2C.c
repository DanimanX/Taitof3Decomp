/* ROM 0x16CD2C: (re)initialise one effect object at A4.  It installs the
 * A4+0x56/0x4E/0x60 words (1/0/1), the A4+0x90 coordinate 0xFFFFF112 (biased
 * by twice the signed A5-0x785E byte), the A4+0x68 script pointer 0x00010CBC,
 * ticks the A5-0x785E LCG through 0x1338 twice (the second inside 0x5C16,
 * which also mirrors the state's low word into A4+0xEE), then adds a second
 * 0x10CBC frame (plus 0x1931A in stage mode 5, only 0x10CBC in mode 4) and
 * sets A4+0x96 = 0x58. */
#include "ea_auto.h"

/* 0x001338: A5-0x785E = state*7 + 5, D0 = the new state with its halves
 * swapped. */
static void h_1338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x785Eu;
    uint32_t d0 = rd32(m, addr);

    d0 = d0 * 7u;                                  /* 0x00133C muls.l #$7,d0 */
    d0 += 5u;                                      /* 0x001344 addq.l #$5,d0 */
    wr32(m, addr, d0);                             /* 0x001346 */
    r->d[0] = (d0 << 16) | (d0 >> 16);             /* 0x00134A swap d0 */
    r->a[7] += 4u;                                 /* 0x00134C rts */
}

/* 0x005C16: tick the LCG once more and copy the low word of its state into
 * A4+0xEE. */
static void h_5C16(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    h_1338(m, r);                                  /* 0x005C16 jsr $1338.w */
    wr16(m, a4 + 0x00EEu, rd16(m, r->a[5] - 0x785Eu)); /* 0x005C1A */
    r->a[7] += 4u;                                 /* 0x005C20 rts */
}

static int ea_16cd2c_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0;

    wr16(m, a4 + 0x0056u, 1u);                     /* 0x16CD2C */
    wr16(m, a4 + 0x004Eu, 0u);                     /* 0x16CD32 */
    wr16(m, a4 + 0x0060u, 1u);                     /* 0x16CD38 */
    wr32(m, a4 + 0x0090u, 0xFFFFF112u);            /* 0x16CD3E */
    wr32(m, a4 + 0x0068u, 0x00010CBCu);            /* 0x16CD46 */

    push_long(m, r, 0x0016CD52u);                  /* 0x16CD4E jsr $1338.w */
    h_1338(m, r);

    /* 0x16CD52 move.b -$785E(a5),d0 ; 0x16CD56 ext.w d0 ;
     * 0x16CD58 add.w d0,d0 ; 0x16CD5A ext.l d0 */
    d0 = (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x785Eu);
    d0 = (uint16_t)(d0 << 1);
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;
    /* 0x16CD5C add.l d0,$90(a4) */
    wr32(m, a4 + 0x0090u, rd32(m, a4 + 0x0090u) + r->d[0]);

    push_long(m, r, 0x0016CD64u);                  /* 0x16CD60 jsr $5C16.w */
    h_5C16(m, r, a4);

    /* 0x16CD64 cmpi.w #$4,-$6104(a5) ; 0x16CD6A beq $16CD7C */
    if (rd16(m, a5 - 0x6104u) != 4u) {
        /* 0x16CD6C cmpi.w #$5,-$6104(a5) ; 0x16CD72 bne $16CD8A */
        if (rd16(m, a5 - 0x6104u) != 5u) {
            r->a[7] += 4u;                         /* 0x16CD8A rts */
            return 0;
        }
        /* 0x16CD74 addi.l #$1931A,$68(a4) */
        wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x0068u) + 0x0001931Au);
    }
    /* 0x16CD7C addi.l #$10CBC,$68(a4) ; 0x16CD84 move.w #$58,$96(a4) */
    wr32(m, a4 + 0x0068u, rd32(m, a4 + 0x0068u) + 0x00010CBCu);
    wr16(m, a4 + 0x0096u, 0x0058u);
    r->a[7] += 4u;                                 /* 0x16CD8A rts */
    return 0;
}

/* 0x16CD2C leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_16CD2C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_16cd2c_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
