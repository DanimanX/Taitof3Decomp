/* ROM 0x083042: Position and advance the indexed boss effect. */
#include "gl_auto.h"

/* ROM 0x0835AA: Advance the effect timer and queue its animation sprites. */
static int advance_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t timer, frame, index;
    uint32_t sp;

    if (rd8(m, a5 - 0x34EFu) == 0u ||  /* 0x0835AA, 0x0835AE */
        rd8(m, a5 - 0x5CE4u) != 0u)    /* 0x0835B0, 0x0835B4 */
        goto done;

    timer = rd16(m, a3);                /* 0x0835B6 */
    if ((int16_t)timer < 0)             /* 0x0835B8 */
        goto done;
    timer--;
    wr16(m, a3, timer);                 /* 0x0835BA */
    if ((int16_t)timer < 0)             /* 0x0835BC */
        goto done;

    r->d[3] = set_word(r->d[3], 0x30u); /* 0x0835BE */
    index = timer;                      /* 0x0835C2 */
    if (index > 0x11u)                 /* 0x0835C4, 0x0835C8 */
        index = 0x12u + (index & 1u);   /* 0x0835CA, 0x0835CE */

    r->d[5] = set_word(r->d[5], rd16(m, 0x08363Eu + 2u * index)); /* 0x0835D2 */
    /* 0x0835D6 nop */
    r->a[0] = 0x0C0BB4u;               /* 0x0835D8 */

    /* 0x0835DE movem.l d0-d2,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0835E8u);        /* 0x0835E2 */
    if (Gl_029B76(m, r) != 0)
        return -1;

    /* 0x0835E8 movem.l (a7)+,d0-d2 */
    sp = r->a[7];
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;

    frame = (uint16_t)(rd16(m, a3 + 2u) + 1u);
    wr16(m, a3 + 2u, frame);            /* 0x0835EC */
    if (frame >= 10u) {                 /* 0x0835F0, 0x0835F6 */
        frame = 0;
        wr16(m, a3 + 2u, frame);        /* 0x0835F8 */
    }

    r->d[3] = set_word(r->d[3], 0x30u); /* 0x0835FC */
    r->d[5] = set_word(r->d[5], frame >> 1); /* 0x083600, 0x083604 */
    r->a[0] = 0x0C0BF6u;                /* 0x083606 */
    return Gl_029B76(m, r);             /* 0x08360C */

done:
    r->a[7] += 4u;                     /* 0x083612 */
    return 0;
}

int Gl_083042(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t table;
    uint16_t index;

    if (rd8(m, a4 + 0x96u) != 0u) {    /* 0x083042, 0x083046 */
        r->a[7] += 4u;                 /* 0x083098 (no capture reaches it yet, not counted) */
        return 0;
    }
    if (rd16(m, a5 - 0x5CE4u) != 0u || /* 0x083048, 0x08304C */
        rd8(m, a5 - 0x34EFu) == 0u) {  /* 0x08304E, 0x083052 */
        push_word(m, r, 0x4Fu);         /* 0x083088 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x083092u);     /* 0x08308C (no capture reaches it yet, not counted) */
        if (Gl_0B57D2(m, r) != 0)
            return -1;
        r->a[7] += 2u;                 /* 0x083092 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x96u, 0xFFu);     /* 0x083094 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                 /* 0x083098 (no capture reaches it yet, not counted) */
        return 0;
    }

    index = (uint16_t)(r->d[6] << 3);   /* 0x083054, 0x083056 */
    r->d[3] = set_word(r->d[3], index);
    r->a[0] = 0x083146u;                /* 0x083058 */
    table = r->a[0] + (uint32_t)(int32_t)(int16_t)index;
    r->d[0] = ((uint32_t)(int32_t)(int16_t)rd16(m, table) << 8) +
              rd32(m, a4 + 0x08u);     /* 0x08305C, 0x083064, 0x083068, 0x08306C */
    r->d[1] = ((uint32_t)(int32_t)(int16_t)rd16(m, table + 2u) << 8) +
              rd32(m, a4 + 0x0Cu);     /* 0x083060, 0x083066, 0x08306A, 0x083070 */
    r->d[2] = rd32(m, a4 + 0x10u) - 0x200u; /* 0x083074, 0x083078 */

    push_long(m, r, r->d[6]);           /* 0x08307E */
    push_long(m, r, 0x083084u);         /* 0x083080 */
    if (advance_effect(m, r) != 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);         /* 0x083084 */
    r->a[7] += 8u;                     /* 0x083084, 0x083086 */
    return 0;
}
