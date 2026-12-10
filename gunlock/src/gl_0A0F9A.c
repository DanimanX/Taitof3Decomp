/* ROM 0x0A0F9A: Initialize and render either the composite or scaled background sprite. */
#include "gl_auto.h"

static uint32_t divide_word(uint32_t dividend, uint16_t divisor)
{
    int32_t signed_dividend = (int32_t)dividend;
    int32_t signed_divisor = (int16_t)divisor;
    if (signed_divisor == 0 || (signed_dividend == INT32_MIN && signed_divisor == -1))
        return dividend;
    int32_t quotient = signed_dividend / signed_divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return dividend;
    return ((uint32_t)(signed_dividend % signed_divisor) << 16) | (uint16_t)quotient;
}

/* ROM 0x02A0AA: Project coordinates using the first background plane. */
static void project(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x46FCu)); /* 0x02A0AA */
    r->d[0] = divide_word(r->d[0], r->d[2]);           /* 0x02A0AE */
    r->d[1] -= rd32(m, r->a[5] - 0x4700u);            /* 0x02A0B0 */
    r->d[1] = divide_word(r->d[1], r->d[2]);           /* 0x02A0B4 */
    r->a[7] += 4u;                                    /* 0x02A0B6 */
}

int Gl_0A0F9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    if (rd8(m, object + 0x43u) == 0u) {              /* 0x0A0F9A–0x0A0F9E */
        wr32(m, object + 0x14u, rd32(m, object + 12u)); /* 0x0A0FA2 */
        r->d[0] = rd32(m, object + 8u);               /* 0x0A0FA8 */
        r->d[1] = rd32(m, object + 0x14u);           /* 0x0A0FAC */
        push_long(m, r, 0x0A0FB6u);                  /* 0x0A0FB0 */
        project(m, r);
        wr16(m, object + 0x48u, r->d[0]);             /* 0x0A0FB6 */
        wr16(m, object + 0x4Au, r->d[1]);
        wr16(m, object + 0x46u, 0x1Au);              /* 0x0A0FBC */
        wr32(m, object + 4u, 0x0A0FCAu);             /* 0x0A0FC2 */
        r->d[0] = rd32(m, object + 0x14u);           /* 0x0A0FCA */
        r->d[0] -= rd32(m, globals - 0x2964u);       /* 0x0A0FCE */
        wr32(m, object + 12u, r->d[0]);              /* 0x0A0FD2 */
        r->a[3] = 0x0A0F36u;                         /* 0x0A0FD6 */
        r->d[7] = set_word(r->d[7], rd16(m, r->a[3])); /* 0x0A0FDA */
        r->a[3] += 2u;
        do {
            uint32_t record = r->a[3];
            r->d[3] = set_word(r->d[3], rd16(m, record)); /* 0x0A0FDC */
            r->d[0] = (int16_t)rd16(m, object + 0x48u); /* 0x0A0FDE */
            r->d[1] = (int16_t)rd16(m, object + 0x4Au);
            r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, record + 2u)); /* 0x0A0FE4 */
            r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, record + 4u)); /* 0x0A0FE6 */
            r->a[0] = rd32(m, record + 6u);          /* 0x0A0FE8 */
            r->a[1] = rd32(m, record + 10u);         /* 0x0A0FEA */
            r->a[3] += 14u;
            push_long(m, r, 0x0A0FEEu);              /* 0x0A0FEC */
            switch (r->a[1]) {
            case 0x02A154u:
                if (Gl_02A154(m, r) < 0)
                    return -1;
                break;
            case 0x02A194u:
                if (Gl_02A194(m, r) < 0)
                    return -1;
                break;
            default:
                return -1;
            }
            r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x0A0FEE */
        } while ((uint16_t)r->d[7] != 0xFFFFu);
        r->d[0] = rd32(m, object + 12u);             /* 0x0A0FF2 */
        r->d[1] = set_word(r->d[1], rd16(m, object + 0x11u)); /* 0x0A0FF6 */
        r->d[1] = set_word(r->d[1], r->d[1] + 0x100u); /* 0x0A0FFA */
        r->d[0] = divide_word(r->d[0], r->d[1]);      /* 0x0A0FFE */
        if ((int16_t)r->d[0] <= -520)                /* 0x0A1000–0x0A1004 */
            wr16(m, object, 0u);                     /* 0x0A100A */
        r->a[7] += 4u;                               /* 0x0A1008, 0x0A100C */
        return 0;
    }

    r->d[1] = set_word(r->d[1], rd16(m, object + 0x11u)); /* 0x0A100E */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);   /* 0x0A1012 */
    r->d[0] = 0x14000u;                              /* 0x0A1016 */
    r->d[0] = divide_word(r->d[0], r->d[1]);          /* 0x0A101C */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);       /* 0x0A101E */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x100u);   /* 0x0A1020 */
    if ((int16_t)r->d[0] < 0)                       /* 0x0A1024 */
        r->d[0] = 0u;                                /* 0x0A1026 */
    wr16(m, object + 0x44u, r->d[0]);                /* 0x0A1028 */
    wr32(m, object + 4u, 0x0A1034u);                 /* 0x0A102C */
    r->d[0] = rd32(m, object + 8u);                  /* 0x0A1034 */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[1] -= rd32(m, globals - 0x2964u);           /* 0x0A103A */
    r->d[3] = set_word(r->d[3], 0x58u);              /* 0x0A103E */
    r->d[4] = set_word(r->d[4], rd16(m, object + 0x44u)); /* 0x0A1042 */
    r->a[0] = 0x0C4AECu;                            /* 0x0A1046 */
    push_long(m, r, 0x0A1052u);                      /* 0x0A104C */
    if (Gl_029F96(m, r) < 0)
        return -1;
    if ((int16_t)r->d[1] <= -224)                   /* 0x0A1052–0x0A1056 */
        wr16(m, object, 0u);                         /* 0x0A105A */
    r->a[7] += 4u;                                   /* 0x0A1058, 0x0A105C */
    return 0;
}
