/* ROM 0x051FBE: dispatch the turret slot state stored at (A3). */
#include "gl_auto.h"

static void set_byte(uint32_t *reg, uint8_t value)
{
    *reg = (*reg & 0xFFFFFF00u) | value;
}

/* ROM 0x04B69A: quantize the angle and keep the previous angle within tolerance. */
static void quantize_angle(f3regs_t *r)
{
    const uint8_t rounded = (uint8_t)(r->d[0] + 4u) & 0xF8u; /* 0x04B69A, 0x04B69C */
    const uint8_t angle = rounded & 0xF0u;                  /* 0x04B6A0 */
    set_byte(&r->d[0], angle);
    if (rounded & 8u) {                                    /* 0x04B6A4 */
        uint8_t distance = (uint8_t)(angle - r->d[1]);       /* 0x04B6A6, 0x04B6A8 */
        if (distance & 0x80u) distance = (uint8_t)(0u - distance); /* 0x04B6AA, 0x04B6AC */
        set_byte(&r->d[2], distance);
        if (distance <= 0x10u) {                           /* 0x04B6AE, 0x04B6B2 */
            set_byte(&r->d[0], (uint8_t)r->d[1]);           /* 0x04B6B4 */
            r->a[7] += 4u;                                /* 0x04B6B6 */
            return;
        }
    }
    set_byte(&r->d[1], angle);                             /* 0x04B6B8 */
    r->a[7] += 4u;                                        /* 0x04B6BA */
}

int Gl_051FBE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a3 = r->a[3], a4 = r->a[4];
    const uint32_t camera = r->a[5] - 0x5CF0u;
    uint16_t timer;

    switch (rd32(m, a3)) {                                /* 0x051FBE jmp ([a3]) */
    case 0x051FC2u:
        if ((int16_t)(rd16(m, camera) + 0x80u) < (int16_t)rd16(m, a3 + 0xAu))
            return Gl_051FC2(m, r);                        /* 0x051FC2..0x051FD0 */
        r->d[0] = (uint16_t)(rd16(m, camera) + 0x80u);      /* 0x051FC2..0x051FD0 */
        goto arm;
    case 0x051FEAu:
        goto aim;
    case 0x0520E2u:
        goto cooldown;
    default:
        return -1;
    }

arm:
    wr32(m, a3, 0x051FEAu);                               /* 0x051FD4 */
    timer = (uint16_t)(0x38u - (rd16(m, camera) >> 1));    /* 0x051FDA..0x051FE2 */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, a3 + 0xCu, timer);                            /* 0x051FE6 */
aim:
    if (rd8(m, a4 + 0x63u) != 0u) goto done;              /* 0x051FEA, 0x051FEE */
    if (rd8(m, a3 + 0x15u) != 0u) goto reload;            /* 0x051FF2, 0x051FF6 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 8u); /* 0x051FFA */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0xAu);
    push_long(m, r, 0x052006u);                           /* 0x052000 */
    if (Gl_04B4F6(m, r) < 0) return -1;
    wr8(m, a3 + 0x12u, (uint8_t)r->d[0]);                 /* 0x052006 */
    wr16(m, a3 + 0xEu, (uint16_t)r->d[1]);                /* 0x05200A */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x10u));              /* 0x05200E */
    r->d[1] = set_word(r->d[1], 0x2C0u);                           /* 0x052012 */
    set_byte(&r->d[2], rd8(m, a3 + 0x12u));               /* 0x052016 */
    push_long(m, r, 0x052020u);                           /* 0x05201A */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a3 + 0x10u, (uint16_t)r->d[0]);               /* 0x052020 */
    set_byte(&r->d[0], rd8(m, a3 + 0x10u));               /* 0x052024 */
    set_byte(&r->d[1], rd8(m, a3 + 0x14u));               /* 0x052028 */
    push_long(m, r, 0x052032u);                           /* 0x05202C */
    quantize_angle(r);
    wr8(m, a3 + 0x13u, (uint8_t)r->d[0]);                 /* 0x052032 */
    wr8(m, a3 + 0x14u, (uint8_t)r->d[1]);                 /* 0x052036 */
    timer = rd16(m, a3 + 0xCu);                           /* 0x05203A, 0x05203E */
    if ((timer & 0x8000u) == 0u) {
        timer = (uint16_t)(timer - 1u);                   /* 0x052040 */
        wr16(m, a3 + 0xCu, timer);
        if ((timer & 0x8000u) == 0u) goto done;           /* 0x052044 */
    }
    set_byte(&r->d[0], (uint8_t)(rd8(m, a3 + 0x12u) - rd8(m, a3 + 0x10u) + 0x10u)); /* 0x052048..0x052050 */
    if ((uint8_t)r->d[0] > 0x20u) goto done;              /* 0x052054, 0x052058 */
    r->d[1] = 0x48u;                                    /* 0x052060 */
    set_byte(&r->d[0], (uint8_t)(rd8(m, a3 + 0x12u) + 0x58u)); /* 0x05205C, 0x052062 */
    if ((uint8_t)r->d[0] <= 0x30u) r->d[1] += 0x38u;     /* 0x052066..0x05206C */
    if ((uint16_t)r->d[1] >= rd16(m, a3 + 0xEu)) goto reload; /* 0x052070, 0x052074 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a3 + 0xAu) + rd16(m, camera))); /* 0x052076..0x05207E */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, camera) + 0xA0u)); /* 0x05207A, 0x052080 */
    if ((uint16_t)r->d[0] > (uint16_t)r->d[1]) goto reload; /* 0x052084, 0x052086 */
    return -1;                                          /* 0x052088: projectile spawn via 0x048B8A (unreached) */

cooldown:
    timer = (uint16_t)(rd16(m, a3 + 0xCu) - 1u);         /* 0x0520E2 */
    wr16(m, a3 + 0xCu, timer);
    if (timer & 0x8000u) goto arm;                       /* 0x0520E6 */
    goto done;                                          /* 0x0520EA */

reload:
    timer = (uint16_t)(0x1Cu - (rd16(m, camera) >> 1));   /* 0x0520EC..0x0520F4 */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, a3 + 0xCu, timer);                            /* 0x0520F8 */
done:
    r->a[7] += 4u;                                       /* 0x0520FC / 0x0522B4 */
    return 0;
}
