/* ROM 0x0A4ABA: reveal eight packed score digits with a blinking cursor. */
#include "gl_auto.h"

/* ROM 0x0A4C3A: draw the underscore and advance the cursor. */
static int draw_cursor(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x5Fu; /* 0x0A4C3A */
    r->a[0] = rd32(m, r->a[1]);                 /* 0x0A4C3E */
    push_long(m, r, 0x0A4C46u);                 /* 0x0A4C40 */
    if (Gl_00252A(m, r) < 0) return -1;
    wr32(m, r->a[1], r->a[0]);                  /* 0x0A4C46 */
    r->a[7] += 4u;                              /* 0x0A4C48 */
    return 0;
}

int Gl_0A4ABA(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[1], r->a[0]);                  /* 0x0A4ABA */
    wr32(m, r->a[1] + 4u, r->a[0]);             /* 0x0A4ABC */
    r->d[1] = set_word(r->d[1], 0x4A00u);       /* 0x0A4AC0 */
    r->d[2] = set_word(r->d[2], r->d[1]);       /* 0x0A4AC4 */
    r->d[3] = set_word(r->d[3], r->d[1]);       /* 0x0A4AC6 */
    r->d[4] = rd32(m, r->a[2] + 4u);            /* 0x0A4AC8 */

    for (int first = 1; ; first = 0) {
        r->d[4] = (r->d[4] << 4) | (r->d[4] >> 28); /* 0x0A4ACC, 0x0A4B12 */
        r->d[0] = r->d[4] & 15u; /* 0x0A4ACE..0x0A4AD0, 0x0A4B14..0x0A4B16 */
        if (r->d[0]) {                          /* 0x0A4AD2, 0x0A4B18 */
            r->d[1] = set_word(r->d[1], 0x4600u); /* 0x0A4AD6, 0x0A4B1C */
            r->d[2] = set_word(r->d[2], r->d[1]); /* 0x0A4ADA, 0x0A4B20 */
        }
        r->d[1] = set_word(r->d[1], r->d[2]);   /* 0x0A4ADC, 0x0A4B22 */
        push_long(m, r, first ? 0x0A4AE2u : 0x0A4B28u); /* 0x0A4ADE, 0x0A4B24 */
        if (draw_cursor(m, r) < 0) return -1;
        push_long(m, r, first ? 0x0A4AE6u : 0x0A4B2Cu); /* 0x0A4AE2, 0x0A4B28 */
        if (Gl_0A4C70(m, r) < 0) return -1;
        push_long(m, r, first ? 0x0A4AECu : 0x0A4B32u); /* 0x0A4AE6, 0x0A4B2C */
        if (Gl_0A46B6(m, r) < 0) return -1;
        push_word(m, r, 1u);                     /* 0x0A4AEC, 0x0A4B32 */
        uint32_t resume = first ? 0x0A4AF6u : 0x0A4B3Cu;
        push_long(m, r, resume);                 /* 0x0A4AF0, 0x0A4B36 */
        if (Gl_0014F2(m, r) < 0) return -1;
        if (r->pc != resume) return 0;
        r->a[7] += 2u;                           /* 0x0A4AF6, 0x0A4B3C */
        if (first)
            r->d[7] = 6u;                        /* 0x0A4AF8 */
        else
            r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x0A4B3E */
        int last = (uint16_t)r->d[7] == 0xFFFFu;
        r->d[3] = set_word(r->d[3], r->d[2]);    /* 0x0A4AFA, 0x0A4B42 */
        r->d[1] = set_word(r->d[1], r->d[3]);    /* 0x0A4AFC, 0x0A4B44 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0x30u);
        /* 0x0A4AFE..0x0A4B00, 0x0A4B46..0x0A4B48 */
        r->a[0] = rd32(m, r->a[1] + 4u);         /* 0x0A4B04, 0x0A4B4C */
        push_long(m, r, last ? 0x0A4B56u : 0x0A4B0Eu); /* 0x0A4B08, 0x0A4B50 */
        if (Gl_00252A(m, r) < 0) return -1;
        wr32(m, r->a[1] + 4u, r->a[0]);          /* 0x0A4B0E, 0x0A4B56 */
        if (last) break;
    }
    r->a[7] += 4u;                               /* 0x0A4B5A */
    return 0;
}
