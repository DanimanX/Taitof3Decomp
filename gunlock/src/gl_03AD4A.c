/* ROM 0x03AD4A: Start directional debris, with secondary objects controlled by a shared cooldown. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180-byte slot (first free of 48 at 0x414208 going
 * up, or at 0x418A08 going down depending on the toggle byte), seed it from
 * D3 and the ROM pointer table at 0x3904C + D3.w*4. Returns 1 (Z=0) if a
 * slot was found, 0 (Z=1) otherwise; D7 is restored either way. */
static int h3A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                           /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);            /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if ((t & 0x80u) != 0u) {                       /* 0x03A3BE bmi 0x3A3DE */
        a1 = 0x418A08u;                            /* 0x03A3DE lea $418a08.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A3E4 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {                 /* 0x03A3E8 lea -$180(a1),a1 */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {               /* 0x03A3EC tst.w (a1) ; beq */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A3F0 dbra */
        }
    } else {
        a1 = 0x414208u;                            /* 0x03A3C0 lea $414208.l,a1 */
        d7 = 0x2Fu;                                /* 0x03A3C6 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) {               /* 0x03A3CA tst.w (a1) ; beq */
                found = 1;
                break;
            }
            a1 += 0x180u;                          /* 0x03A3CE lea $180(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu) break;  /* 0x03A3D2 dbra */
        }
    }

    if (found) {
        wr16(m, a1, d3 & 0xFFFFu);                 /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x3904Cu + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                   /* 0x03A3FE move.l tbl(pc,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                 /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);              /* 0x03A40C */
        wr32(m, a1 + 0x3Cu, 0u);                   /* 0x03A410 */
        wr16(m, a1 + 0x34u, 0u);                   /* 0x03A414 */
        wr16(m, a1 + 0x3Au, 0u);                   /* 0x03A418 */
        wr16(m, a1 + 0x24u, 0x07FFu);              /* 0x03A41C */
        wr16(m, a1 + 0x26u, 0x07FFu);              /* 0x03A422 */
    }
    d7 = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->d[7] = d7;
    r->a[7] = sp + 4u;                             /* the rts pops the jsr return address */
    if (!found) {
        a1 = 0u;                                   /* 0x03A3D8/0x03A3F6 suba.l a1,a1 */
        r->a[1] = 0u;
        return 0;                                  /* tst.l a1 -> Z=1 */
    }
    r->a[1] = a1;
    return 1;                                      /* tst.l a1 -> Z=0 */
}

/* ROM 0x03ADDE: Optionally spawn a second debris object, then spawn the main child. */
static int spawn_debris(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[7] & 0x20u) != 0) { /* 0x03ADDE / 0x03ADE2 */
        uint32_t obj = r->a[4];
        r->d[0] = rd32(m, obj + 8u); /* 0x03ADE4 */
        r->d[1] = rd32(m, obj + 12u);
        r->d[2] = rd32(m, obj + 16u);
        r->d[3] = 12u; /* 0x03ADEA */
        push_long(m, r, r->d[4]); /* 0x03ADEC */
        r->d[4] = rd8(m, obj + 0x47u); /* 0x03ADEE / 0x03ADF0 */
        r->d[7] = (r->d[7] >> 8) | (r->d[7] << 24); /* 0x03ADF4 */
        uint8_t angle = r->d[7] & 0x3Fu; /* 0x03ADF6 / 0x03ADF8 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (angle >> 1); /* 0x03ADFC / 0x03ADFE */
        angle = (uint8_t)(angle + (uint8_t)r->d[5] - 0x2Fu); /* 0x03AE00 / 0x03AE02 */
        if ((int32_t)r->d[7] < 0) /* 0x03AE06 / 0x03AE08 */
            angle = (uint8_t)(angle + 0x80u); /* 0x03AE0A */
        r->d[4] = (uint32_t)angle << 8; /* 0x03AE0E */
        r->d[7] = (r->d[7] >> 8) | (r->d[7] << 24); /* 0x03AE10 */
        r->d[4] |= (uint8_t)((r->d[7] & 0x1Fu) - 0x10u); /* 0x03AE12 / 0x03AE14 / 0x03AE18 */
        push_long(m, r, 0x03AE22u); /* 0x03AE1C */
        int found = h3A3B8(m, r);
        r->d[4] = rd32(m, r->a[7]); /* 0x03AE22 */
        r->a[7] += 4u;
        if (!found) { /* 0x03AE24 / 0x03AE26 */
            r->a[7] += 4u; /* 0x03AE6E */
            return 0;
        }
        /* 0x03AE28 / 0x03AE2E */
        for (unsigned i = 0; i < 3u; ++i) {
            r->d[i] = rd32(m, obj + 0x18u + i * 4u);
            wr32(m, r->a[1] + 0x18u + i * 4u, r->d[i]);
        }
    }
    return Gl_03AE34(m, r); /* 0x03ADE2 / 0x03AE34 */
}

/* ROM 0x03B410: Install the animation state. */
/* ROM 0x03B418: Queue the next frame and integrate debris velocity. */
static int animate_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 4u, 0x03B418u); /* 0x03B410 */
    r->a[0] = rd32(m, obj + 0x60u); /* 0x03B418 */
    int8_t frame = rd8(m, r->a[0]++); /* 0x03B41C */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B41E */
    if (frame < 0) { /* 0x03B420 */
        wr16(m, obj, 0u); /* 0x03B44C */
        r->a[7] += 4u; /* 0x03B44E */
        return 0;
    }
    wr32(m, obj + 0x60u, r->a[0]); /* 0x03B422 */
    r->d[0] = rd32(m, obj + 8u); /* 0x03B426 */
    r->d[1] = rd32(m, obj + 12u); /* 0x03B42A */
    r->d[3] = 10u; /* 0x03B42E */
    r->a[0] = rd32(m, obj + 0x64u); /* 0x03B430 */
    push_long(m, r, 0x03B43Au); /* 0x03B434 */
    if (Gl_02D544(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, obj + 0x18u); /* 0x03B43A */
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]); /* 0x03B43E */
    r->d[0] = rd32(m, obj + 0x1Cu); /* 0x03B442 */
    wr32(m, obj + 12u, rd32(m, obj + 12u) + r->d[0]); /* 0x03B446 */
    r->a[7] += 4u; /* 0x03B44A */
    return 0;
}

/* ROM 0x03B4BA: Choose a debris sprite from the incoming velocity vector. */
static int start_directional_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 0x60u, 0x03BA8Bu); /* 0x03B4BA */
    r->d[0] = (uint32_t)((int32_t)rd32(m, obj + 0x18u) >> 5); /* 0x03B4C2 / 0x03B4CA */
    r->d[1] = (uint32_t)((int32_t)rd32(m, obj + 0x1Cu) >> 5); /* 0x03B4C6 / 0x03B4CC */
    r->d[2] = 0u; /* 0x03B4CE */
    r->d[3] = 0u; /* 0x03B4D0 */
    push_long(m, r, 0x03B4D8u); /* 0x03B4D2 */
    if (Gl_00A6EA(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] <= 0x10u) { /* 0x03B4D8 / 0x03B4DC */
        wr32(m, obj + 0x64u, rd32(m, 0x03B55Cu)); /* 0x03B4F0 / 0x03B4F6 */
    } else {
        uint16_t index = (uint16_t)(((uint8_t)(r->d[0] + 8u) >> 2) & 0x3Cu);
        r->d[0] = set_word(r->d[0], index); /* 0x03B4DE / 0x03B4E0 / 0x03B4E2 */
        wr32(m, obj + 0x64u, rd32(m, 0x03B54Cu + index)); /* 0x03B4E6 / 0x03B4EC */
    }
    return animate_debris(m, r);
}

/* ROM 0x0B562A: Gate the breakup sound command. */
static int breakup_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 || /* 0x0B562A / 0x0B562E */
         (rd8(m, a5 - 0x5D50u) != 0 && rd8(m, a5 - 0x5CF7u) != 0)) && /* 0x0B5630–0x0B563A */
        (int8_t)rd8(m, a5 - 0x7F5Cu) >= 0)
        return -1; /* 0x0B5644 (no capture reaches it yet, not counted). */
    r->a[7] += 4u; /* 0x0B563C / 0x0B5642 */
    return 0;
}

int Gl_03AD4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u); /* 0x03AD4A */
    push_long(m, r, 0x03AD54u); /* 0x03AD4E */
    if (breakup_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x03AD54 */
    wr32(m, obj + 0x10u, 0u); /* 0x03AD56 */
    wr32(m, obj + 0x20u, 0u); /* 0x03AD5A */

    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 1u); /* 0x03AD5E */
    wr16(m, a5 + 0x6218u, timer);
    if ((int16_t)timer < 0) { /* 0x03AD62 */
        unsigned rotation = rd16(m, obj + 2u) & 31u; /* 0x03AD66 / 0x03AD6A */
        r->d[6] = set_word(r->d[6], rotation);
        uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x03AD6E */
        r->d[7] = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x03AD72 */
        timer = (r->d[7] & 7u) + 4u; /* 0x03AD74 / 0x03AD76 / 0x03AD7A */
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, a5 + 0x6218u, timer); /* 0x03AD7C */
        r->d[4] = r->d[4] << 24; /* 0x03AD80 / 0x03AD82 */
        push_long(m, r, 0x03AD8Cu); /* 0x03AD88 */
        if (spawn_debris(m, r) < 0)
            return -1;
    }
    return start_directional_debris(m, r); /* 0x03AD62 / 0x03AD8C */
}
