/* ROM 0x0835AA: Advance the effect timer and queue its animation sprites. */
#include "gl_auto.h"

int Gl_0835AA(const f3mem_t *m, f3regs_t *r)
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
    r->a[7] += 4u;                     /* 0x083612 (no capture reaches it yet, not counted) */
    return 0;
}
