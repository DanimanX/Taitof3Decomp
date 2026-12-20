/* ROM 0x061E3C: step screen-layer script slot 0 (0x4166A6) via 0x05DBD6 with D0 = 0x00008000. */
#include "kk_auto.h"

/* ROM 0x0024D6: clear tilemap layer 0x610000 (0x1000 bytes) via Kk_001FC4 and fill 0x62A000 (0x200 bytes) with 0x003F via Kk_001FC6. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* 0x0024FE (no capture reaches it yet, not counted): clear tilemap layer 0x611000 and fill 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002510u);
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }

    r->a[0] = 0x0062A200u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    return Kk_001FC6(m, r);
}

/* ROM 0x05EDCE: load tilemap descriptor D0.b from table 0x05E70E, optionally clearing target layer, and decompress via Kk_003FBE/Kk_003F94. */
static int sKk_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, layer;
    uint32_t a0, a1, a2;

    r->a[7] = sp - 12u;                                            /* 0x05EDCE movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->d[1] = r->d[0];                                             /* 0x05EDD2 move.l d0, d1 */
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 4);                    /* 0x05EDD4 lsl.w #4, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = 0x0005E70Eu + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x05EDD6 lea.l $5e70e(pc, d0.w), a0 */
    r->a[0] = a0;

    layer = rd16(m, a0);                                           /* 0x05EDDC..0x05EDF4 */
    if (layer == 0u) {
        a1 = 0x00610000u;                                          /* 0x05EE08 */
        a2 = 0x000024D6u;                                          /* 0x05EE0E */
    } else if (layer == 1u) {
        /* 0x05EE18 (no capture reaches it yet, not counted) */
        a1 = 0x00611000u;
        a2 = 0x000024FEu;
    } else if (layer == 2u) {
        /* 0x05EE28 (no capture reaches it yet, not counted) */
        a1 = 0x00612000u;
        a2 = 0x00002526u;
    } else {
        /* 0x05EDF8 (no capture reaches it yet, not counted) */
        a1 = 0x00613000u;
        a2 = 0x00002578u;
    }
    r->a[1] = a1;
    r->a[2] = a2;

    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x05EE34 swap d1 */
    if ((int16_t)(r->d[1] & 0xFFFFu) >= 0) {                       /* 0x05EE36..0x05EE38 tst.w d1 ; bmi.w $5ee46 */
        r->a[7] -= 8u;                                             /* 0x05EE3C movem.l a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->a[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);
        push_long(m, r, 0x0005EE42u);                              /* 0x05EE40 jsr (a2) */
        if (a2 == 0x000024D6u) {
            if (sKk_0024D6(m, r) < 0) {
                return -1;
            }
        } else if (a2 == 0x000024FEu) {
            if (sKk_0024FE(m, r) < 0) {
                return -1;
            }
        } else {
            return -1;
        }
        r->a[0] = rd32(m, r->a[7] + 0u);                           /* 0x05EE42 movem.l (a7)+, a0-a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 = r->a[0];
        a1 = r->a[1];
    }

    push_word(m, r, rd16(m, a0 + 2u));                             /* 0x05EE46..0x05EE4A */
    d0w = rd16(m, a0 + 4u);                                        /* 0x05EE4C..0x05EE4E */
    a1 = (uint32_t)((int32_t)a1 + (int32_t)(int16_t)d0w);          /* 0x05EE52 adda.w d0, a1 */
    r->a[1] = a1;
    push_long(m, r, a1);                                           /* 0x05EE54 move.l a1, -(a7) */
    r->d[0] = rd32(m, a0 + 6u);                                    /* 0x05EE56 move.l $6(a0), d0 */
    push_long(m, r, r->d[0]);                                      /* 0x05EE5A move.l d0, -(a7) */

    if ((int32_t)rd32(m, a0 + 0x0Au) < 0) {                        /* 0x05EE5C..0x05EE60 tst.l $a(a0) ; bmi.w $5ee74 */
        /* 0x05EE74 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0005EE7Au);
        if (Kk_003F94(m, r) < 0) {
            return -1;
        }
    } else {
        push_long(m, r, 0x0005EE6Au);                              /* 0x05EE64 jsr $3fbe.l */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 10u;                                                /* 0x05EE6A lea.l $a(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05EE6E movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x05EE72 rts */
    return 0;
}

/* ROM 0x05DBD6: advance tilemap script slot (D0[17:16]) from table 0x05DE60 and run tilemap commands. */
static int sKk_05DBD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t slot, w, cmd_hi;
    uint32_t a0, a1;

    r->a[7] = sp - 24u;                                            /* 0x05DBD6 movem.l d1-d3/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DBDA..0x05DBDC tst.l d0 ; bmi.w $5dcb8 */
        return -1;                                                 /* 0x05DCB8 (no capture reaches it yet, not counted) */
    }

    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x05DBEA swap d0 */
    slot = (uint16_t)((r->d[0] & 3u) << 2);                        /* 0x05DBEC..0x05DBF2 */
    r->d[0] = set_word(r->d[0], slot);
    a0 = rd32(m, 0x0005DE60u + (uint32_t)(int32_t)(int16_t)slot);  /* 0x05DBF4..0x05DBF8 */
    r->a[0] = a0;

    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x05DBFC..0x05DBFE tst.l (a0) ; bmi.b $5dbe4 */
        goto done;
    }

    a1 = rd32(m, a0 + 4u);                                         /* 0x05DC00 movea.l $4(a0), a1 */
    r->a[1] = a1;
    w = rd16(m, a1);                                               /* 0x05DC04 move.w (a1), d0 */
    r->d[0] = set_word(r->d[0], w);
    if ((uint8_t)w != rd8(m, a0 + 8u)) {                           /* 0x05DC06..0x05DC0A cmp.b $8(a0), d0 ; beq.w $5dc16 */
        /* 0x05DC0E (no capture reaches it yet, not counted) */
        wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) + 1u));
        goto done;
    }

    cmd_hi = rd16(m, a1 + 2u) & 0xFF00u;                           /* 0x05DC16..0x05DC1A */
    r->d[0] = set_word(r->d[0], cmd_hi);
    if ((int16_t)cmd_hi > 0) {                                     /* 0x05DC1E..0x05DC28 */
        /* 0x05DC2C (no capture reaches it yet, not counted) */
        if (cmd_hi == 0x0100u) {
            push_long(m, r, 0x0005DC46u);
            if (sKk_0024FE(m, r) < 0) {
                return -1;
            }
        } else {
            push_long(m, r, 0x0005DC50u);
            if (sKk_0024D6(m, r) < 0) {
                return -1;
            }
        }
    } else {
        uint16_t cmd_lo = rd16(m, a1 + 2u) & 0x00FFu;
        uint32_t d0 = (cmd_hi & 0x8000u) ? 0u : 0x80000000u;       /* 0x05DC5A (0x05DC54 unreached) */
        d0 = set_word(d0, cmd_hi);                                 /* 0x05DC60..0x05DC64 */
        d0 = (d0 >> 16) | (d0 << 16);                              /* 0x05DC68 swap d0 */
        r->d[0] = set_word(d0, cmd_lo);                            /* 0x05DC6A..0x05DC6E */
        push_long(m, r, 0x0005DC76u);                              /* 0x05DC72 jsr $5edce(pc) */
        if (sKk_05EDCE(m, r) < 0) {
            return -1;
        }
    }

    wr8(m, a0 + 8u, 0u);                                           /* 0x05DC76 move.b #0, $8(a0) */
    a1 = rd32(m, a0 + 4u) + 4u;                                    /* 0x05DC7C..0x05DC80 */
    r->a[1] = a1;
    wr32(m, a0 + 4u, a1);                                          /* 0x05DC82 move.l a1, $4(a0) */
    if ((int16_t)rd16(m, a1) < 0) {                                /* 0x05DC86..0x05DC88 tst.w (a1) ; bpl.w $5dcb2 */
        /* 0x05DC8C (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a0 + 9u) < 0) {
            wr32(m, a0 + 4u, rd32(m, a0));
            r->d[0] = set_word(r->d[0], 0xFFFFu);
        } else {
            wr32(m, a0, 0xFFFFFFFFu);
            r->d[0] = set_word(r->d[0], 0xFFF7u);
        }
    } else {
        r->d[0] = 0u;                                              /* 0x05DCB2 moveq #0, d0 */
    }

done:
    r->d[1] = rd32(m, r->a[7] + 0u);                               /* 0x05DBE4 movem.l (a7)+, d1-d3/a0-a2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x05DBE8 rts */
    return 0;
}

int Kk_061E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x061E3C movem.l d0, -(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[0] = 0x00008000u;                                         /* 0x061E40 move.l #$8000, d0 */
    push_long(m, r, 0x00061E4Cu);                                  /* 0x061E46 jsr $5dbd6.l */
    if (sKk_05DBD6(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061E4C movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                                             /* 0x061E50 rts */
    return 0;
}
