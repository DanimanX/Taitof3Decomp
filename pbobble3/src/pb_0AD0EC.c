/* ROM 0x0AD0EC: draw the launcher/pointer gear frame sprite rotated by A0+0x10. */
#include "pb_auto.h"

/* ROM 0x0AE092: fetch frame pointer A1 (for frame D3.w) and base ID D2.w for animation index D2.w. */
static int sub_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE092..0x0AE098 */
    uint16_t d2w = rd16(m, a1);                         /* 0x0AE09C */

    if (d2w == 0xFFFFu) {                               /* 0x0AE09E..0x0AE0A2 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u); /* 0x0AE0A4..0x0AE0AE */
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;                                           /* 0x0AE0B2 */
    r->a[1] = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4)); /* 0x0AE0B8 */
    r->a[7] += 4u;                                      /* 0x0AE0BC rts */
    return 0;
}

/* ROM 0x0AE008: push playfield-offset coords and sprite params to Pb_002A70, preserving D0-D3. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                     /* 0x0AE008 movem.l d0-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));    /* 0x0AE00C */
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));    /* 0x0AE012 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x0AE018 */
    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x0AE01A */
    push_word(m, r, d1);                                /* 0x0AE01C */
    push_word(m, r, d0);                                /* 0x0AE01E */
    push_word(m, r, 0u);                                /* 0x0AE020 */
    push_long(m, r, r->a[1]);                           /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                       /* 0x0AE026 */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                     /* 0x0AE02C lea $e(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFE2 / 0x0ADFF4: draw sprite via Pb_002A70 with D3.b set to flip flag (0 or 1). */
static int sub_0ADFE2_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 / 0x0ADFF4 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;           /* 0x0ADFE6 / 0x0ADFF8 */
    push_long(m, r, ret_addr);                          /* 0x0ADFE8 / 0x0ADFFC */
    if (sub_0AE008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA / 0x0ADFFE */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE / 0x0AE002 rts */
    return 0;
}

int Pb_0AD0EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d3b;
    uint16_t d0w, d3w;

    r->a[7] -= 20u;                                     /* 0x0AD0EC movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    d3b = rd8(m, a0 + 0x10u);                           /* 0x0AD0F0 */
    if ((int8_t)d3b >= 0) {                             /* 0x0AD0F4 bmi.b $ad120 */
        d3w = (uint16_t)(int16_t)(int8_t)d3b;           /* 0x0AD0F6 ext.w d3 */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[2] = set_word(r->d[2], 0x001Eu);           /* 0x0AD0F8 */
        push_long(m, r, 0x000AD102u);                   /* 0x0AD0FC jsr $ae092 */
        sub_0AE092(m, r);
        d0w = 0x0028u;                                  /* 0x0AD102 */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0AD106..0x0AD10E */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0AD110 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);           /* 0x0AD114 */
        push_long(m, r, 0x000AD11Eu);                   /* 0x0AD118 jsr $adfe2 */
        if (sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu) < 0)
            return -1;
    } else {
        d3b = (uint8_t)(-(int8_t)d3b);                  /* 0x0AD120 neg.b d3 */
        d3w = (uint16_t)(int16_t)(int8_t)d3b;           /* 0x0AD122 ext.w d3 */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[2] = set_word(r->d[2], 0x001Eu);           /* 0x0AD124 */
        push_long(m, r, 0x000AD12Eu);                   /* 0x0AD128 jsr $ae092 */
        sub_0AE092(m, r);
        d0w = 0x0028u;                                  /* 0x0AD12E */
        if (rd16(m, 0x0041F76Eu) == 1u)                 /* 0x0AD132..0x0AD13A */
            d0w = (uint16_t)(d0w + 0x0048u);            /* 0x0AD13C */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x0096u);           /* 0x0AD140 */
        push_long(m, r, 0x000AD14Au);                   /* 0x0AD144 jsr $adff4 */
        if (sub_0ADFE2_flip(m, r, 1u, 0x000ADFFEu) < 0)
            return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AD14A movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0AD14E rts */
    return 0;
}
