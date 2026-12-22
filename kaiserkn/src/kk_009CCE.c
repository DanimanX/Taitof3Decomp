/* ROM 0x009CCE: palette viewer of the test menu: the text "RGB" and the mark of the selected part. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

int Kk_009CCE(const f3mem_t *m, f3regs_t *r)
{
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x009CCE move.w #$8300, d6 */
    r->a[0] = 0x61C20Au;                                             /* 0x009CD2 lea.l $61c20a.l, a0 */
    print_text(m, r, 0x009CDCu);                              /* DATA 0x009CDC-0x009CDF: inline text "RGB" read by 0x0022B2 */ /* 0x009CD8 jsr $22b2.w */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27FEu));         /* 0x009CE0 move.w $27fe(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x27FCu));         /* 0x009CE4 move.w $27fc(a5), d1 */
    if ((uint16_t)r->d[1] == (uint16_t)r->d[0]) goto L_009D06;       /* 0x009CE8 cmp.w d0, d1 ; 0x009CEA beq.b $9d06 */
    r->a[0] = 0x61C188u;                                             /* 0x009CEC lea.l $61c188.l, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009CF2 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x009CF4 neg.w d0 */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], 0u);      /* 0x009CF6 move.w #$0, (a0, d0.w) */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x009CFC add.w d1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)-(int32_t)r->d[1]);        /* 0x009CFE neg.w d1 */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1], 0x302Au); /* 0x009D00 move.w #$302a, (a0, d1.w) */
L_009D06:
    r->pc = rd32(m, r->a[7]);                                        /* 0x009D06 rts */
    r->a[7] += 4u;
    return 0;
}
