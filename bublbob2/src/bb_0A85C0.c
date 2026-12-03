/* ROM 0x0A85C0: advance the enemy's attack animation while bit 2 of A6+0x64 is set. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot in pool SP+0xC (count+1 at SP+8, stride SP+0xA). */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                 /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                  /* 0x0174C2 */

    wr32(m, sp - 16u, r->d[0]);                        /* 0x0174B2 */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                   /* 0x0174C4 */
            wr8(m, a0, 0u);                            /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                      /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);            /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;          /* 0x0174F0 */
        d2 += 1u;                                      /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                      /* 0x0174F4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                     /* 0x0174F8-0x0174FC */
}

/* ROM 0x0A686A: spawn an enemy projectile effect for command 0x65. */
static int h_0A686A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];

    push_movem(m, r, 0xC082u);                         /* 0x0A686A movem.l d0-d1/a0/a6,-(a7) */
    uint32_t parent = rd32(m, sp + 18u);               /* 0x0A686E movea.l $22(a7),a0 */
    r->a[0] = parent;

    uint32_t args = r->a[7] - 12u;                     /* 0x0A6872-0x0A687E */
    wr32(m, args + 8u, a5 - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, 0x000A688Au);                      /* 0x0A6884 jsr $174b2 */
    h_0174B2(m, r);
    uint32_t eff = rd32(m, r->a[7]);                   /* 0x0A688A movea.l (a7),a6 */
    r->a[6] = eff;
    r->a[7] += 12u;                                    /* 0x0A688C lea $c(a7),a7 */
    if (eff == 0u) {                                   /* 0x0A6890-0x0A6896 */
        wr8(m, parent + 2u, (uint8_t)(rd8(m, parent + 2u) | 0x20u)); /* 0x0A6898 */
    } else {
        wr8(m, eff + 0u, 0x8Cu);                       /* 0x0A68A2 */
        wr8(m, eff + 1u, 0u);                          /* 0x0A68A6 */
        wr8(m, eff + 2u, 0u);                          /* 0x0A68AC */
        wr16(m, eff + 4u, 0u);                         /* 0x0A68B2 */
        wr16(m, eff + 0x10u, 0u);                      /* 0x0A68B8 */
        wr16(m, eff + 0x12u, 0u);                      /* 0x0A68BE */
        wr16(m, eff + 0x16u, 0u);                      /* 0x0A68C4 */
        wr8(m, eff + 0x0Eu, 0u);                       /* 0x0A68CA */
        wr8(m, eff + 0x23u, 0u);                       /* 0x0A68D0 */
        wr8(m, eff + 0x24u, 0u);                       /* 0x0A68D4 */
        wr8(m, eff + 0x25u, 0u);                       /* 0x0A68D8 */
        wr32(m, eff + 0x30u, parent);                  /* 0x0A68DC */
        wr32(m, eff + 0x34u, rd32(m, sp + 14u));       /* 0x0A68E0 move.l $1e(a7),$34(a6) */
        wr8(m, eff + 0x14u, rd8(m, sp + 5u));          /* 0x0A68E6 move.b $15(a7),$14(a6) */
        wr16(m, eff + 0x3Eu, 0xFFFFu);                 /* 0x0A68EC */
        wr16(m, eff + 0x3Cu, 0u);                      /* 0x0A68F2 */
        r->d[1] = 0u;                                  /* 0x0A68F6 */
        uint32_t d2 = rd8(m, parent + 0x77u);          /* 0x0A68F8-0x0A68FA */
        uint32_t d0 = r->d[0];
        r->d[2] = d2;
        r->a[2] = 0x000A6956u + d2 * 4u;               /* 0x0A68FE-0x0A6906 */
        switch (rd32(m, r->a[2])) {                    /* 0x0A6908 jsr ([a2]) */
        case 0x000A69A6u:
        case 0x000A69D2u:                              /* 0x0A69D2 (no capture reaches it yet, not counted) */
            wr32(m, eff + 0x38u, 0x000A7678u);         /* 0x0A69A6 */
            wr8(m, eff + 0x0Eu, rd8(m, parent + 0x5Eu)); /* 0x0A69AE */
            wr8(m, eff + 0x22u, 7u);                   /* 0x0A69B4 */
            wr32(m, eff + 6u, rd32(m, parent + 6u));    /* 0x0A69BA */
            wr32(m, eff + 0x0Au, rd32(m, parent + 0x0Au)); /* 0x0A69C0 */
            wr16(m, eff + 0x0Au, (uint16_t)(rd16(m, eff + 0x0Au) - 2u)); /* 0x0A69C6 */
            wr16(m, eff + 0x18u, 0x8B8Fu);             /* 0x0A69CA */
            break;                                    /* 0x0A69D0 */
        case 0x000A69FEu:
            wr32(m, eff + 0x38u, 0x000A7684u);         /* 0x0A69FE */
            wr8(m, eff + 0x0Eu, 0x60u);                /* 0x0A6A06 */
            wr8(m, eff + 0x22u, 6u);                   /* 0x0A6A0C */
            wr32(m, eff + 6u, rd32(m, parent + 6u));    /* 0x0A6A12 */
            wr32(m, eff + 0x0Au, rd32(m, parent + 0x0Au)); /* 0x0A6A18 */
            wr16(m, eff + 0x0Au, (uint16_t)(rd16(m, eff + 0x0Au) - 2u)); /* 0x0A6A1E */
            wr16(m, eff + 0x18u, 0x8C90u);             /* 0x0A6A22 */
            break;                                    /* 0x0A6A28 */
        case 0x000A6A2Au: {
            uint16_t idx = rd16(m, a5 + 0x69A4u);      /* 0x0A6A30 */
            d2 = rd8(m, 0x000A6AB6u + idx);            /* 0x0A6A34 */
            wr8(m, eff + 0x0Eu, (uint8_t)d2);          /* 0x0A6A38 */
            wr16(m, a5 + 0x69A4u, (uint16_t)((idx + 1u) & 3u)); /* 0x0A6A3C-0x0A6A42 */
            uint16_t c = rd8(m, parent + 0x63u);       /* 0x0A6A4E-0x0A6A50 */
            wr32(m, eff + 0x38u, rd32(m, 0x000A6ABAu + (uint32_t)c * 4u)); /* 0x0A6A54 */
            wr8(m, eff + 0x22u, 7u);                   /* 0x0A6A5A */
            wr16(m, eff + 0x16u, 0u);                  /* 0x0A6A60 */
            wr16(m, eff + 0x18u, 0x8E92u);             /* 0x0A6A66 */
            wr32(m, eff + 6u, rd32(m, parent + 6u));   /* 0x0A6A6C */
            wr32(m, eff + 0x0Au, rd32(m, parent + 0x0Au)); /* 0x0A6A72 */
            wr16(m, eff + 0x0Au, (uint16_t)(rd16(m, eff + 0x0Au) - 10u)); /* 0x0A6A78 */
            uint16_t extra_x = (rd8(m, parent + 0x63u) == 0u) ? 2u : 0u; /* 0x0A6A7E-0x0A6A86 */
            d0 = set_word(d0, extra_x);
            if (rd8(m, parent + 3u) & 1u)              /* 0x0A6A8A-0x0A6A9A */
                wr16(m, eff + 6u, (uint16_t)(rd16(m, eff + 6u) - 5u - extra_x));
            else
                wr16(m, eff + 6u, (uint16_t)(rd16(m, eff + 6u) + 5u + extra_x));
            uint8_t next_c = (uint8_t)(rd8(m, parent + 0x63u) + 1u); /* 0x0A6AA4 */
            wr8(m, parent + 0x63u, ((int8_t)next_c >= 6) ? 0u : next_c); /* 0x0A6AA8-0x0A6AB0 */
            break;                                    /* 0x0A6AB4 */
        }
        case 0x000A6AD4u:
            wr32(m, eff + 0x38u, 0x000A76BCu);         /* 0x0A6AD4 */
            wr8(m, eff + 0x0Eu, rd8(m, parent + 0x0Eu)); /* 0x0A6ADC */
            wr8(m, eff + 0x22u, 7u);                   /* 0x0A6AE2 */
            wr32(m, eff + 6u, rd32(m, parent + 6u));    /* 0x0A6AE8 */
            wr32(m, eff + 0x0Au, rd32(m, parent + 0x0Au)); /* 0x0A6AEE */
            wr16(m, eff + 0x0Au, (uint16_t)(rd16(m, eff + 0x0Au) - 2u)); /* 0x0A6AF4 */
            wr16(m, eff + 0x18u, 0x8D91u);             /* 0x0A6AF8 */
            wr8(m, eff + 3u, (uint8_t)(rd8(m, eff + 3u) | (rd8(m, parent + 3u) & 1u))); /* 0x0A6AFE-0x0A6B06 */
            wr16(m, eff + 0x16u, 6u);                  /* 0x0A6B0A */
            d0 = 0xFFFC0000u;                          /* 0x0A6B10 */
            break;                                    /* 0x0A6B16 */
        case 0x000A6AD2u:                              /* 0x0A6AD2 rts (no capture reaches it yet, not counted) */
            break;
        default:
            return -1;
        }
        d2 = rd8(m, parent + 0x77u);                   /* 0x0A690C-0x0A690E */
        r->d[2] = d2;
        if (d2 != 5u) {                                /* 0x0A6912-0x0A6916 */
            uint32_t tbl = rd32(m, 0x000A8C68u + d2 * 4u); /* 0x0A6918-0x0A691E */
            int16_t spd = (int16_t)rd16(m, parent + 0x4Cu); /* 0x0A6922 */
            d0 = rd32(m, tbl + (uint32_t)(spd * 4));   /* 0x0A6926 */
            uint32_t add = rd32(m, 0x000A6C94u + d2 * 4u); /* 0x0A692A-0x0A6930 */
            r->a[2] = 0x000A6C94u;
            r->d[1] = add;
            d0 += add;                                 /* 0x0A6934 */
            if (rd8(m, parent + 3u) & 1u)              /* 0x0A6936-0x0A693C */
                d0 = 0u - d0;         /* 0x0A693E */
        }
        r->d[0] = d0;
        wr32(m, eff + 0x2Cu, d0);                      /* 0x0A6940 */
        push_long(m, r, eff);                          /* 0x0A6944 */
        push_long(m, r, 0x000A694Cu);                  /* 0x0A6946 jsr $431ae */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                 /* 0x0A694C */
    }
    r->d[0] = sv_d0;                                   /* 0x0A6950 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                                 /* 0x0A6954 rts */
    return 0;
}

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);               /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    uint32_t extra = sp + 20u;                         /* 0x0426AE */
    uint16_t count = rd16(m, sp + 18u);                /* 0x0426B6 */
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)             /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                          /* 0x0426CA */
    push_long(m, r, r->d[1]);                          /* 0x0426CC */
    push_long(m, r, r->d[2]);                          /* 0x0426CE */
    push_word(m, r, command);                          /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                      /* 0x0426D2 */
    int status;
    switch (rd32(m, r->a[0])) {
    case 0x000C7BD0u:
        status = Bb_0C7BD0(m, r);
        break;
    case 0x000A686Au:
        status = h_0A686A(m, r);
        break;
    default:
        return -1;
    }
    if (status < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

/* ROM 0x0A81CA: advance the attack animation and spawn an effect on marked frames. */
static int h_0A81CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    uint8_t timer = (uint8_t)(rd8(m, a6 + 0x6Eu) - 1u); /* 0x0A81CA */
    wr8(m, a6 + 0x6Eu, timer);
    if (timer != 0u) {                             /* 0x0A81CE */
        r->a[7] += 4u;                             /* 0x0A8254 rts */
        return 0;
    }
    r->a[2] = 0x000A8BD8u;                         /* 0x0A81D2 */
    uint16_t type = rd8(m, a6 + 0x77u);            /* 0x0A81D8-0x0A81DA */
    uint32_t a1 = rd32(m, 0x000A8BD8u + (uint32_t)type * 4u); /* 0x0A81DE */
    uint16_t frame = rd8(m, a6 + 0x6Fu);           /* 0x0A81E2-0x0A81E4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(frame << 2)); /* 0x0A81E8 */
    a1 += (uint32_t)(int32_t)(int16_t)(frame << 2); /* 0x0A81EA */
    r->a[1] = a1;
    wr8(m, a6 + 0x6Fu, (uint8_t)(frame + 1u));     /* 0x0A81EC */
    uint16_t sprite = rd16(m, a1);                 /* 0x0A81F0 */
    if (sprite == 0u) {                            /* 0x0A81F2 */
        wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A8256 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x04u)); /* 0x0A825C */
        r->a[7] += 4u;                             /* 0x0A8262 rts */
        return 0;
    }
    wr16(m, a6 + 0x04u, sprite);                   /* 0x0A81F4 */
    wr8(m, a6 + 0x6Eu, rd8(m, a1 + 2u));           /* 0x0A81F8 */
    uint8_t spawn = rd8(m, a1 + 3u);               /* 0x0A81FC */
    r->a[1] = a1 + 4u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | spawn;
    if (spawn != 0u) {                             /* 0x0A81FE */
        if (type == 4u) {                          /* 0x0A8200-0x0A8206 */
            wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x20u)); /* 0x0A8232 */
            push_word(m, r, 0u);                   /* 0x0A8238 */
            push_long(m, r, rd32(m, a6 + 0x06u));  /* 0x0A823C */
            push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0A8240 */
            push_long(m, r, a6);                   /* 0x0A8244 */
            push_word(m, r, 0x56u);                /* 0x0A8246 */
            push_long(m, r, 0x000A8250u);          /* 0x0A824A jsr $42694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 16u;                        /* 0x0A8250 */
        } else if (type != 6u) {                   /* 0x0A820A-0x0A8210 */
            push_word(m, r, 0u);                   /* 0x0A8214 */
            push_long(m, r, rd32(m, a6 + 0x06u));  /* 0x0A8218 */
            push_long(m, r, rd32(m, a6 + 0x0Au));  /* 0x0A821C */
            push_long(m, r, a6);                   /* 0x0A8220 */
            push_word(m, r, 0x65u);                /* 0x0A8222 */
            push_long(m, r, 0x000A822Cu);          /* 0x0A8226 jsr $42694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 16u;                        /* 0x0A822C */
        }
    }
    r->a[7] += 4u;                                 /* 0x0A8230 / 0x0A8254 rts */
    return 0;
}

int Bb_0A85C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t return_pc = rd32(m, r->a[7]);

    if (rd8(m, r->a[6] + 0x64u) & 0x04u) {            /* 0x0A85C0-0x0A85C6 */
        if (h_0A81CA(m, r) < 0)
            return -1;
    } else {
        r->a[7] += 4u;                                 /* 0x0A85CA rts */
    }
    r->pc = return_pc;
    return 0;
}
