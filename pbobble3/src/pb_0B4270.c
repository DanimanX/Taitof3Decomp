/* partial 0x0B4270: probe hex neighbors ({5,3,0,2,1} if 0x41F82B!=0 else {3,5,2,0,1}) around grid slot A1 via 0x0B1494 until an empty slot is found, then store slot in 0x41F694 and update angle flag 0x41F857 at 0x0B4346. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute grid slot address A1 = A4 + ((D2.b * width + D1.b) << 4). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)(int16_t)(int8_t)r->d[1];  /* 0x0B4CC2 ext.w d1 */
    uint16_t d2w = (uint16_t)(int16_t)(int8_t)r->d[2];  /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);        /* 0x0B4CC6..0x0B4CC8 */
    uint32_t prod;

    push_long(m, r, r->d[5]);                           /* 0x0B4CBE movem.l d5,-(a7) */
    prod = (uint32_t)d2w * d5;                          /* 0x0B4CCE mulu.w d5,d2 */
    d2w = (uint16_t)(prod + d1w);                       /* 0x0B4CD0 add.w d1,d2 */
    d2w = (uint16_t)(d2w << 4);                         /* 0x0B4CD2 lsl.w #4,d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(prod, d2w);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)d2w; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                         /* 0x0B4CD8 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor slot A2 of grid cell A1 in hex direction D0.b; returns color in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t d0w;
    uint8_t d1b, d2b;
    int odd_parity;

    r->a[7] -= 12u;                                     /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B1498..0x0B14B2 */
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) != 0u);
    } else {
        odd_parity = ((rd8(m, a1 + 5u) & 0x01u) == 0u);
    }
    a2 = odd_parity ? 0x000B1500u : 0x000B150Cu;        /* 0x0B14B4..0x0B14BC */

    d0w = (uint16_t)(int16_t)(int8_t)r->d[0];           /* 0x0B14C2 ext.w d0 */
    d1b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(d0w * 2));
    d2b = rd8(m, a2 + 1u + (uint32_t)(int32_t)(int16_t)(d0w * 2));
    d1b = (uint8_t)(d1b + rd8(m, a1 + 4u));
    d2b = (uint8_t)(d2b + rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if (d2b >= 0x0Fu || (d2b & 0x80u) != 0u || (d1b & 0x80u) != 0u || d1b >= rd8(m, 0x0041F828u)) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
        r->a[2] = a2;
    } else {
        push_long(m, r, 0x000B14EEu);
        sub_0B4CBE(m, r);
        a2 = r->a[1];
        r->a[2] = a2;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 2u);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B4346 (shared tail of 0x0B4114..0x0B433E; not counted as full 0x0B4346) */
static int tail_0B4346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t mode, val, flag;

    if ((rd8(m, a2) & 0x80u) != 0u) {               /* 0x0B4346 btst.b #$7, (a2) ; bne.b $b4346 */
        return -1;
    }

    wr32(m, 0x0041F694u, a2);                       /* 0x0B434C move.l a2, $41f694.l */
    mode = rd8(m, 0x0041F82Eu);                     /* 0x0B4352..0x0B4382 */
    val = rd8(m, 0x0041F855u);

    switch (mode) {
    case 0u:
        flag = (val >= 0x2Au) ? 1u : 0u;            /* 0x0B4390 */
        break;
    case 1u:
        flag = (rd8(m, 0x0041F82Bu) != 0u) ? 1u : 0u; /* 0x0B439C..0x0B43BA */
        break;
    case 2u:
        flag = (val >= 0xD6u) ? 1u : 0u;            /* 0x0B43BC */
        break;
    case 3u:
        flag = (val >= 0xAAu) ? 1u : 0u;            /* 0x0B43C8 */
        break;
    case 4u:
        flag = (val >= 0x80u) ? 1u : 0u;            /* 0x0B43D4 */
        break;
    default:
        flag = (val >= 0x56u) ? 1u : 0u;            /* 0x0B4384 */
        break;
    }

    wr8(m, 0x0041F857u, flag);                      /* 0x0B43DE / 0x0B43E8 */
    r->a[7] += 4u;                                  /* 0x0B43EE rts */
    return 0;
}

int Pb_0B4270(const f3mem_t *m, f3regs_t *r)
{
    static const uint8_t dirs_nz[5] = { 5u, 3u, 0u, 2u, 1u };
    static const uint32_t rets_nz[5] = {
        0x000B4282u, 0x000B4290u, 0x000B429Eu, 0x000B42ACu, 0x000B42BAu
    };
    static const uint8_t dirs_z[5] = { 3u, 5u, 2u, 0u, 1u };
    static const uint32_t rets_z[5] = {
        0x000B42C6u, 0x000B42D4u, 0x000B42E2u, 0x000B42F0u, 0x000B42FEu
    };
    const uint8_t *dirs;
    const uint32_t *rets;
    int i;

    if (rd8(m, 0x0041F82Bu) != 0u) {                /* 0x0B4270..0x0B4276 tst.b $41f82b.l ; beq.w $b42be */
        dirs = dirs_nz;
        rets = rets_nz;
    } else {
        dirs = dirs_z;
        rets = rets_z;
    }

    for (i = 0; i < 5; i++) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dirs[i];
        push_long(m, r, rets[i]);
        if (sub_0B1494(m, r) < 0) {
            return -1;
        }
        if (i < 4 && (uint8_t)r->d[1] == 0u) {
            break;
        }
    }

    return tail_0B4346(m, r);
}
