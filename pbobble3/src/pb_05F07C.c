/* ROM 0x05F07C: check P1/P2 input bits and state flags at 0x41F826..0x41F830, clearing bit 1 on 0x41F82F/0x41F830 when both are set. */
#include "pb_auto.h"

/* partial 0x05F20A: load 0x413610/0x413410 (or 0x4148D0/0x413510 at 0x05F218), copy A0+0x34/0x36 to 0x41F7B8/0x41F7BA, then stop at data callee 0x14E38A. */
static int pb_05F20A_common(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));   /* 0x05F224 move.w $34(a0), $41f7b8.l */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));   /* 0x05F22C move.w $36(a0), $41f7ba.l */
    /* 0x05F234 jsr $14e38a.l (0x14E38A is ROM data table, not code; no capture reaches it yet, not counted) */
    return -1;
}

static int pb_05F20A(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = 0x00413610u;                          /* 0x05F20A lea.l $413610.l, a4 (no capture reaches it yet, not counted) */
    r->a[0] = 0x00413410u;                          /* 0x05F210 lea.l $413410.l, a0 */
    return pb_05F20A_common(m, r);                  /* 0x05F216 bra.b $5f224 */
}

static int pb_05F218(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = 0x004148D0u;                          /* 0x05F218 lea.l $4148d0.l, a4 (no capture reaches it yet, not counted) */
    r->a[0] = 0x00413510u;                          /* 0x05F21E lea.l $413510.l, a0 */
    return pb_05F20A_common(m, r);
}

int Pb_05F07C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int rc;

    r->a[7] = save_sp;                              /* 0x05F07C movem.l a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);

    if ((rd8(m, 0x00407954u) & 0x40u) != 0u &&      /* 0x05F080..0x05F092 */
        (rd8(m, 0x00407958u) & 0x40u) != 0u) {
        /* 0x05F094..0x05F0C2 (no capture reaches it yet, not counted) */
        if (rd8(m, 0x0041F84Eu) == 1u) {            /* 0x05F094..0x05F09C cmpi.b #$1, $41f84e.l ; bne.b $5f0b2 */
            wr8(m, 0x0041F829u, (uint8_t)(rd8(m, 0x0041F829u) | 0x40u)); /* 0x05F09E bset.b #$6, $41f829.l */
            wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u)); /* 0x05F0A6 bset.b #$0, $41f827.l */
        } else {
            wr8(m, 0x0041F82Au, (uint8_t)(rd8(m, 0x0041F82Au) | 0x40u)); /* 0x05F0B2 bset.b #$6, $41f82a.l */
            wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u)); /* 0x05F0BA bset.b #$0, $41f826.l */
        }
        goto L_05F174;                              /* 0x05F0AE / 0x05F0C2 bra.w $5f174 */
    }

    if (rd16(m, 0x0041F76Cu) == 3u &&               /* 0x05F0C6..0x05F0E2 */
        (rd8(m, 0x00407954u) & 0x20u) != 0u &&
        (rd8(m, 0x00407958u) & 0x20u) != 0u) {
        /* 0x05F0E4 jsr $12df52.l (0x12DF52/0x12DF9E are ROM data tables, not code; no capture reaches it yet, not counted) */
        return -1;
    }

    if ((rd8(m, 0x0041F830u) & 0x02u) != 0u &&      /* 0x05F108..0x05F11A */
        (rd8(m, 0x0041F82Fu) & 0x02u) != 0u) {
        wr8(m, 0x0041F82Fu, (uint8_t)(rd8(m, 0x0041F82Fu) & ~0x02u)); /* 0x05F11C bclr #$1, $41f82f.l */
        wr8(m, 0x0041F830u, (uint8_t)(rd8(m, 0x0041F830u) & ~0x02u)); /* 0x05F124 bclr #$1, $41f830.l */
    }

    if ((rd8(m, 0x0041F82Au) & 0x40u) != 0u) {      /* 0x05F12C..0x05F13E */
        /* 0x05F136 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F826u, (uint8_t)(rd8(m, 0x0041F826u) | 0x01u)); /* 0x05F136 bset.b #$0, $41f826.l */
        goto L_05F174;                              /* 0x05F13E bra.b $5f174 */
    }
    if ((rd8(m, 0x0041F829u) & 0x40u) != 0u) {      /* 0x05F140..0x05F152 */
        /* 0x05F14A (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) | 0x01u)); /* 0x05F14A bset.b #$0, $41f827.l */
        goto L_05F174;                              /* 0x05F152 bra.b $5f174 */
    }
    if ((rd8(m, 0x0041F826u) & 0x01u) != 0u) {      /* 0x05F154..0x05F174 */
        /* 0x05F16C (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F827u, (uint8_t)(rd8(m, 0x0041F827u) & ~0x01u)); /* 0x05F16C bclr.b #$0, $41f827.l */
        goto L_05F174;
    }
    if ((rd8(m, 0x0041F827u) & 0x01u) != 0u) {      /* 0x05F15E..0x05F166 */
        goto L_05F174;
    }

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x05F1F8 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x05F1FC rts */
    return 0;

L_05F174:
    /* 0x05F174..0x05F1F6 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0005F178u);                   /* 0x05F174 bsr.w $5f20a */
    rc = pb_05F20A(m, r);
    if (rc < 0) {
        return rc;
    }
    push_long(m, r, 0x0005F17Cu);                   /* 0x05F178 bsr.w $5f218 */
    rc = pb_05F218(m, r);
    if (rc < 0) {
        return rc;
    }
    wr8(m, 0x0040AF6Bu, 0u);                        /* 0x05F17C clr.b $40af6b.l */
    wr16(m, 0x0041F772u, 6u);                       /* 0x05F182 move.w #$6, $41f772.l */
    return -1;                                      /* 0x05F18A jsr $12df52.l (ROM data table) */
}
