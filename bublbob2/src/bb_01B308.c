/* ROM 0x01B308: set enemy action SP+4 (word) of object SP+6: +0x30 = action,
 * script +0x26 = (*(+0x22))[action] (the walk scripts 0x01A260/0x01A378 are
 * replaced through 0x018554 by the table for the enemy's direction and
 * speed), restarted (+0x2A, timer +0x2E = 0). d0/a0/a6 saved and restored. */
#include "bb_auto.h"

/* ROM 0x018554: walk script from the table 0x018590 row (+0x6E + +0x66) * 32,
 * column = the speed byte A5+0x266+(+0x7A) */
void Bb_018554_walk(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0;
    uint16_t d0;

    d0 = (uint16_t)((uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u)) << 5); /* 0x018558-0x018560 */
    a0 = 0x00018590u + (uint32_t)(int32_t)(int16_t)d0; /* 0x018562 */
    d0 = rd8(m, r->a[5] + 0x266u + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x7Au)); /* 0x01856A-0x018574 */
    wr32(m, a6 + 0x26u, rd32(m, a0 + (uint32_t)d0 * 4u)); /* 0x018578 */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x01857E */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x018584 */
    r->a[7] += 4u;                             /* 0x01858A movem.l (a7)+,d0/a0 ; rts */
}

int Bb_01B308(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = rd32(m, sp + 6u), a0, s;
    uint16_t d0 = rd16(m, sp + 4u);
    uint32_t sv0 = r->d[0], sva0 = r->a[0], sva6 = r->a[6];

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sva0); wr32(m, sp - 4u, sva6); /* 0x01B308 movem.l d0/a0/a6,-(a7) */
    r->a[7] = sp - 12u;
    wr16(m, a6 + 0x30u, d0);                   /* 0x01B314 */
    a0 = rd32(m, a6 + 0x22u);                  /* 0x01B318 */
    s = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    wr32(m, a6 + 0x26u, s);                    /* 0x01B31C */
    if (s == 0x0001A260u || s == 0x0001A378u) { /* 0x01B322 / 0x01B32C */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; r->a[0] = a0; r->a[6] = a6;
        wr32(m, r->a[7] - 8u, r->d[0]);        /* 0x018554 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] - 4u, a0);
        push_long(m, r, 0x0001B33Cu);          /* 0x01B336 jsr 0x018554 */
        Bb_018554_walk(m, r);
    }
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));  /* 0x01B33C */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x01B342 */
    r->d[0] = sv0; r->a[0] = sva0; r->a[6] = sva6; /* 0x01B348 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01B34C rts */
    return 0;
}
