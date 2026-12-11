/* ROM 0x046876: decrement A4+0x170; while >= 0 run damped shadow frame at 0x046514, else arm 0x04688C and fall into it. */
#include "gl_auto.h"

/* Integrate shadow motion from 0x04652C, test collisions and draw the object. */
static int shadow_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    for (unsigned i = 0; i < 3u; ++i) {            /* 0x04652C movem.l $154(a4),d0-d2 ; add.l */
        r->d[i] = rd32(m, a4 + 0x154u + 4u * i);
        wr32(m, a4 + 0x148u + 4u * i, rd32(m, a4 + 0x148u + 4u * i) + r->d[i]);
    }

    if ((int16_t)rd16(m, a4 + 0x13Au) < 0)         /* 0x04653E..0x046542 */
        goto draw;
    if (rd32(m, a4 + 0x150u) != 0u)                /* 0x046546..0x04654A */
        goto check_collision;
    if (rd8(m, a4 + 0x142u) != 0u)                 /* 0x04654E..0x046552 */
        goto second_hitbox;

    r->d[2] = rd32(m, a4 + 0x148u);                /* 0x046554 */
    r->d[4] = rd32(m, a4 + 0x14Cu);                /* 0x046558 */
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1200u;
    r->d[3] += 0x0800u;
    r->d[4] -= 0x2800u;
    r->d[5] -= 0x1000u;
    push_long(m, r, 0x0004657Eu);                  /* 0x046578 jsr $25676.l */
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04657E */
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0)
                return -1; /* 0x0466E6 (no capture reaches it yet, not counted) */
            if ((int16_t)w <= 0x27)
                return -1; /* 0x0466BE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)
            wr16(m, a4 + 0x140u, 1u);
    }

second_hitbox:
    r->d[2] = rd32(m, a4 + 0x148u);                /* 0x0465AC */
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1000u;
    r->d[3] += 0x1000u;
    r->d[4] -= 0x1000u;
    r->d[5] += 0x2600u;
    push_long(m, r, 0x000465D6u);                  /* 0x0465D0 jsr $25676.l */
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0465D6 */
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0)
                return -1; /* 0x0466E6 (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x142u) == 0u && (int16_t)w <= 0x27)
                return -1; /* 0x0466BE (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)
            wr16(m, a4 + 0x140u, 1u);
    }

check_collision:
    r->a[0] = a4 + 0x16Cu;                         /* 0x04660A */
    push_long(m, r, 0x00046614u);                  /* 0x04660E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0)
                return -1; /* 0x0466E6 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)
            wr16(m, a4 + 0x140u, 1u);
    }

draw:
    r->a[0] = 0x000C144Au;                         /* 0x046636 */
    r->d[3] = 0x2Au;                               /* 0x04663C */
    if (rd32(m, a4 + 0x150u) != 0u)                /* 0x04663E */
        r->d[3] = 0x30u;                           /* 0x046644 */
    w = rd16(m, a4 + 0x140u);                      /* 0x046646 */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x140u, w);
        if ((int16_t)w >= 0)
            r->d[3] = 2u;
    }
    r->d[5] = rd8(m, a4 + 0x142u) != 0u ? 1u : 0u; /* 0x046654..0x04665C */
    r->d[2] = rd32(m, a4 + 0x150u);                /* 0x04665E */
    if (r->d[2] == 0u) {                           /* 0x046662 */
        r->d[0] = rd32(m, a4 + 0x148u);
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x00046670u);              /* 0x04666A jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[0] = rd32(m, a4 + 0x148u);
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x0004667Eu);              /* 0x046678 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]);       /* 0x04667E */
    wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);         /* 0x046684 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x13Au)); /* 0x046688 */
    if ((int16_t)r->d[2] < 0) {                    /* 0x04668C */
        r->a[7] += 4u;                             /* 0x0466BC */
        return 0;
    }

    r->a[0] = a4 + 0x16Cu;                         /* 0x04668E */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u);
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u)
        return Gl_0306E6(m, r);                    /* 0x0466A2 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);   /* 0x0466A8 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);               /* 0x0466AA */
    r->d[3] = set_word(r->d[3], 6u);               /* 0x0466AE */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x143u); /* 0x0466B2 */
    return Gl_030446(m, r);                        /* 0x0466B6 jmp $30446.l */
}

int Gl_046876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x170u) - 1u);     /* 0x046876 subq.w #$1,$170(a4) */
    wr16(m, a4 + 0x170u, w);
    if ((int16_t)w >= 0) {                         /* 0x04687A bpl.w $46514 */
        for (unsigned i = 0; i < 3u; ++i) {        /* 0x046514..0x04652A */
            uint32_t v = rd32(m, a4 + 0x154u + 4u * i);
            v -= (uint32_t)((int32_t)v >> 4);
            wr32(m, a4 + 0x154u + 4u * i, v);
        }
        return shadow_frame(m, r);
    }

    wr32(m, a4 + 0x13Cu, 0x0004688Cu);             /* 0x04687E move.l #$4688c,$13c(a4) */
    wr16(m, a4 + 0x170u, 0xF000u);                 /* 0x046886 move.w #$f000,$170(a4) */
    return Gl_04688C(m, r);                        /* falls into 0x04688C */
}
