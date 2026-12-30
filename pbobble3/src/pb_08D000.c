/* ROM 0x08D000: read 12-byte raster-wave descriptor (D0.w, D1.w, D2.l, D3.l) from (A0)+, configure raster state via 0x08D182, and enable A5+0x2F9A. */
#include "pb_auto.h"

/* ROM 0x08D182: initialize raster-wave parameters at A5+0x2F88..0x2F96 and clear phase accumulator A5+0x2F8E. */
static int sub_08D182(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x2F96u, (uint16_t)r->d[0]);       /* 0x08D182 move.w d0, $2f96(a5) */
    wr16(m, a5 + 0x2F88u, (uint16_t)r->d[1]);       /* 0x08D186 move.w d1, $2f88(a5) */
    wr32(m, a5 + 0x2F8Au, r->d[2]);                 /* 0x08D18A move.l d2, $2f8a(a5) */
    wr32(m, a5 + 0x2F92u, r->d[3]);                 /* 0x08D18E move.l d3, $2f92(a5) */
    wr32(m, a5 + 0x2F8Eu, 0u);                      /* 0x08D192 clr.l $2f8e(a5) */
    r->a[7] += 4u;                                  /* 0x08D196 rts */
    return 0;
}

int Pb_08D000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w;
    uint32_t d2, d3;
    int rc;

    r->a[7] = save_sp;                              /* 0x08D000 movem.l d0-d3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);

    d0w = rd16(m, a0);                              /* 0x08D004 move.w (a0)+, d0 */
    d1w = rd16(m, a0 + 2u);                         /* 0x08D006 move.w (a0)+, d1 */
    d2 = rd32(m, a0 + 4u);                          /* 0x08D008 move.l (a0)+, d2 */
    d3 = rd32(m, a0 + 8u);                          /* 0x08D00A move.l (a0)+, d3 */
    r->a[0] = a0 + 12u;

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[3] = d3;

    push_long(m, r, 0x0008D010u);                   /* 0x08D00C bsr.w $8d182 */
    if ((rc = sub_08D182(m, r)) < 0) return rc;
    wr8(m, a5 + 0x2F9Au, 0xFFu);                    /* 0x08D010 st.b $2f9a(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D014 movem.l (a7)+, d0-d3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D018 rts */
    return 0;
}
