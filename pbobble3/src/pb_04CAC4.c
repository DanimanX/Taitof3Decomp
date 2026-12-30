/* ROM 0x04CAC4: resolve two-level pointer table at A0[D1][D0], clear A5+0x2F25/0x2F26 via 0x04CC56, and run entry/mask callbacks. */
#include "pb_auto.h"

/* partial 0x04CC56: clear flags A5+0x2F25 and A5+0x2F26 and stop before negative-word opcode stream. */
static int sub_04CC56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2F25u, 0u);                       /* 0x04CC56 sf.b $2f25(a5) */
    wr8(m, a5 + 0x2F26u, 0u);                       /* 0x04CC5A sf.b $2f26(a5) */

    if ((int16_t)rd16(m, r->a[0]) < 0) {            /* 0x04CC5E..0x04CC60 tst.w (a0) ; bpl.b $4cc70 */
        /* 0x04CC62..0x04CC6E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x04CC70 rts */
    return 0;
}

int Pb_04CAC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint16_t cnt;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CAC4 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, d3);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, a0);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04CAC8..0x04CACC tst.b $2f6a(a5) ; beq.b $4cad2 */
        d0 = 0xFFFFFFFFu;                           /* 0x04CACE moveq #$ff, d0 */
        d1 = 3u;                                    /* 0x04CAD0 moveq #$3, d1 */
    }

    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 4)); /* 0x04CAD2 movea.l (a0, d1.w*4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x04CAD6 movea.l (a0, d0.w*4), a0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;

    push_long(m, r, 0x0004CADEu);                   /* 0x04CADA bsr.w $4cc56 */
    rc = sub_04CC56(m, r);
    if (rc < 0) {
        return rc;
    }

    if (rd32(m, r->a[0]) != 0u) {                   /* 0x04CADE..0x04CAE0 tst.l (a0) ; beq.b $4caf4 */
        /* 0x04CAE2..0x04CAF2 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = 0x0012E4AEu;                          /* 0x04CAF4 lea.l $12e4ae.l, a0 */
    cnt = 3u;                                       /* 0x04CAFA moveq #$3, d0 */
    for (;;) {
        if ((d3 & (1u << (cnt & 31u))) != 0u) {     /* 0x04CAFC..0x04CAFE btst.l d0, d3 ; beq.b $4cb04 */
            /* 0x04CB00 (no capture reaches it yet, not counted) */
            return -1;
        }
        if (cnt == 0u) {                            /* 0x04CB04 dbra d0, $4cafc */
            break;
        }
        cnt--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CB08 movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x04CB0C rts */
    return 0;
}
