/* ROM 0x0ACFF4: draw the player playfield frame sprite at (8, 157) with 1P/2P palette offset. */
#include "pb_auto.h"

/* ROM 0x0AE0BE: fetch first frame pointer A1 and base ID D2.w for animation index D2.w. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2w = rd16(m, a1);                         /* 0x0AE0C8 */

    if (d2w == 0xFFFFu) {                               /* 0x0AE0CA..0x0AE0CE */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u); /* 0x0AE0D0..0x0AE0DA */
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;                                           /* 0x0AE0DE */
    r->a[1] = rd32(m, a1);                              /* 0x0AE0E4 */
    r->a[7] += 4u;                                      /* 0x0AE0E6 rts */
    return 0;
}

/* ROM 0x0ADFE2: draw sprite via Pb_002A70 with playfield screen offsets and D3.b=0. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    push_long(m, r, r->d[3]);                           /* 0x0ADFE2 */
    r->d[3] &= 0xFFFFFF00u;                             /* 0x0ADFE6 */
    push_long(m, r, 0x000ADFEAu);                       /* 0x0ADFE8 */

    r->a[7] -= 16u;                                     /* 0x0AE008 */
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
    r->a[7] += 14u;                                     /* 0x0AE02C */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE030 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0AE034 */

    r->d[3] = rd32(m, r->a[7]);                         /* 0x0ADFEA */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0ADFEE */
    return 0;
}

int Pb_0ACFF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = 0x001Bu;                             /* 0x0ACFFC */

    r->d[0] = set_word(r->d[0], 0x0008u);               /* 0x0ACFF4 */
    r->d[1] = set_word(r->d[1], 0x009Du);               /* 0x0ACFF8 */
    if (rd16(m, 0x0041F76Eu) == 1u)                     /* 0x0AD000..0x0AD008 */
        d2w = 0x002Bu;                                  /* 0x0AD00A */
    r->d[2] = set_word(r->d[2], d2w);

    push_long(m, r, 0x000AD014u);                       /* 0x0AD00E jsr $ae0be */
    sub_0AE0BE(m, r);

    push_long(m, r, 0x000AD01Au);                       /* 0x0AD014 jsr $adfe2 */
    if (sub_0ADFE2(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                      /* 0x0AD01A rts */
    return 0;
}
