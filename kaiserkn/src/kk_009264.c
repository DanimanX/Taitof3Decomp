/* ROM 0x009264: service-menu task. Draws a boxed menu and runs it: up/down move the highlight, a button calls
 * the item. A0 = bottom right corner in the text layer, A1 = menu: words width and last item, title string,
 * then per item a string and a long: 0 = leave (only with button bit 4), handler address, or a value
 * drawer (0x01000000 | address) that also redraws the menu when chosen. */
#include "kk_auto.h"

/* ROM 0x009400: move one row up and draw its two side tiles. */
static void next_row(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[1] -= 0x80u;                                           /* 0x009400..0x009404 */
    r->a[0] = r->a[1] - 2u;
    wr16(m, r->a[0], 0x851Cu);                                  /* 0x009406 */
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[4], 0x851Du); /* 0x00940A */
    r->a[7] += 4u;                                              /* 0x009410 */
}

/* A horizontal border: right corner, D2.w + 1 tiles, left corner. */
static void border(const f3mem_t *m, f3regs_t *r, uint16_t right, uint16_t middle, uint16_t left)
{
    uint16_t n = (uint16_t)r->d[2];

    r->a[0] -= 2u; wr16(m, r->a[0], right);
    do {
        r->a[0] -= 2u; wr16(m, r->a[0], middle);
    } while (n-- != 0u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] -= 2u; wr16(m, r->a[0], left);
}

/* Undo the frame: unlk a6 and the saved D2-D7/A0-A2. */
static void unwind(const f3mem_t *m, f3regs_t *r)
{
    unsigned i;

    for (i = 2; i <= 7u; i++, r->a[7] += 4u) r->d[i] = rd32(m, r->a[7]);
    for (i = 0; i <= 2u; i++, r->a[7] += 4u) r->a[i] = rd32(m, r->a[7]);
}

static int wait_frame(const f3mem_t *m, f3regs_t *r, uint32_t resume)
{
    push_word(m, r, 1u);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_009264(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p;
    uint16_t n;
    int i;

    switch (r->pc) {
    case 0x009264u: break;
    case 0x009284u: goto L_9284;
    case 0x009288u: goto L_9288;
    case 0x0092ECu: goto L_92EC;
    case 0x009334u: goto L_9334;
    case 0x00938Cu: goto L_938C;
    default: return -1;
    }

    p = 0x0061C380u;                                            /* 0x009264..0x009266 */
    push_long(m, r, r->a[0]);
    r->d[1] = set_word(r->d[1], 0x83FFu);                       /* 0x009270 */
    for (n = 0; n < 0x640u; n++, p += 2u)                       /* 0x00926C, 0x009274..0x009276 */
        wr16(m, p, rd16(m, p) & 0x83FFu);
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[7] += 4u;                                              /* 0x00927A: A0 is unchanged */
    return wait_frame(m, r, 0x009284u);                         /* 0x00927C..0x009280 */

L_9284:
    r->a[7] += 2u;                                              /* 0x009284 */
    r->d[0] = 0u;                                               /* 0x009286: item 0 */
L_9288:
    push_word(m, r, (uint16_t)r->d[0]);                         /* 0x009288 */
    push_long(m, r, 0x00928Eu);                                 /* 0x00928A */
    if (Kk_00942A(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));              /* 0x00928E */
    r->a[7] += 2u;
    for (i = 2; i >= 0; i--) push_long(m, r, r->a[i]);          /* 0x009290 */
    for (i = 7; i >= 2; i--) push_long(m, r, r->d[i]);
    push_long(m, r, r->a[6]);                                   /* 0x009294 */
    r->a[6] = r->a[7];
    r->a[2] = r->a[1] + 4u;                                     /* 0x009298 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1]);     /* 0x00929A: width, last item */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 2u);
    r->d[4] = set_word(r->d[4], (uint16_t)(0u - ((uint16_t)r->d[2] + 3u) * 2u)); /* 0x00929E..0x0092A4 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);             /* 0x0092A6 */
    r->d[6] = set_word(r->d[6], 0x8300u);                       /* 0x0092A8 */
    r->a[1] = r->a[0];                                          /* 0x0092AC */
    border(m, r, 0x8518u, 0x851Eu, 0x8519u);                    /* 0x0092AE..0x0092BC */
    push_long(m, r, 0x0092C4u);                                 /* 0x0092C0: title */
    if (Kk_0093E4(m, r) < 0)
        return -1;
    next_row(m, r, 0x0092C8u);                                  /* 0x0092C4 */

L_92C8:
    push_long(m, r, r->a[2]);                                   /* 0x0092C8 */
    push_long(m, r, r->a[1]);
    r->d[5] = 0u;                                               /* 0x0092CC */
L_92CE:
    push_long(m, r, 0x0092D2u);                                 /* 0x0092CE: item text */
    if (Kk_0093E4(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[2]);                                 /* 0x0092D2 */
    r->a[2] += 4u;
    if (r->d[0] >= 0x01000000u) {                               /* 0x0092D4..0x0092DA */
        push_long(m, r, r->a[2]);                               /* 0x0092DC */
        push_long(m, r, r->a[1]);
        for (i = 7; i >= 2; i--) push_long(m, r, r->d[i]);
        r->d[0] &= 0x00FFFFFFu;                                 /* 0x0092E0 */
        r->a[1] = r->d[0];                                      /* 0x0092E6..0x0092E8: Z = this item is selected */
        push_long(m, r, 0x0092ECu);                             /* 0x0092EA */
        r->pc = r->a[1];
        return 0;
L_92EC:
        for (i = 2; i <= 7; i++, r->a[7] += 4u) r->d[i] = rd32(m, r->a[7]); /* 0x0092EC */
        r->a[1] = rd32(m, r->a[7]);
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
    r->a[0] = r->a[1] - 0x80u;                                  /* 0x0092F0 */
    r->d[5] = set_word(r->d[5], r->d[5] + 1u);                  /* 0x0092F4 */
    if ((uint16_t)r->d[5] <= (uint16_t)r->d[3])                 /* 0x0092F6..0x0092F8 */
        goto L_92CE;
    border(m, r, 0x851Au, 0x851Fu, 0x851Bu);                    /* 0x0092FA..0x009308 */

    r->a[1] = rd32(m, r->a[7]);                                 /* 0x00930C: highlight row D7 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[7] * -0x80);    /* 0x009310..0x009312 */
    r->a[1] += r->d[0] - 0x80u - 2u;                            /* 0x009316..0x00931A */
    r->a[1] -= 2u; wr16(m, r->a[1], 0x873Eu);                   /* 0x00931C */
    r->d[0] = set_word(r->d[0], r->d[2] - 1u);                  /* 0x009320..0x009322 */
    do {
        r->a[1] -= 2u;                                          /* 0x009324 */
        wr16(m, r->a[1], rd16(m, r->a[1]) + 0x200u);
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);              /* 0x009328 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);

L_932C:
    return wait_frame(m, r, 0x009334u);                         /* 0x00932C..0x009330 */
L_9334:
    r->a[7] += 2u;                                              /* 0x009334 */
    push_long(m, r, 0x00933Au);                                 /* 0x009336: D0 = new or repeated inputs, active low */
    if (Kk_0093AC(m, r) < 0)
        return -1;
    if (!(r->d[0] & 1u)) {                                      /* 0x00933A..0x00933E: up */
        n = (uint16_t)r->d[7];
        r->d[7] = set_word(r->d[7], n - 1u);                    /* 0x0093A2..0x0093A4 */
        if (n == 0u)
            r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);     /* 0x0093A6..0x0093A8 */
        goto L_939A;
    }
    if (!(r->d[0] & 2u)) {                                      /* 0x009340..0x009344: down */
        r->d[7] = set_word(r->d[7], r->d[7] + 1u);              /* 0x009392 */
        if ((uint16_t)r->d[7] > (uint16_t)r->d[3])              /* 0x009394..0x009396 */
            r->d[7] = set_word(r->d[7], 0u);                    /* 0x009398 */
L_939A:
        r->a[1] = rd32(m, r->a[7]);                             /* 0x00939A */
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        goto L_92C8;                                            /* 0x00939E */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (~r->d[0] & 0x3Cu);     /* 0x009346..0x009348 */
    if ((uint8_t)r->d[0] == 0u)                                 /* 0x00934C */
        goto L_932C;

    r->a[0] = rd32(m, r->a[7] + 4u);                            /* 0x00934E: find the chosen item */
    r->d[0] = (r->d[0] << 16) | (uint16_t)r->d[7];              /* 0x009352..0x009354 */
    do {
        while (rd8(m, r->a[0]++) != 0u)                         /* 0x009356..0x009358 */
            ;
        r->a[0] = (r->a[0] + 1u) & 0xFFFFFFFEu;                 /* 0x00935A..0x009362 */
        r->a[1] = rd32(m, r->a[0]);                             /* 0x009364 */
        r->a[0] += 4u;
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);              /* 0x009366 */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->d[1] = r->a[1];                                          /* 0x00936A */
    if (r->d[1] == 0u) {                                        /* 0x00936C */
        if (!(r->d[0] & 0x100000u))                             /* 0x00936E..0x009372 */
            goto L_932C;
        r->a[7] = r->a[6];                                      /* 0x009374, 0x009424: leave the menu */
        r->a[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        unwind(m, r);                                           /* 0x009426 */
        r->pc = rd32(m, r->a[7]);
        return Kk_00942A(m, r);                                 /* clears the box and returns for us */
    }
    if (r->d[1] < 0x01000000u) {                                /* 0x009378..0x00937E */
        if (!(r->d[0] & 0x100000u))                             /* 0x009382..0x009386 */
            goto L_932C;
        push_word(m, r, (uint16_t)r->d[7]);                     /* 0x009388 */
        push_long(m, r, 0x00938Cu);                             /* 0x00938A */
        r->pc = r->a[1];
        return 0;
L_938C:
        r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));          /* 0x00938C..0x00938E */
        r->a[7] += 2u;
    }
    r->a[7] = r->a[6];                                          /* 0x009418: redraw all, same item */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);             /* 0x00941A */
    unwind(m, r);                                               /* 0x00941C */
    goto L_9288;                                                /* 0x009420 */
}
