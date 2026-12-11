/* ROM 0x091B36: Emit projected sample records for the active object components. */
#include "gl_auto.h"

static uint32_t divide_word(uint32_t value, int16_t divisor)
{
    int64_t dividend = (int32_t)value;
    int64_t quotient = dividend / divisor;
    if (quotient < INT16_MIN || quotient > INT16_MAX)
        return value;
    return ((uint32_t)(uint16_t)(dividend % divisor) << 16) | (uint16_t)quotient;
}

/* ROM 0x029E7E: Project one point and queue its depth and draw records. */
static void emit_sample(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t count = rd16(m, a5 - 0x291Au);
    r->d[6] = set_word(r->d[6], count); /* 0x029E7E */
    if ((int16_t)count >= 0x7F)        /* 0x029E82..0x029E86 */
        goto rejected;

    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 8); /* 0x029E8A */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 0x100u)); /* 0x029E8C */
    int16_t divisor = (int16_t)r->d[2];
    if (divisor <= 0)                  /* 0x029E90..0x029E92 */
        goto rejected;

    r->d[0] -= rd32(m, a5 - 0x2968u);        /* 0x029E94 */
    r->d[0] = divide_word(r->d[0], divisor); /* 0x029E98 */
    r->d[1] = divide_word(r->d[1], divisor); /* 0x029E9A */
    ++count;
    r->d[6] = set_word(r->d[6], count);      /* 0x029E9C */
    wr16(m, a5 - 0x291Au, count);            /* 0x029E9E */

    uint32_t depth = rd32(m, a5 - 0x2918u);  /* 0x029EA2 */
    wr16(m, depth, count);                   /* 0x029EA6 */
    wr16(m, depth + 2u, (uint16_t)divisor);   /* 0x029EA8 */
    wr32(m, a5 - 0x2918u, depth + 4u);       /* 0x029EAA */

    uint32_t record = rd32(m, a5 - 0x2914u); /* 0x029EAE */
    wr16(m, record, 0u);                    /* 0x029EB2 */
    r->d[4] = 0u;                          /* 0x029EB4 */
    wr16(m, record + 2u, 0u);               /* 0x029EB6 */
    wr16(m, record + 4u, (uint16_t)r->d[3]); /* 0x029EB8 */
    wr16(m, record + 6u, (uint16_t)r->d[0]); /* 0x029EBA */
    wr16(m, record + 8u, (uint16_t)r->d[1]); /* 0x029EBC */
    wr16(m, record + 10u, (uint16_t)r->d[5]); /* 0x029EBE */
    wr32(m, record + 12u, r->a[0]);          /* 0x029EC0 */
    wr32(m, record + 16u, 0x03247Cu);       /* 0x029EC2 */
    r->a[1] = record + 20u;
    wr32(m, a5 - 0x2914u, r->a[1]);         /* 0x029EC8 */
    r->a[7] += 4u;                         /* 0x029ECC */
    return;

rejected:
    r->d[0] = set_word(r->d[0], 0x7FFu);    /* 0x029ECE */
    r->d[1] = set_word(r->d[1], 0x7FFu);    /* 0x029ED2 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);   /* 0x029ED6 */
    r->a[7] += 4u;                         /* 0x029EDA */
}

int Gl_091B36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->a[3] = object + 0x80u;                /* 0x091B36 */
    r->d[7] = set_word(r->d[7], 31u);        /* 0x091B3A */
    do {
        uint32_t component = r->a[3];
        if (rd16(m, component) != 0u) {       /* 0x091B3E..0x091B40 */
            r->a[0] = 0x0C44F8u;            /* 0x091B42 */
            r->d[0] = rd32(m, object + 8u);  /* 0x091B48 */
            r->d[1] = rd32(m, object + 0xCu);
            r->d[2] = rd32(m, object + 0x10u);
            r->d[0] += rd32(m, component + 4u); /* 0x091B4E */
            r->d[3] = set_word(r->d[3], 0x1Eu); /* 0x091B52 */
            r->d[5] = rd8(m, component + 2u);   /* 0x091B56..0x091B58 */
            push_long(m, r, 0x091B62u);         /* 0x091B5C */
            emit_sample(m, r);
        }
        r->a[3] += 8u;                         /* 0x091B62 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x091B64 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                             /* 0x091B68 */
    return 0;
}
