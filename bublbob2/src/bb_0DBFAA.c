/* ROM 0x0DBFAA: fly straight, then turn to orbit or switch to the removal animation.
 * Fixed: the prologue's movem.l {D0,D1,A0} save. */
#include "bb_auto.h"

/* ROM 0x0DC37E: load the orbit timer from the round table. */
static void load_orbit_timer(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);     /* 0x0DC37E–0x0DC380 */
    wr16(m, r->a[6] + 0x62u,
         rd16(m, 0x0DC390u + (uint32_t)((int32_t)(int16_t)r->d[0] * 2))); /* 0x0DC384 */
    r->a[7] += 4u;                              /* 0x0DC38E */
}

int Bb_0DBFAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_a0 = r->a[0];
    uint16_t timer;

    push_movem(m, r, 0x0103u);                   /* 0x0DBFAA movem.l {D0,D1,A0},-(a7) */
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 0x40u); /* 0x0DBFAE */
    timer = (uint16_t)(rd16(m, enemy + 0x62u) - 1u);
    wr16(m, enemy + 0x62u, timer);               /* 0x0DBFB4 */
    if (timer & 0x8000u) {                       /* 0x0DBFB8 */
        wr32(m, r->a[4], 0x0DC082u);            /* 0x0DBFBA */
        wr8(m, enemy + 0x64u, rd8(m, enemy + 0x64u) +
            (rd8(m, enemy + 0x65u) ? -0x40 : 0x40)); /* 0x0DBFC0–0x0DBFCE */
        push_long(m, r, 0x0DBFD8u);             /* 0x0DBFD4 */
        load_orbit_timer(m, r);
        goto done;                              /* 0x0DBFD8 */
    }

    r->d[0] = rd8(m, enemy + 0x64u);            /* 0x0DBFDC–0x0DBFDE */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 2u, r->d[0]);            /* 0x0DBFE2 */
    wr16(m, r->a[7], 0x60u);                    /* 0x0DBFE4 */
    push_long(m, r, 0);                         /* 0x0DBFE8 */
    push_long(m, r, 0);                         /* 0x0DBFEE */
    push_long(m, r, 0x0DBFFAu);                 /* 0x0DBFF4 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 4u);            /* 0x0DBFFA */
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0DBFFE */
    r->a[7] += 12u;                             /* 0x0DC000 */
    wr32(m, enemy + 6u, rd32(m, enemy + 6u) + r->d[0]); /* 0x0DC004 */
    wr32(m, enemy + 0xAu, rd32(m, enemy + 0xAu) + r->d[1]); /* 0x0DC008 */
    if (rd8(m, enemy + 3u) & 0x10u) {           /* 0x0DC00C–0x0DC012 */
        wr8(m, enemy + 3u, rd8(m, enemy + 3u) & ~0x10u); /* 0x0DC014 */
        wr16(m, enemy + 0x60u, rd16(m, enemy + 0x60u) - 1u); /* 0x0DC01A */
    }
    if ((int16_t)rd16(m, enemy + 0x60u) <= 5) { /* 0x0DC01E–0x0DC026 */
        wr32(m, r->a[4], 0x0DC356u);            /* 0x0DC028 */
        /* 0x0DC042–0x0DC04E always skip sound when all three tests are false. */
        if (rd8(m, a5 - 0x7E62u) || !rd8(m, a5 + 0x21Cu) ||
            rd8(m, a5 - 0x326Bu) == 2u) {      /* 0x0DC02E–0x0DC040 */
            wr16(m, a5 - 0x32B4u, 0x8Fu);      /* 0x0DC050 */
            r->a[7] -= 2u;
            wr16(m, r->a[7], 0x8Fu);           /* 0x0DC056 */
            push_long(m, r, 0x0DC060u);         /* 0x0DC05A */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                      /* 0x0DC060 */
        }
        r->d[0] = rd8(m, enemy + 0x72u);        /* 0x0DC062–0x0DC064 */
        wr32(m, enemy + 0x26u, rd32(m, 0x0DC3E8u + 4u * r->d[0])); /* 0x0DC068 */
        wr32(m, enemy + 0x2Au, rd32(m, enemy + 0x26u)); /* 0x0DC072 */
        wr32(m, enemy + 0x2Eu, 0);              /* 0x0DC078 */
    }

done:
    r->d[0] = saved_d0;
    r->d[1] = saved_d1;
    r->a[0] = saved_a0;                         /* 0x0DC07C */
    r->a[7] = sp + 4u;                          /* 0x0DC080 */
    return 0;
}
