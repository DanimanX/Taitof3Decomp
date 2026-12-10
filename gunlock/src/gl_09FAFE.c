/* ROM 0x09FAFE: Queue the carrier sprite and update its deployment and occupancy flags. */
#include "gl_auto.h"

int Gl_09FAFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], globals = r->a[5];
    r->d[0] = set_word(r->d[0], 0x200u);               /* 0x09FAFE */
    uint16_t timer = rd16(m, object + 0x6Au);          /* 0x09FB02 */
    r->d[7] = set_word(r->d[7], timer);
    if ((int16_t)timer < 0 || timer < 0x1Cu) {        /* 0x09FB06–0x09FB0C */
        if ((int16_t)timer >= 0) {
            int16_t scale = (uint16_t)(0x100u - rd16(m, object + 0x11u)); /* 0x09FB0E–0x09FB12 */
            r->d[7] = set_word(r->d[7], timer >> 2);  /* 0x09FB16 */
            r->d[7] = set_word(r->d[7], r->d[7] + 1u); /* 0x09FB18 */
            r->d[0] = (int32_t)scale * (int16_t)r->d[7]; /* 0x09FB1A */
            r->d[0] = (int32_t)r->d[0] >> 3;         /* 0x09FB1C */
            r->d[0] = set_word(r->d[0], 0u - r->d[0]); /* 0x09FB1E */
            r->d[0] = set_word(r->d[0], r->d[0] + 0x1FFu); /* 0x09FB20 */
        }
        r->a[0] = 0x0A0484u;                          /* 0x09FB24 */
        push_long(m, r, 0x09FB2Eu);                   /* 0x09FB28 */
        if (Gl_02941E(m, r) < 0)
            return -1;
    }

    wr8(m, object + 0x30u, 0u);                       /* 0x09FB2E */
    wr8(m, object + 0x31u, 0u);                       /* 0x09FB32 */
    uint16_t x = rd16(m, object + 9u) - rd16(m, globals - 0x2967u); /* 0x09FB36–0x09FB3A */
    r->d[0] = set_word(r->d[0], (int16_t)x >> 1);      /* 0x09FB3E */
    wr16(m, object + 0x24u, r->d[0]);                 /* 0x09FB40 */
    r->d[1] = set_word(r->d[1], (int16_t)rd16(m, object + 0xDu) >> 1); /* 0x09FB44–0x09FB48 */
    wr16(m, object + 0x26u, r->d[1]);                 /* 0x09FB4A */
    if ((int16_t)rd16(m, object + 0x36u) >= 0) {      /* 0x09FB4E–0x09FB52 */
        r->d[2] = rd32(m, object + 0x36u);             /* 0x09FB54 */
        r->d[2] = set_word(r->d[2], 3u);              /* 0x09FB58 */
        r->d[3] = set_word(r->d[3], r->d[2]);         /* 0x09FB5C */
        r->d[4] = 0u;                                 /* 0x09FB5E */
        r->d[5] = rd32(m, object + 8u);                /* 0x09FB60 */
        r->d[6] = rd32(m, object + 12u);
        r->d[7] = 0x10000u;                           /* 0x09FB66 */
        r->a[0] = object + 0x3Cu;                     /* 0x09FB6C */
        push_long(m, r, 0x09FB76u);                   /* 0x09FB70 */
        if (Gl_030446(m, r) < 0)
            return -1;
    }

    r->d[7] = set_word(r->d[7], rd16(m, object + 0x6Au)); /* 0x09FB76 */
    if ((int16_t)r->d[7] < 0                          /* 0x09FB7A */
        || (int8_t)rd8(m, object + 0x6Cu) < 0        /* 0x09FB7E–0x09FB82 */
        || rd32(m, object + 0x60u) == 0x8000u)       /* 0x09FB86–0x09FB8E */
        goto cleanup;

    if (rd32(m, object + 0x64u) == 0x6000u) {        /* 0x09FB90–0x09FB98 */
        r->a[3] = rd32(m, object + 0x70u);            /* 0x09FB9A */
        r->a[2] = globals + 0x6926u;                  /* 0x09FB9E */
        do {
            ++r->a[3];                               /* 0x09FBA2 */
            if (r->a[3] >= r->a[2])                   /* 0x09FBA4–0x09FBA6 */
                break;
            if (rd8(m, r->a[3]) & 6u)               /* 0x09FBA8–0x09FBB2 */
                goto cleanup;
        } while (rd8(m, r->a[3]) & 1u);              /* 0x09FBB4–0x09FBBA */
    }

    r->a[3] = rd32(m, object + 0x70u);                /* 0x09FBBC */
    r->a[2] = globals + 0x6920u;                      /* 0x09FBC0 */
    for (;;) {
        --r->a[3];                                   /* 0x09FBC4 */
        if (r->a[3] < r->a[2] || !(rd8(m, r->a[3]) & 1u)) /* 0x09FBC6–0x09FBCE */
            break;
        if (rd8(m, r->a[3]) & 6u)                   /* 0x09FBD0–0x09FBDC */
            goto cleanup;
    }

    wr8(m, object + 0x6Cu, 0xFFu);                   /* 0x09FBDE */
    r->d[0] = set_word(r->d[0], 0x6Au);              /* 0x09FBE2 */
    wr16(m, object + 0x46u, r->d[0]);                /* 0x09FBE6 */
    wr16(m, object + 0x2Cu, r->d[0]);                /* 0x09FBEA */
    wr16(m, object + 0x2Eu, r->d[0]);                /* 0x09FBEE */
    wr32(m, object + 0x20u, 0u);                     /* 0x09FBF2 */
    if (rd32(m, object + 0x10u) == 0u) {             /* 0x09FBF6–0x09FBFA */
        wr32(m, object + 0x10u, 0x100u);             /* 0x09FBFC */
        wr32(m, rd32(m, object + 0x74u), 0u);        /* 0x09FC04 */
    }

cleanup:
    if ((int8_t)rd8(m, object + 0x6Cu) >= 0           /* 0x09FC0A–0x09FC0E */
        && (int16_t)rd16(m, object + 0x26u) <= -172) { /* 0x09FC10–0x09FC16 */
        r->a[0] = object + 0x3Cu;                    /* 0x09FCB4 */
        push_long(m, r, 0x09FCBEu);                  /* 0x09FCB8 */
        if (Gl_030884(m, r) < 0)
            return -1;
        wr32(m, rd32(m, object + 0x74u), 0u);        /* 0x09FCBE */
        wr16(m, object, 0u);                        /* 0x09FCC4 */
        r->a[7] += 4u;                              /* 0x09FCC6 */
        return 0;
    }
    r->a[3] = rd32(m, object + 0x70u);               /* 0x09FC1A */
    wr8(m, r->a[3], 0u);                            /* 0x09FC1E */
    if (rd32(m, object + 0x10u) == 0u) {             /* 0x09FC20–0x09FC24 */
        uint8_t occupied = 0u;
        if ((int16_t)rd16(m, object + 0x6Au) < 0)   /* 0x09FC26–0x09FC2C */
            occupied |= 4u;
        if (rd32(m, object + 0x60u) == 0x8000u)     /* 0x09FC30–0x09FC3A */
            occupied |= 2u;
        if (rd32(m, object + 0x64u) == 0x6000u)     /* 0x09FC3E–0x09FC48 */
            occupied |= 1u;
        wr8(m, r->a[3], occupied);
    }
    r->a[7] += 4u;                                  /* 0x09FC4C */
    return 0;
}
