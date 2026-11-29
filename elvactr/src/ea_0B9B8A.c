/* ROM 0x0B9B8A: walk the room-transition cursor at A5-0x866 (0x40779A) through
 * ROM records of 0x10 bytes, selected by the mode word at A5-0x6104 (0x401EFC):
 *
 *   0B9B8A  movea.l A5-0x866,A0      cursor = *(long *)0x40779A
 *   0B9B8E  move.w  A5-0x6104,D0      0..5 selects one of three scanners
 *   0B9B92  jmp     ([0x0B9B9A,PC,D0.w*4])
 *
 *   0B9B9A  .long 0B9BB2,0B9BB8,0B9BBE,0B9BBE,0B9BBE,0B9BBE
 *
 *   0B9BB2  bsr 0B9BC8 ; bra 0B9BC2            mode 0
 *   0B9BB8  bsr 0B9BE4 ; bra 0B9BC2            mode 1
 *   0B9BBE  bsr 0B9C20                         modes 2..5
 *   0B9BC2  move.l A0,A5-0x866 ; rts           store the advanced cursor
 *
 *   0B9BC8  D0 = w(A5+0x1BC6)+0xE0             scan up: while D0 >= w(A0+4)
 *   0B9BD0  cmp.w $4(A0),D0 ; blt 0B9BE2         A0 += 0x10, flag = -1
 *   0B9BDA  move.w #-1,A5-0x862 ; bra 0B9BD0
 *
 *   0B9BE4  D0 = w(A5+0x1BC6)+0xA8             mode 1: two-condition scan
 *   0B9BEC  cmp.w $4(A0),D0 ; bgt 0B9C1A        advance while D0 <= w(A0+4)
 *   0B9BF2  A0 += 0x10 ; flag = -1 ; bra 0B9BEC
 *   0B9BFE  D1 = w(A5+0x1BC4)-w(A0+4)
 *   0B9C06  cmp2.w [0B9C1C]=[0,0x140],D1 ; bgt 0B9C1A   exit on GT
 *   0B9C0E  A0 += 0x10 ; flag = -1 ; bra 0B9BEC
 *
 *   0B9C20  D0 = w(A5+0x1BAC)                  mode 2..5: while D0 > w(A0)
 *   0B9C24  cmp.w (A0),D0 ; ble 0B9C34           A0 += 0x10, flag = -1
 *   0B9C2C  move.w #-1,A5-0x862 ; bra 0B9C20
 *
 * Every advance stores 0xFFFF into the "cursor moved" word at A5-0x862
 * (0x40779E). The bsr targets all end in a bare rts; their return addresses
 * live below the entry SP (the harness skips that window), so they are called
 * directly. Only A0, D0 (and D1 on mode 1) change besides that memory. */
#include "ea_auto.h"

/* cmp2.w (the 68020 CHK2/CMP2 family) followed by bgt: the bounds pair {lo,hi}
 * is two words at the effective address and the instruction leaves N/V alone,
 * taking them from the preceding SUB. MAME's core keeps an inverted not_z flag
 * and sets Z when the value EQUALS a bound, so `bgt` (Z clear && N==V) is
 *   - taken  when the truncated SUB result is positive without overflow, or
 *            overflows the positive way (result wraps to a negative 16-bit
 *            value), and the value is not exactly one of the two bounds;
 *   - not taken when the result is negative, or overflows negatively, or sits
 *            exactly on a bound.  `diff` is the exact 32-bit SUB difference. */
static int cmp2_w_bgt(const f3mem_t *m, uint32_t addr, int32_t diff)
{
    int16_t v = (int16_t)diff;
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);
    int z_set = (v == lo || v == hi);
    int n = (v < 0);
    int vf = (diff < -32768 || diff > 32767);

    return !z_set && n == vf;
}

/* ROM 0x0B9BC8: advance while D0 = w(A5+0x1BC6)+0xE0 is >= the record word. */
static void s_0B9BC8(const f3mem_t *m, uint32_t a5, uint32_t *pa0, uint16_t *pd0)
{
    uint32_t a0 = *pa0;
    uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x00E0u);

    while ((int16_t)d0 >= (int16_t)rd16(m, a0 + 0x0004u)) {   /* 0x0B9BD0 */
        a0 += 0x10u;                                          /* 0x0B9BD6 */
        wr16(m, a5 - 0x0862u, 0xFFFFu);                       /* 0x0B9BDA */
    }
    *pa0 = a0;
    *pd0 = d0;
}

/* ROM 0x0B9BE4: advance while D0 = w(A5+0x1BC6)+0xA8 is <= the record word,
 * then keep going while D1 = w(A5+0x1BC4)-w(A0+4) is not on the cmp2 bounds. */
static void s_0B9BE4(const f3mem_t *m, uint32_t a5, uint32_t *pa0, uint16_t *pd0,
                     uint16_t *pd1)
{
    uint32_t a0 = *pa0;
    uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x00A8u);
    uint16_t d1 = *pd1;

    for (;;) {
        if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x0004u)) {   /* 0x0B9BEC */
            int16_t w = (int16_t)rd16(m, a5 + 0x1BC4u);
            int16_t y = (int16_t)rd16(m, a0 + 0x0004u);
            int32_t diff = (int32_t)w - (int32_t)y;

            d1 = (uint16_t)diff;                              /* 0x0B9BFE sub.w */
            if (cmp2_w_bgt(m, 0x0B9C1Cu, diff))               /* 0x0B9C06 */
                break;
        }
        a0 += 0x10u;                                          /* 0x0B9BF2/0x0B9C0E */
        wr16(m, a5 - 0x0862u, 0xFFFFu);
    }
    *pa0 = a0;
    *pd0 = d0;
    *pd1 = d1;
}

/* ROM 0x0B9C20: advance while D0 = w(A5+0x1BAC) is greater than the record. */
static void s_0B9C20(const f3mem_t *m, uint32_t a5, uint32_t *pa0, uint16_t *pd0)
{
    uint32_t a0 = *pa0;
    uint16_t d0 = rd16(m, a5 + 0x1BACu);

    while ((int16_t)d0 > (int16_t)rd16(m, a0)) {              /* 0x0B9C24 */
        a0 += 0x10u;                                          /* 0x0B9C28 */
        wr16(m, a5 - 0x0862u, 0xFFFFu);                       /* 0x0B9C2C */
    }
    *pa0 = a0;
    *pd0 = d0;
}

int Ea_0B9B8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x0866u);                      /* 0x0B9B8A */
    uint16_t d0 = rd16(m, a5 - 0x6104u);                      /* 0x0B9B8E */
    uint16_t d1 = (uint16_t)r->d[1];

    switch ((int16_t)d0) {                                    /* 0x0B9B92 */
    case 0:
        s_0B9BC8(m, a5, &a0, &d0);                            /* 0x0B9BB2 */
        break;
    case 1:
        s_0B9BE4(m, a5, &a0, &d0, &d1);                       /* 0x0B9BB8 */
        break;
    case 2: case 3: case 4: case 5:
        s_0B9C20(m, a5, &a0, &d0);                            /* 0x0B9BBE */
        break;
    default:
        break;                                                /* not reachable in game */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    wr32(m, a5 - 0x0866u, a0);                                /* 0x0B9BC2 */
    r->a[7] += 4u;                                            /* 0x0B9BC6 rts */
    return 0;
}
