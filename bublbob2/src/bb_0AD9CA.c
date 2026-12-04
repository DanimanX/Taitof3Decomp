/* ROM 0x0AD9CA: boss impact-flash state: an inactive object (bit 7 of +2
 * clear) only tail-calls the shared 0x0431AE cleanup. An active one spawns
 * two sparkles through 0x0AFC24 at (x-0x20,y-0x28) and (x+0x20,y-0x28) with
 * value 0x136, gives each the parent's +0x12 timer minus one (and +0x2C =
 * 0 / 1), then sets +0x24 = 0x34 and +0x26 = 0x4000. */
#include "bb_auto.h"

/* 0x0AFC24 with its three word arguments pushed (x at SP+4, y at SP+6,
 * value at SP+8); returns 1 when it reported no free sparkle (carry set). */
static int sparkle(const f3mem_t *m, f3regs_t *r, uint16_t x, uint16_t y,
                   uint16_t value, uint32_t ret)
{
    push_word(m, r, value);
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, ret);
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return (r->sr & 1u) ? 1 : 0;
}

int Bb_0AD9CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int fail;

    if (!(rd8(m, a4 + 2u) & 0x80u)) {           /* 0x0AD9CA btst.b #7,$2(a4) ; bne */
        push_long(m, r, a4);                   /* 0x0AD9D2 pea (a4) */
        push_long(m, r, 0x000AD9DAu);          /* 0x0AD9D4 jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0AD9DA lea $4(a7),a7 */
        r->a[7] += 4u;                         /* 0x0AD9DE rts */
        return 0;
    }
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & 0xF7u)); /* 0x0AD9E0 bclr.b #3 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 6u) - 0x20u));   /* 0x0AD9E6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0Au) - 0x28u)); /* 0x0AD9EE */
    fail = sparkle(m, r, (uint16_t)r->d[1], (uint16_t)r->d[0], 0x0136u, 0x000ADA04u); /* 0x0AD9F6 */
    if (fail < 0)
        return -1;
    if (!fail) {                               /* 0x0ADA08 bcs */
        wr16(m, r->a[3] + 0x2Cu, 0u);          /* 0x0ADA0A clr.w $2C(a3) */
        wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) - 1u)); /* 0x0ADA0E */
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 6u) + 0x20u));   /* 0x0ADA18 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0Au) - 0x28u)); /* 0x0ADA20 */
    fail = sparkle(m, r, (uint16_t)r->d[1], (uint16_t)r->d[0], 0x0136u, 0x000ADA36u); /* 0x0ADA28 */
    if (fail < 0)
        return -1;
    if (!fail) {                               /* 0x0ADA3A bcs */
        wr16(m, r->a[3] + 0x2Cu, 1u);          /* 0x0ADA3C move.w #$1,$2C(a3) */
        wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) - 1u)); /* 0x0ADA42 */
    }
    wr16(m, a4 + 0x26u, 0x4000u);              /* 0x0ADA4C */
    wr8(m, a4 + 0x24u, 0x34u);                 /* 0x0ADA52 */
    r->a[7] += 4u;                             /* 0x0ADA58 rts */
    return 0;
}
