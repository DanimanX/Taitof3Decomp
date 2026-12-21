/* ROM 0x00AD40: draw the 1P continue prompt and the missing coin count, or show sprite 0x1375. */
#include "kk_auto.h"

/* ROM 0x0022B2: copy the inline string to the tilemap and skip it on return. */
static void inline_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t pc = rd32(m, r->a[7]);                              /* 0x0022B2 */
    uint8_t ch;
    while ((ch = rd8(m, pc++)) != 0u) {                         /* 0x0022B4, 0x0022B6 */
        r->a[0] -= 2u;                                          /* 0x0022B8, 0x0022BA */
        wr16(m, r->a[0], (r->d[6] & 0xFF00u) | ch);
    }
    r->d[6] &= 0xFFFFFF00u;                                     /* 0x0022B4 terminator */
    r->a[1] = (pc + 1u) & ~1u;                                  /* 0x0022BC..0x0022C0, 0x0022C6 */
    wr32(m, r->a[7], r->a[1]);                                  /* 0x0022C4 */
    r->a[7] += 4u;                                              /* 0x0022C8 */
}

/* ROM 0x00233C: suppress leading zeroes until the first nonzero digit.
 * ROM 0x002344: always print the units digit. */
static void coin_digit(const f3mem_t *m, f3regs_t *r, unsigned divisor)
{
    unsigned digit = r->d[4] / divisor;                          /* 0x00233C */
    if (digit || divisor == 1u)                                  /* 0x00233E, 0x002344 */
        r->d[5] = set_word(r->d[5], '0');
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | ((uint8_t)r->d[5] + digit); /* 0x002340..0x002342, 0x002348..0x00234A */
    r->a[0] -= 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                         /* 0x00234C */
    r->d[4] %= divisor;                                         /* 0x00234E..0x002350 */
    r->a[7] += 4u;                                              /* 0x002352 */
}

/* ROM 0x0022F8: print D0.b in a three-column decimal field. */
static void coin_count(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x00F0u);                                  /* 0x0022F8 */
    r->d[4] = (uint8_t)r->d[0];                                 /* 0x0022FC..0x0022FE */
    r->d[5] = set_word(r->d[5], ' ');                            /* 0x002304, 0x002308 */
    push_long(m, r, 0x002330u);                                 /* 0x00232C, 0x00232E */
    coin_digit(m, r, 100u);
    push_long(m, r, 0x002334u);                                 /* 0x002330, 0x002332 */
    coin_digit(m, r, 10u);
    push_long(m, r, 0x002336u);                                 /* 0x002334 */
    coin_digit(m, r, 1u);
    for (unsigned i = 4; i < 8; ++i, r->a[7] += 4u)              /* 0x002336 */
        r->d[i] = rd32(m, r->a[7]);
    r->a[7] += 4u;                                              /* 0x00233A */
}

int Kk_00AD40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t price, credits;
    if (rd16(m, a5 - 0x1E8Cu) != 0u)                            /* 0x00AD40, 0x00AD44 */
        goto clear_prompt;

    r->a[0] = 0x61CE4Eu;                                        /* 0x00AD48 */
    push_long(m, r, 0x00AD52u);                                 /* 0x00AD4E "TO CONTINUE" */
    inline_text(m, r);
    price = rd16(m, a5 - 0x1E4Cu);                              /* 0x00AD5E */
    if (!price)                                                 /* 0x00AD62, 0x00AD64 */
        price = rd16(m, a5 - 0x1E84u);                          /* 0x00AD7A */
    r->a[0] = 0x61CECAu;                                        /* 0x00AD7E */
    credits = rd16(m, a5 - 0x1E68u);                            /* 0x00AD84 */
    r->d[0] = set_word(r->d[0], price - credits);
    if ((int16_t)price <= (int16_t)credits)                     /* 0x00AD88 */
        goto clear_prompt;

    push_long(m, r, 0x00AD90u);                                 /* 0x00AD8C */
    coin_count(m, r);
    r->a[0] = 0x61CECEu;                                        /* 0x00AD90 */
    push_long(m, r, 0x00AD9Au);                                 /* 0x00AD96 "ADD " */
    inline_text(m, r);
    r->a[0] = 0x61CEC2u;                                        /* 0x00ADA0 */
    if ((uint16_t)r->d[0] == 1u)                                /* 0x00ADA6, 0x00ADAA */
        push_long(m, r, 0x00ADB0u);                             /* 0x00ADAC "COIN " */
    else
        push_long(m, r, 0x00ADBCu);                             /* 0x00ADB8 "COINS" */
    inline_text(m, r);
    r->a[7] += 4u;                                              /* 0x00ADB6, 0x00ADC2 */
    return 0;

clear_prompt:
    push_long(m, r, 0x00AE4Au);                                 /* 0x00AE46 */
    if (Kk_00AB0C(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x1375u);                       /* 0x00AE4A */
    r->d[4] = set_word(r->d[4], 0xFFu);                         /* 0x00AE4E */
    r->d[5] = set_word(r->d[5], 0x340u);                        /* 0x00AE52 */
    return Kk_003E3C(m, r);                                     /* 0x00AE56 */
}
