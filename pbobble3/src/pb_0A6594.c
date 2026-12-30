/* ROM 0x0A6594: per-frame top-level game tick (sound updates, challenger join, overlay, mode/state dispatch). */
#include "pb_auto.h"

/* ROM 0x0021AA: send 2-byte status record via serial ring buffer. */
static int sPb_0021AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t old_a6 = r->a[6];
    uint32_t a6;
    uint8_t d0b;
    int16_t d0s;
    int rc;

    push_long(m, r, old_a6);                        /* 0x0021AA link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;
    d0b = (uint8_t)(rd8(m, a6 + 8u) | 0xB0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[7] -= 2u;
    wr8(m, r->a[7], d0b);
    push_long(m, r, 0x000021BCu);
    rc = Pb_002488(m, r); if (rc < 0) return rc;
    r->a[7] += 2u;

    d0s = (int16_t)rd16(m, a6 + 10u);
    r->d[0] = (uint32_t)(int32_t)d0s;
    push_word(m, r, 2u);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000021CEu);
    rc = Pb_00242E(m, r); if (rc < 0) return rc;
    r->a[7] += 6u;

    r->a[7] -= 2u;
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000021D8u);
    rc = Pb_002488(m, r); if (rc < 0) return rc;
    r->a[7] += 2u;

    r->a[7] = a6;                                   /* 0x0021DA unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                  /* unlk +4, rts +4 */
    return 0;
}

/* partial 0x0A65FC: update BGM/track request words 0x41F7F2/0x41F7F4. */
static int sPb_0A65FC(const f3mem_t *m, f3regs_t *r)
{
    int16_t req = (int16_t)rd16(m, 0x0041F7F2u);

    if (req < 0) {                                  /* 0x0A65FC..0x0A6602 */
        /* 0x0A6642..0x0A6678 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)req);     /* 0x0A6604 */
    if ((uint16_t)req != rd16(m, 0x0041F7F4u)) {    /* 0x0A660A */
        /* 0x0A6612..0x0A6638 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x0A6640 rts */
    return 0;
}

/* ROM 0x0A69CA: poll P1/P2 start buttons into 0x41F861. */
static int sPb_0A69CA(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x0041F861u, 0u);                        /* 0x0A69CA */
    if ((rd8(m, 0x00407955u) & 0x80u) != 0u) {      /* 0x0A69D0 */
        wr8(m, 0x0041F861u, 1u);
    }
    if ((rd8(m, 0x00407959u) & 0x80u) != 0u) {      /* 0x0A69E2 */
        wr8(m, 0x0041F861u, 2u);
    }
    r->a[7] += 4u;                                  /* 0x0A69F4 rts */
    return 0;
}

static int emit_join_record(const f3mem_t *m, f3regs_t *r, uint8_t side, uint32_t msg_addr,
                            uint32_t ret1, uint32_t ret2)
{
    uint16_t d0w;
    int rc;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    d0w = rd16(m, 0x0041F776u);
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret1);
    rc = sPb_0021AA(m, r); if (rc < 0) return rc;
    r->a[7] += 4u;

    r->a[1] = msg_addr;
    push_long(m, r, msg_addr);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret2);
    rc = Pb_0022C4(m, r); if (rc < 0) return rc;
    r->a[7] += 6u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    return 0;
}

/* ROM 0x0A667A: check for 2P challenger join during 1P/demo play. */
static int sPb_0A667A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    wr8(m, 0x0041F861u, 0u);                        /* 0x0A667A */
    if (rd8(m, 0x0040796Au) == 0u || state == 0x0Au || rd8(m, 0x0040796Fu) == 0u) {
        /* 0x0A6680..0x0A6736 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (mode == 1u) {
        if ((rd8(m, 0x0041F83Fu) & 0x20u) != 0u || (rd8(m, 0x0041F840u) & 0x20u) != 0u) {
            wr8(m, 0x0040AFCAu, 0u);
            r->a[7] += 4u;
            return 0;
        }
    } else if (mode != 3u) {
        /* 0x0A66BC..0x0A66C6 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (state != 1u && state != 2u) {
        /* 0x0A66E2..0x0A66F4 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x000A66FCu);                   /* 0x0A66F6 jsr $8d798.l */
    rc = Pb_08D798(m, r); if (rc < 0) return rc;
    if (rd8(m, 0x0040AFCAu) != 0u) {
        push_long(m, r, 0x000A6708u);               /* 0x0A6704 bsr.w $a69ca */
        rc = sPb_0A69CA(m, r); if (rc < 0) return rc;
        if (rd8(m, 0x0041F85Eu) == 3u) {
            wr8(m, 0x0040AFCAu, 0u);
            r->a[7] += 4u;
            return 0;
        }
        if (rd8(m, 0x0041F85Eu) == 1u && mode == 1u && rd8(m, 0x0041F861u) == 2u) {
            rc = emit_join_record(m, r, 1u, 0x000A69C0u, 0x000A6770u, 0x000A6784u);
            if (rc < 0) return rc;
            /* 0x0A678A..0x0A68B8 (no capture reaches it yet, not counted) */
            return -1;
        } else if (rd8(m, 0x0041F85Eu) != 1u && rd8(m, 0x0041F85Eu) != 2u) {
            wr8(m, 0x0040AFCAu, 0u);
            r->a[7] += 4u;
            return 0;
        } else if (rd8(m, 0x0041F861u) != 0u) {
            /* 0x0A68BC..0x0A69B2 (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A6712 */
    r->a[7] += 4u;                                  /* 0x0A6718 rts */
    return 0;
}

/* ROM 0x0A81DC: select active player object/grid pointers and copy fields into 0x41F680..0x41F857. */
static int sPb_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A81DC..0x0A81E4 */
        /* 0x0A829E..0x0A8348 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = 0x00413410u;
    r->a[0] = a0;                                   /* 0x0A81E8 */
    r->a[3] = 0x00415B90u;                          /* 0x0A81EE */
    r->a[4] = 0x00413610u;                          /* 0x0A81F4 */

    wr8(m, 0x0041F831u, rd8(m, 0x00407954u));
    wr8(m, 0x0041F832u, rd8(m, 0x00407955u));
    if (rd8(m, 0x0040AFE4u) != 0u) {
        wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));
        wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));
    }
    if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) {
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
    }

    wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));
    wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));
    wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));
    wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));
    wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));
    wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));
    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x80u));
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));

    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));
    r->a[7] += 4u;                                  /* 0x0A8428 rts */
    return 0;
}

/* ROM 0x0A842A: commit staged player fields from 0x41F680..0x41F857 back into object A0. */
static int sPb_0A842A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if (rd8(m, 0x0041F85Eu) == 1u) {
        wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));
        wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));
        wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));
        wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));
        wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));
        wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));
    } else {
        /* 0x0A8474..0x0A84A6 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));
    r->a[7] += 4u;                                  /* 0x0A8540 rts */
    return 0;
}

/* partial 0x0AADEC: draw HUD status/prompts for P1 and P2 (including live state 2). */
static int sPb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    r->a[7] = sp - 8u;                              /* 0x0AADEC movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd8(m, 0x0040AFE4u) == 0u) {
        if (rd16(m, 0x0041F76Cu) != 2u) {
            push_long(m, r, 0x000AAE18u);           /* 0x0AAE02 bsr.w $ab1a0 */
            rc = Pb_0AB1A0(m, r); if (rc < 0) return rc;
        } else {
            /* 0x0AAE08..0x0AAE14 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
        /* 0x0AAE96..0x0AAEE4 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0AAE28: P1 HUD */
    r->d[0] = set_word(r->d[0], 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x000AAE36u);
    rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
    r->a[1] = r->a[0];
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = r->a[1];
    if (r->a[1] != 0u) {
        push_long(m, r, 0x000AAE46u);
        rc = Pb_0AB07E(m, r); if (rc < 0) return rc;
    } else if (rd8(m, 0x0041F85Eu) != 3u && rd8(m, 0x0041F85Eu) != 1u) {
        /* 0x0AAE62..0x0AAE94 (no capture reaches it yet, not counted) */
        return -1;
    } else if (rd16(m, 0x0041F772u) == 0x0Au) {
        /* 0x0AAEF8 (no capture reaches it yet, not counted) */
        return -1;
    } else {
        push_long(m, r, 0x000AAEF6u);               /* 0x0AAEF2 bsr.w $aaff0 */
        rc = Pb_0AAFF0(m, r); if (rc < 0) return rc;
    }

    /* 0x0AAEFC: P2 HUD */
    if (rd8(m, 0x0040796Au) != 0u) {
        if (rd8(m, 0x0040AFE5u) != 0u || rd8(m, 0x0040AFE4u) != 0u) {
            /* 0x0AAF84..0x0AAFE8 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[0] = set_word(r->d[0], 1u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAF24u);
        rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->a[1] != 0u) {
            r->d[1] = set_word(r->d[1], 0x00D0u);
            push_long(m, r, 0x000AAF34u);
            if (rd8(m, 0x0040796Fu) == 0u && rd8(m, 0x0040AFE5u) == 0u &&
                rd8(m, 0x0040AFE4u) == 0u && rd16(m, 0x0041F772u) != 0x0Au) {
                r->a[7] += 4u;
            } else {
                r->d[2] = set_word(r->d[2], 0u);
                if (rd16(m, 0x0041F76Cu) == 8u ||
                    (rd16(m, 0x0041F772u) != 1u && rd16(m, 0x0041F772u) != 2u && rd16(m, 0x0041F772u) != 0x0Au)) {
                    /* 0x0AB0CE..0x0AB124 (no capture reaches it yet, not counted) */
                    return -1;
                }
                if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) r->a[1] = 0x000AB126u;
                rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
            }
        } else if (rd8(m, 0x0041F85Eu) != 3u && rd8(m, 0x0041F85Eu) != 2u) {
            if (rd8(m, 0x0040796Fu) != 0u) {
                r->d[0] = set_word(r->d[0], 1u);
                push_long(m, r, r->a[0]);
                push_long(m, r, 0x000AAF92u);
                rc = Pb_08D1D2(m, r); if (rc < 0) return rc;
                r->a[1] = r->a[0];
                r->a[0] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->d[0] = r->a[1];
                if (r->a[1] != 0u) {
                    /* 0x0AAF9E (no capture reaches it yet, not counted) */
                    return -1;
                }
                push_long(m, r, 0x000AAFAAu);
                rc = Pb_0027E2(m, r); if (rc < 0) return rc;
                r->d[1] = set_word(r->d[1], 0x00D0u);
                r->d[2] = set_word(r->d[2], 0u);
                if ((uint8_t)r->d[0] != 0u) {
                    r->a[1] = ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) ? 0x000AB068u : 0x000AB15Au;
                } else {
                    r->a[1] = ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) ? 0x000AB044u : 0x000AB15Au;
                }
                push_long(m, r, 0x000AAFEAu);
                rc = Pb_0A9C68(m, r); if (rc < 0) return rc;
            }
        } else if (rd16(m, 0x0041F772u) == 0x0Au) {
            /* 0x0AAFE6 (no capture reaches it yet, not counted) */
            return -1;
        } else {
            push_long(m, r, 0x000AAFE4u);           /* 0x0AAFE0 bsr.w $ab164 */
            rc = Pb_0AB164(m, r); if (rc < 0) return rc;
        }
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AAFEA movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0AAFEE rts */
    return 0;
}

int Pb_0A6594(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode, state;
    uint32_t tbl_target;
    int rc;

    push_long(m, r, 0x000A6598u);                   /* 0x0A6594 bsr.w $a65fc */
    rc = sPb_0A65FC(m, r); if (rc < 0) return rc;

    wr8(m, 0x0041F84Cu, (uint8_t)(rd8(m, 0x0041F84Cu) + 1u)); /* 0x0A6598 */
    wr8(m, 0x0041F84Du, (uint8_t)(rd8(m, 0x0041F84Du) + 5u)); /* 0x0A65A0 */
    wr8(m, 0x0041F84Eu, (uint8_t)(rd8(m, 0x0041F84Eu) + 7u)); /* 0x0A65A8 */
    wr8(m, 0x0041F84Fu, (uint8_t)(rd8(m, 0x0041F84Fu) + 2u)); /* 0x0A65B0 */

    push_long(m, r, 0x000A65BCu);                   /* 0x0A65B8 bsr.w $a667a */
    rc = sPb_0A667A(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A65C2u);                   /* 0x0A65BC jsr $a6eee.l */
    rc = Pb_0A6EEE(m, r); if (rc < 0) return rc;

    mode = rd16(m, 0x0041F76Cu);                    /* 0x0A65C8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(mode << 2));
    tbl_target = rd32(m, 0x000A65D8u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
    r->a[1] = tbl_target;
    if (mode != 1u) {
        /* 0x0A65D6 / 0x0A1AB6 / 0x0A2D98 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0A0C98 */
    state = rd16(m, 0x0041F772u);
    r->d[0] = set_word(r->d[0], state);
    if (state != 2u) {
        /* 0x0A0CAE / 0x0A0CB8[!=2] (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[1] = rd32(m, 0x000A0CB8u + (uint32_t)(int32_t)(int16_t)state * 4u);

    /* 0x0A0F26 */
    wr32(m, 0x0041F6C0u, rd32(m, 0x0041F6C0u) + 1u);
    push_long(m, r, 0x000A0F36u);                   /* 0x0A0F30 jsr $a81dc.l */
    rc = sPb_0A81DC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F3Cu);                   /* 0x0A0F36 jsr $afea6.l */
    rc = Pb_0AFEA6(m, r); if (rc < 0) return rc;
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0A0F3C jsr $b5062.l */
        /* 0x0B50BE (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x000A0F42u);
    rc = Pb_0B04CA(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F48u);                   /* 0x0A0F42 jsr $b2362.l */
    rc = Pb_0B2362(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F4Eu);                   /* 0x0A0F48 jsr $b06ae.l */
    rc = Pb_0B06AE(m, r); if (rc < 0) return rc;

    push_long(m, r, r->a[1]);                       /* 0x0A0F4E movem.l a1,-(a7) */
    r->a[1] = r->a[0];                              /* 0x0A0F52 movea.l a0,a1 */
    push_long(m, r, 0x000A0F5Au);                   /* 0x0A0F54 jsr $a8730.l */
    rc = Pb_0A8730(m, r); if (rc < 0) return rc;
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0A0F5A movem.l (a7)+,a1 */
    r->a[7] += 4u;

    push_long(m, r, 0x000A0F64u);                   /* 0x0A0F5E jsr $a8f18.l */
    rc = Pb_0A8F18(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F6Au);                   /* 0x0A0F64 jsr $b462e.l */
    rc = Pb_0B462E(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A0F70u);                   /* 0x0A0F6A jsr $a1018.l */
    rc = Pb_0A1018(m, r); if (rc < 0) return rc;

    if ((rd8(m, 0x0041F83Bu) & 0x40u) != 0u || (rd8(m, 0x0041F838u) & 0x01u) != 0u) {
        /* 0x0A0F7A..0x0A0FFC (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x000A1006u);                   /* 0x0A1000 jsr $a842a.l */
    rc = sPb_0A842A(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A100Cu);                   /* 0x0A1006 jsr $aa012.l */
    rc = Pb_0AA012(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1012u);                   /* 0x0A100C jsr $aadec.l */
    rc = sPb_0AADEC(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A1016u);                   /* 0x0A1012 bsr.w $a2d66 */
    rc = Pb_0A2D66(m, r); if (rc < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A1016 rts */
    return 0;
}
