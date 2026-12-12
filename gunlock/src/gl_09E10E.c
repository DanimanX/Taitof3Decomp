/* ROM 0x09E10E: Initialize effect slots and emit the first particle or expire. */
#include "gl_auto.h"

/* ROM 0x03CDCE: Clear eight particle pointers. */
static void clear_slots(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4]+0x80;                           /* 0x03CDCE */
    r->d[0] = 0;                                      /* 0x03CDD4 */
    for (unsigned i = 0; i < 8; ++i) {               /* 0x03CDD2, 0x03CDDC */
        wr32(m, r->a[0], 0);                          /* 0x03CDD6 */
        r->a[0] += 32;                                /* 0x03CDD8 */
    }
    r->d[1] = 0xFFFF;
    r->a[7] += 4;                                     /* 0x03CDE0 */
}

/* ROM 0x03CDB8: Scroll all eight particles. */
static void scroll_slots(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4]+0x9C;                           /* 0x03CDB8 */
    r->d[0] = rd32(m, r->a[5]-0x294C);                /* 0x03CDBE */
    for (unsigned i = 0; i < 8; ++i) {               /* 0x03CDBC, 0x03CDC8 */
        wr32(m, r->a[0], rd32(m, r->a[0])+r->d[0]);   /* 0x03CDC2 */
        r->a[0] += 32;                                /* 0x03CDC4 */
    }
    r->d[1] = 0xFFFF;
    r->a[7] += 4;                                     /* 0x03CDCC */
}

/* ROM 0x009E4E: Signed sine lookup. */
static void sine_word(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9EF6;                                 /* 0x009E4E */
    r->d[0] = (int16_t)rd16(m, r->a[0]+2*(uint8_t)r->d[0]); /* 0x009E52..0x009E5A */
    r->a[7] += 4;                                     /* 0x009E5C */
}

/* ROM 0x009E5E: Signed cosine lookup. */
static void cosine_word(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9F76;                                 /* 0x009E5E */
    r->d[0] = (int16_t)rd16(m, r->a[0]+2*(uint8_t)r->d[0]); /* 0x009E62..0x009E6A */
    r->a[7] += 4;                                     /* 0x009E6C */
}

int Gl_09E10E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d, obj = r->a[4];
    push_long(m, r, 0x09E114);                         /* 0x09E10E */
    clear_slots(m, r);
    wr32(m, obj+16, rd32(m, obj+16)-0x100);            /* 0x09E114 */
    push_long(m, r, 0x09E122u);                        /* 0x09E11C */
    if (Gl_028C52(m, r) < 0) return -1;
    uint16_t timer = rd16(m, obj+64)-1;                /* 0x09E122 */
    wr16(m, obj+64, timer);
    if (!timer) {                                      /* 0x09E126 */
        push_long(m, r, 0x09E1F2);                     /* 0x09E1EC */
        if (Gl_03CDE2(m, r) < 0) return -1;
        if (d[0] == 0) {                               /* 0x09E1F2 */
            wr16(m, obj, 0);                           /* 0x09E24C */
        } else {
            push_long(m, r, 0x09E1FA);                 /* 0x09E1F4 */
            scroll_slots(m, r);
            wr32(m, obj+4, 0x09E204);                  /* 0x09E1FA */
        }
        r->a[7] += 4;                                  /* 0x09E24E, 0x09E202 */
        return 0;
    }
    push_long(m, r, 0x09E130);                         /* 0x09E12A */
    scroll_slots(m, r);
    unsigned shift = rd16(m, obj+2) & 31;              /* 0x09E130, 0x09E134 */
    uint32_t seed = rd32(m, r->a[5]-0x7F0A);           /* 0x09E138 */
    d[2] = (seed >> shift) | (seed << ((32-shift)&31)); /* 0x09E13C */
    d[0] = (d[0] & 0xFFFF0000u) | (uint8_t)d[2];      /* 0x09E13E */
    push_long(m, r, 0x09E146);                         /* 0x09E140 */
    sine_word(m, r);
    d[4] = d[0];                                      /* 0x09E146 */
    int16_t radius = rd16(m, obj+66);
    d[1] = ((int16_t)d[0]*radius) >> 6;               /* 0x09E148..0x09E14E */
    d[0] = (d[1] & 0xFFFFFF00u) | (uint8_t)d[2];      /* 0x09E150 */
    push_long(m, r, 0x09E158);                         /* 0x09E152 */
    cosine_word(m, r);
    d[3] = d[0];                                      /* 0x09E158 */
    d[0] = ((int16_t)d[0]*radius) >> 6;               /* 0x09E15A, 0x09E15E */
    d[0] += rd32(m, obj+8);                           /* 0x09E160 */
    d[1] += rd32(m, obj+12);                          /* 0x09E164 */
    d[2] = rd32(m, obj+16);                           /* 0x09E168 */
    d[3] = (int32_t)d[3] >> 6;                        /* 0x09E16C */
    d[4] = (int32_t)d[4] >> 6;                        /* 0x09E16E */
    d[5] = 0;                                         /* 0x09E170 */
    d[6] = 7;                                         /* 0x09E172 */
    push_long(m, r, 0x09E17Au);                        /* 0x09E174 */
    if (Gl_03CDFC(m, r) < 0) return -1;
    d[0] = rd32(m, r->a[5]-0x294C);                   /* 0x09E17A */
    wr32(m, obj+12, rd32(m, obj+12)+d[0]);            /* 0x09E17E */
    wr32(m, obj+4, 0x09E18C);                         /* 0x09E182 */
    r->a[7] += 4;                                     /* 0x09E18A */
    return 0;
}
