/* ROM 0x0A0C7A: Initialize and update the destructible sprite segments of a background object. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor);
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r);
static int sGl_03A606(const f3mem_t *m, f3regs_t *r);
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r);

/* ROM 0x02A0AA: Project coordinates using the first background plane. */
/* ROM 0x02A0B8: Project coordinates using the second background plane. */
static void project(const f3mem_t *m, f3regs_t *r, uint32_t plane)
{
    r->d[2] = set_word(r->d[2], rd16(m, plane + 4u)); /* 0x02A0AA, 0x02A0B8 */
    r->d[0] = divs_w(r->d[0], r->d[2]);                /* 0x02A0AE, 0x02A0BC */
    r->d[1] -= rd32(m, plane);                        /* 0x02A0B0, 0x02A0BE */
    r->d[1] = divs_w(r->d[1], r->d[2]);                /* 0x02A0B4, 0x02A0C2 */
    r->a[7] += 4u;                                    /* 0x02A0B6, 0x02A0C4 */
}

/* 0x009E5E (no capture reaches it yet, not counted): Look up a signed directional component. */
/* 0x009E4E (no capture reaches it yet, not counted): Look up the perpendicular component. */
static void direction_component(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    r->a[0] = table;                                  /* 0x009E5E, 0x009E4E */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);     /* 0x009E62, 0x009E52 */
    r->d[0] = set_word(r->d[0], rd16(m, table + 2u * (uint16_t)r->d[0])); /* 0x009E66, 0x009E56 */
    r->d[0] = (int16_t)r->d[0];                       /* 0x009E6A, 0x009E5A */
    r->a[7] += 4u;                                    /* 0x009E6C, 0x009E5C */
}

static int queue_segment(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    uint32_t object = r->a[4], record = r->a[3];
    r->d[0] = (int16_t)rd16(m, object + 0x48u);       /* 0x0A0D86, 0x0A0EF6 */
    r->d[1] = (int16_t)rd16(m, object + 0x4Au);
    r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, record)); /* 0x0A0D8C, 0x0A0EFC */
    r->d[1] = set_word(r->d[1], r->d[1] + rd16(m, record + 2u)); /* 0x0A0D8E, 0x0A0EFE */
    r->a[0] = rd32(m, record + 12u);                  /* 0x0A0D92, 0x0A0F02 */
    push_long(m, r, return_pc);                       /* 0x0A0D96, 0x0A0F06 */
    switch (rd32(m, object + 0x64u)) {
    case 0x02A154u: return Gl_02A154(m, r);
    case 0x02A254u: return Gl_02A254(m, r);
    default: return -1;
    }
}

static void effect_position(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], record = r->a[3];
    r->d[0] = rd32(m, object + 8u);                   /* 0x0A0D6A, 0x0A0E0A, 0x0A0E82, 0x0A0EBE */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[0] += rd32(m, record + 4u);                  /* 0x0A0D70, 0x0A0E10, 0x0A0E88, 0x0A0EC4 */
    r->d[1] += rd32(m, record + 8u);                  /* 0x0A0D74, 0x0A0E14, 0x0A0E8C, 0x0A0EC8 */
}

static int update_destroyed(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5], segment = r->a[6];
    int16_t marker = rd16(m, segment);               /* 0x0A0DE8 */
    r->d[0] = set_word(r->d[0], marker);
    wr16(m, segment, marker - 1u);                    /* 0x0A0DEA */
    if (marker == 0) {                               /* 0x0A0DEC–0x0A0DEE */
        effect_position(m, r);
        r->d[2] -= 0x100u;                           /* 0x0A0ECC */
        r->d[4] = rd32(m, object + 0x46u);            /* 0x0A0ED2 */
        r->d[4] = set_word(r->d[4], 0x40u);           /* 0x0A0ED6 */
        r->d[3] = 0x47u;                             /* 0x0A0EDA */
        push_long(m, r, 0x0A0EE2u);                   /* 0x0A0EDC */
        if (sGl_03A606(m, r) < 0)
            return -1;
        if (r->a[1] != 0u) {                         /* 0x0A0EE2 */
            wr32(m, r->a[1] + 0x18u, 0u);             /* 0x0A0EE4 */
            wr32(m, r->a[1] + 0x1Cu, rd32(m, globals - 0x294Cu)); /* 0x0A0EE8 */
            wr32(m, r->a[1] + 0x20u, 0u);             /* 0x0A0EEE */
        }
    } else if (marker <= -3) {                        /* 0x0A0DF2–0x0A0DF6 */
        wr16(m, segment, 0u);                         /* 0x0A0DFA */
        r->d[6] = 2u;                                /* 0x0A0DFC */
        r->d[5] = rd32(m, globals - 0x7F0Au);         /* 0x0A0DFE */
        r->d[0] = set_word(r->d[0], r->d[7]);         /* 0x0A0E02 */
        r->d[0] = set_word(r->d[0], r->d[0] & 31u);  /* 0x0A0E04 */
        unsigned rotation = r->d[0] & 31u;
        r->d[5] = (r->d[5] >> rotation) | (r->d[5] << ((32u - rotation) & 31u)); /* 0x0A0E08 */
        do {
            effect_position(m, r);
            r->d[2] -= 0x100u;                       /* 0x0A0E18 */
            r->d[4] = rd32(m, object + 0x46u);        /* 0x0A0E1E */
            r->d[4] = set_word(r->d[4], 0x40u);       /* 0x0A0E22 */
            r->d[3] = 0x4Eu;                         /* 0x0A0E26 */
            push_long(m, r, 0x0A0E2Eu);               /* 0x0A0E28 */
            if (sGl_03A606(m, r) < 0)
                return -1;
            if (r->a[1] == 0u)                       /* 0x0A0E2E */
                goto draw;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x0A0E32 */
            push_long(m, r, 0x0A0E3Au);              /* 0x0A0E34 */
            direction_component(m, r, 0x009F76u);
            r->d[0] = (int32_t)r->d[0] >> 3;         /* 0x0A0E3A */
            wr32(m, r->a[1] + 8u, rd32(m, r->a[1] + 8u) + r->d[0]); /* 0x0A0E3C */
            r->d[0] = (int32_t)r->d[0] >> 3;         /* 0x0A0E40 */
            wr32(m, r->a[1] + 0x18u, r->d[0]);       /* 0x0A0E42 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x0A0E46 */
            push_long(m, r, 0x0A0E4Eu);               /* 0x0A0E48 */
            direction_component(m, r, 0x009EF6u);
            r->d[0] = (int32_t)r->d[0] >> 3;          /* 0x0A0E4E */
            wr32(m, r->a[1] + 12u, rd32(m, r->a[1] + 12u) + r->d[0]); /* 0x0A0E50 */
            r->d[0] = (int32_t)r->d[0] >> 3;          /* 0x0A0E54 */
            r->d[0] += rd32(m, globals - 0x294Cu);   /* 0x0A0E56 */
            wr32(m, r->a[1] + 0x1Cu, r->d[0]);       /* 0x0A0E5A */
            wr32(m, r->a[1] + 0x20u, 0xFFFFFF80u);   /* 0x0A0E5E */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0x55u); /* 0x0A0E66 */
            r->d[6] = set_word(r->d[6], r->d[6] - 1u); /* 0x0A0E6A */
        } while ((uint16_t)r->d[6] != 0xFFFFu);
        r->d[5] = rd32(m, globals - 0x7F0Au);         /* 0x0A0E6E */
        r->d[0] = set_word(r->d[0], r->d[7]);         /* 0x0A0E72 */
        r->d[0] = set_word(r->d[0], r->d[0] & 31u);  /* 0x0A0E74 */
        r->d[5] = (r->d[5] << rotation) | (r->d[5] >> ((32u - rotation) & 31u)); /* 0x0A0E78 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5]; /* 0x0A0E7A */
        r->d[0] = set_word(r->d[0], r->d[0] & 0x20u); /* 0x0A0E7C */
        if ((uint16_t)r->d[0] == 0u) {               /* 0x0A0E80 */
            effect_position(m, r);
            r->d[4] = rd32(m, object + 0x46u);        /* 0x0A0E90 */
            r->d[4] = set_word(r->d[4], r->d[5]);    /* 0x0A0E94 */
            r->d[4] &= 0xFF0003u;                    /* 0x0A0E96 */
            r->d[3] = 0xFu;                          /* 0x0A0E9C */
            push_long(m, r, 0x0A0EA4u);              /* 0x0A0E9E */
            sub_03A3B8(m, r);
            if (r->a[1] != 0u) {                     /* 0x0A0EA4 */
                wr32(m, r->a[1] + 0x18u, 0u);         /* 0x0A0EA6 */
                wr32(m, r->a[1] + 0x1Cu, rd32(m, globals - 0x294Cu)); /* 0x0A0EAA */
                wr32(m, r->a[1] + 0x20u, 0u);         /* 0x0A0EB0 */
                wr32(m, r->a[1] + 0x28u, 0x0A0F10u); /* 0x0A0EB4 */
            }
        }
    }
draw:
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u)); /* 0x0A0EF2 */
    return queue_segment(m, r, 0x0A0F0Cu);
}

int Gl_0A0C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    wr32(m, object + 0x14u, rd32(m, object + 12u));     /* 0x0A0C7A */
    r->d[0] = 0u;                                     /* 0x0A0C80 */
    r->d[0] = rd8(m, object + 0x43u);                 /* 0x0A0C82 */
    uint32_t table = rd32(m, 0x0A0A28u + 4u * r->d[0]); /* 0x0A0C86 */
    wr32(m, object + 0x60u, table);
    int second_plane = r->d[0] >= 3u;                 /* 0x0A0C8E–0x0A0C92 */
    r->d[0] = rd32(m, object + 8u);                    /* 0x0A0C94, 0x0A0CB8 */
    r->d[1] = rd32(m, object + 0x14u);                /* 0x0A0C98, 0x0A0CBC */
    push_long(m, r, second_plane ? 0x0A0CC6u : 0x0A0CA2u); /* 0x0A0C9C, 0x0A0CC0 */
    project(m, r, globals - (second_plane ? 0x4500u : 0x4700u));
    wr16(m, object + 0x48u, r->d[0]);                 /* 0x0A0CA2, 0x0A0CC6 */
    wr16(m, object + 0x4Au, r->d[1]);
    wr32(m, object + 0x64u, second_plane ? 0x02A254u : 0x02A154u); /* 0x0A0CA8, 0x0A0CCC */
    wr16(m, object + 0x46u, second_plane ? 0x18u : 0x58u); /* 0x0A0CB0, 0x0A0CD4 */
    r->d[7] = set_word(r->d[7], rd16(m, table));       /* 0x0A0CDA */
    r->d[0] = 0x1006Fu;                               /* 0x0A0CE0 */
    r->d[1] = 0u;                                     /* 0x0A0CE6 */
    r->a[6] = object + 0xA0u;                          /* 0x0A0CE8 */
    do {
        wr32(m, r->a[6], r->d[0]);                    /* 0x0A0CEC */
        r->a[6] += 4u;
        wr32(m, r->a[6], r->d[1]);                    /* 0x0A0CEE */
        r->a[6] += 4u;
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);    /* 0x0A0CF0 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    wr32(m, object + 4u, 0x0A0CFCu);                  /* 0x0A0CF4 */
    r->d[0] = rd32(m, object + 0x14u);                /* 0x0A0CFC */
    r->d[0] -= rd32(m, globals - 0x2964u);            /* 0x0A0D00 */
    wr32(m, object + 12u, r->d[0]);                    /* 0x0A0D04 */
    r->a[3] = rd32(m, object + 0x60u);                /* 0x0A0D08 */
    r->a[6] = object + 0xA0u;                          /* 0x0A0D0C */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[3]));     /* 0x0A0D10 */
    r->a[3] += 2u;
    do {
        uint32_t segment = r->a[6];
        int16_t marker = rd16(m, segment);           /* 0x0A0D12 */
        if (marker < 0) {                            /* 0x0A0D18 */
            if (update_destroyed(m, r) < 0)
                return -1;
        } else if (marker != 0) {                    /* 0x0A0D14 */
            r->a[0] = segment + 4u;                  /* 0x0A0D1C */
            push_long(m, r, 0x0A0D26u);              /* 0x0A0D20 */
            if (Gl_03079C(m, r) < 0)
                return -1;
            uint16_t palette = rd16(m, object + 0x46u); /* 0x0A0D82 */
            if (!(r->sr & 4u)) {                    /* 0x0A0D26 */
                uint16_t health = rd16(m, segment + 2u) - r->d[1]; /* 0x0A0D28 */
                wr16(m, segment + 2u, health);
                if ((int16_t)health < 0) {           /* 0x0A0D2C */
                    push_long(m, r, r->d[7]);        /* 0x0A0D40 */
                    r->a[0] = segment + 4u;          /* 0x0A0D42 */
                    r->d[0] = 0x100u;               /* 0x0A0D46 */
                    push_long(m, r, 0x0A0D52u);      /* 0x0A0D4C */
                    if (Gl_0308BC(m, r) < 0)
                        return -1;
                    r->d[7] = rd32(m, r->a[7]);       /* 0x0A0D52 */
                    r->a[7] += 4u;
                    wr16(m, globals - 0x4732u, rd16(m, globals - 0x4732u) + 1u); /* 0x0A0D54 */
                    push_word(m, r, 0x58u);          /* 0x0A0D58 */
                    push_long(m, r, 0x0A0D62u);      /* 0x0A0D5C */
                    if (sGl_0B562A(m, r) < 0)
                        return -1;
                    r->a[7] += 2u;                   /* 0x0A0D62 */
                    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0x10u)); /* 0x0A0D64 */
                    if ((uint16_t)r->d[3] != 0u) {   /* 0x0A0D68 */
                        effect_position(m, r);
                        push_long(m, r, 0x0A0D7Eu);  /* 0x0A0D78 */
                        if (Gl_027CCA(m, r) < 0)
                            return -1;
                    }
                    wr16(m, segment, 0u);            /* 0x0A0D7E */
                    if (update_destroyed(m, r) < 0) /* 0x0A0D80 */
                        return -1;
                    goto next;
                }
                if (rd16(m, globals - 0x7F62u) != 0u) /* 0x0A0D2E–0x0A0D32 */
                    palette = (palette & 0xC0u) + 2u; /* 0x0A0D34–0x0A0D3E */
            }
            r->d[3] = set_word(r->d[3], palette);
            if (queue_segment(m, r, 0x0A0D9Cu) < 0)
                return -1;
            push_long(m, r, r->d[7]);                /* 0x0A0D9C */
            r->d[2] = rd32(m, segment + 2u);         /* 0x0A0D9E */
            r->d[2] = set_word(r->d[2], 3u);         /* 0x0A0DA2 */
            r->d[3] = set_word(r->d[3], 3u);         /* 0x0A0DA6 */
            r->d[4] = 0u;                            /* 0x0A0DAA */
            r->d[5] = rd32(m, object + 8u);          /* 0x0A0DAC */
            r->d[6] = rd32(m, object + 12u);
            r->d[7] = rd32(m, object + 16u);
            r->d[5] += rd32(m, r->a[3] + 4u);        /* 0x0A0DB2 */
            r->d[6] += rd32(m, r->a[3] + 8u);        /* 0x0A0DB6 */
            r->a[0] = segment + 4u;                  /* 0x0A0DBA */
            push_long(m, r, 0x0A0DC4u);              /* 0x0A0DBE */
            if (Gl_030446(m, r) < 0)
                return -1;
            r->d[7] = rd32(m, r->a[7]);               /* 0x0A0DC4 */
            r->a[7] += 4u;
        }
next:
        r->a[6] += 8u;                               /* 0x0A0DC6 */
        r->a[3] += 0x12u;                            /* 0x0A0DC8 */
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);   /* 0x0A0DCC */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->d[0] = rd32(m, object + 12u);                 /* 0x0A0DD0 */
    r->d[1] = set_word(r->d[1], rd16(m, object + 0x11u)); /* 0x0A0DD4 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x100u);   /* 0x0A0DD8 */
    r->d[0] = divs_w(r->d[0], r->d[1]);              /* 0x0A0DDC */
    if ((int16_t)r->d[0] <= -224) {                  /* 0x0A0DDE–0x0A0DE2 */
        r->d[7] = set_word(r->d[7], rd16(m, rd32(m, object + 0x60u))); /* 0x0A0F1A */
        r->a[6] = object + 0xA4u;                    /* 0x0A0F20 */
        do {
            r->a[0] = r->a[6];                      /* 0x0A0F24 */
            push_long(m, r, 0x0A0F2Cu);              /* 0x0A0F26 */
            if (Gl_030884(m, r) < 0)
                return -1;
            r->a[6] += 8u;                           /* 0x0A0F2C */
            r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x0A0F2E */
        } while ((uint16_t)r->d[7] != 0xFFFFu);
        wr16(m, object, 0u);                         /* 0x0A0F32 */
    }
    r->a[7] += 4u;                                   /* 0x0A0DE6, 0x0A0F34 */
    return 0;
}

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, r;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    r = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)r << 16) | (uint16_t)q;
}

/* 0x0B55EA (no capture reaches it yet, not counted): copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B574E (no capture reaches it yet, not counted): queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* 0x0B562A (no capture reaches it yet, not counted): queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x03A606 (no capture reaches it yet, not counted): allocate a 0x80-byte effect slot (0x41C608 up / 0x41DE08 down). */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;                              /* 0x03A606 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);        /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                   /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;                       /* 0x03A62C lea.l $41de08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A632 move.w #$2f, d7 */
        do {
            a1 -= 0x80u;                        /* 0x03A636 */
            if (rd16(m, a1) == 0u) {            /* 0x03A63A tst.w (a1) */
                found = 1;                      /* 0x03A63C beq.b $3a64a */
                break;
            }
        } while (--d7 != 0xFFFFu);              /* 0x03A63E dbra d7 */
    } else {
        a1 = 0x0041C608u;                       /* 0x03A60E lea.l $41c608.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A614 */
        do {
            if (rd16(m, a1) == 0u) {            /* 0x03A618 tst.w (a1) */
                found = 1;                      /* 0x03A61A beq.b $3a64a */
                break;
            }
            a1 += 0x80u;                        /* 0x03A61C */
        } while (--d7 != 0xFFFFu);              /* 0x03A620 dbra d7 */
    }

    if (found) {                                /* 0x03A64A */
        wr16(m, a1, d3);                        /* 0x03A64A move.w d3, (a1) */
        /* 0x03A64C move.l $ee66(pc, d3.w*4), 4(a1): table 0x394B4 + d3*4 */
        wr32(m, a1 + 0x04u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A654 movem.l d0-d2, 8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A65A move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A65E */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A662 */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A666 */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A66A */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A670 */
    } else {
        a1 = 0u;                                /* 0x03A628 / 0x03A644 */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A676 move.l (a7)+, d7 */
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* 0x03A3B8 (no capture reaches it yet, not counted): allocate a free 0x180-byte slot in sprite bank 0x414208
 * (0x30 slots, upward) or 0x418A08 (downward), chosen by flipping the flag
 * A5+0x6209; fill it from D3/D4/D0-D2 and the state table at ROM 0x3904C.
 * Leaves A1 = the slot (0 when the bank is full); D7 is preserved. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A3FC move.w d3,(a1) ; move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}
