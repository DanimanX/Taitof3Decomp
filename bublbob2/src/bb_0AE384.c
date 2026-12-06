/* ROM 0x0AE384: copy the next batch of results into display records
 * and award the player bonus when the batch sequence ends.
 * Fixed (stack check): added movem.l d0-d1 save/restore in h_005FE6. */
#include "bb_auto.h"

/* ROM 0x005FE6: add the results bonus to the player score. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    push_movem(m, r, 0x0003u);                 /* 0x005FE6 movem.l d0-d1,-(a7) */
    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 cmpi.l ; bmi */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 cmp.l ; bmi */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A bne */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 cmp.w ; bmi */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x006038 rts */
}

int Bb_0AE384(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    uint8_t timer = rd8(m, a4 + 0x26u);              /* 0x0AE384–0x0AE38A */
    wr8(m, a4 + 0x26u, (uint8_t)(timer - 1u));
    if (timer != 0u)
        goto out;
    wr8(m, a4 + 0x26u, 0x14u);                      /* 0x0AE38C */
    uint8_t batch = rd8(m, a4 + 0x28u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | batch;      /* 0x0AE392–0x0AE396 */
    uint16_t count = rd8(m, 0x0AE364u + batch);      /* 0x0AE39A–0x0AE39E */

    do {
        uint8_t item = rd8(m, a4 + 0x27u);
        uint32_t player = rd8(m, a4 + 0x29u) & 1u;
        uint32_t index = (item & 0x1Fu) + 16u * player; /* 0x0AE3A2–0x0AE3B4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (player << 4);
        r->d[1] = rd32(m, a5 + 0x6AA8u + 4u * index); /* 0x0AE3B6 */
        uint8_t marker = rd8(m, a5 + 0x6CBCu + index); /* 0x0AE3BC */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | marker;
        uint32_t dest = rd32(m, a4 + 0x2Cu);         /* 0x0AE3C2 */
        r->a[1] = dest;
        wr32(m, dest, r->d[1]);                     /* 0x0AE3C6 */
        wr8(m, dest + 9u, marker);                   /* 0x0AE3C8 */
        wr32(m, a4 + 0x2Cu, dest + 10u);             /* 0x0AE3CC */
        wr8(m, a4 + 0x27u, (uint8_t)(item + 1u));    /* 0x0AE3D4 */
    } while (count-- != 0u);                          /* 0x0AE3D8 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | count;
    batch++;
    wr8(m, a4 + 0x28u, batch);                       /* 0x0AE3DC */
    if ((int8_t)batch < 7)                           /* 0x0AE3E0–0x0AE3E8 */
        goto out;

    uint8_t next = rd8(m, a4 + 0x29u);
    uint32_t player = next & 1u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | player;      /* 0x0AE3EA–0x0AE3EE */
    r->d[4] = (rd8(m, a5 + 0x6CDCu + player) & 0xFu) * 10000u; /* 0x0AE3F2–0x0AE3FE */
    r->a[7] -= 2u;
    wr16(m, r->a[7], (uint16_t)player);              /* 0x0AE406 */
    push_long(m, r, r->d[4]);                        /* 0x0AE408 */
    push_long(m, r, 0x0AE410u);                      /* 0x0AE40A */
    h_005FE6(m, r);
    r->a[7] += 6u;                                  /* 0x0AE410 */

    for (;;) {
        next++;
        wr8(m, a4 + 0x29u, next);                    /* 0x0AE414 */
        if ((int8_t)next > 1) {                      /* 0x0AE418–0x0AE41E */
            wr16(m, a4 + 0x26u, 0x01E0u);          /* 0x0AE422 */
            wr8(m, a4 + 0x24u, 0x4Eu);              /* 0x0AE428 */
            goto out;
        }
        /* 0x0AE32C: initialize the next player display. */
        wr16(m, a4 + 0x26u, 0x1400u);              /* 0x0AE32C */
        player = next & 1u;
        r->d[4] = player;                           /* 0x0AE332–0x0AE336 */
        if (rd8(m, a5 + 0x6CB4u + player) != 2u)     /* 0x0AE33C–0x0AE344 */
            continue;
        r->d[4] = rd16(m, 0x0AE198u + 2u * player); /* 0x0AE348 */
        r->a[1] = a5 - 0x107Au + r->d[4];           /* 0x0AE34E–0x0AE352 */
        wr32(m, a4 + 0x2Cu, r->a[1]);               /* 0x0AE354 */
        wr8(m, a4 + 0x28u, 0u);                     /* 0x0AE358 */
        wr8(m, a4 + 0x24u, 0x4Du);                  /* 0x0AE35C */
        goto out;                                   /* 0x0AE362 */
    }
out:
    r->a[7] += 4u;                                      /* 0x0AE38A/0x0AE3E8/0x0AE42E */
    return 0;
}
