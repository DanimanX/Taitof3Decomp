/* partial 0x0B4158: probe hex neighbor slots around grid cell A1 via 0x0B1494 (order depends on 0x41F82B) until an empty slot is found, then commit A2 to 0x41F694 and update 0x41F857. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute grid slot pointer A1 = A4 + (D2.b * width(0x41F828) + D1.b) * 16. */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;                     /* 0x0B4CBE movem.l d5, -(a7) */
    uint16_t d1w = (uint16_t)(int16_t)(int8_t)r->d[1]; /* 0x0B4CC2 ext.w d1 */
    uint16_t d2w = (uint16_t)(int16_t)(int8_t)r->d[2]; /* 0x0B4CC4 ext.w d2 */
    uint32_t d5 = (uint32_t)rd8(m, 0x0041F828u);    /* 0x0B4CC6..0x0B4CC8 moveq #0, d5 ; move.b $41f828.l, d5 */
    uint32_t d2;
    uint32_t a1;

    wr32(m, save_sp, r->d[5]);
    r->a[7] = save_sp;

    d2 = (uint32_t)d2w * d5;                        /* 0x0B4CCE mulu.w d5, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + d1w)); /* 0x0B4CD0 add.w d1, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4));  /* 0x0B4CD2 lsl.w #$4, d2 */
    a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0B4CD4..0x0B4CD6 movea.l a4, a1 ; adda.w d2, a1 */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->a[1] = a1;
    r->d[5] = rd32(m, save_sp);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] = sp + 4u;                              /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor slot in hex direction D0.b from cell A1; return cell ptr in A2 and type in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;                    /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t d0w;
    uint8_t d1b, d2b;
    uint32_t tbl_off;

    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);
    r->a[7] = save_sp;

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498 btst.b #$1, $41f838.l */
        a2 = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu; /* 0x0B14A2..0x0B14BC */
    } else {
        a2 = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu; /* 0x0B14AC..0x0B14BC */
    }

    d0w = (uint16_t)(int16_t)(int8_t)r->d[0];       /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], d0w);
    tbl_off = (uint32_t)((int32_t)(int16_t)d0w * 2);

    d1b = (uint8_t)(rd8(m, a2 + tbl_off) + rd8(m, a1 + 4u));      /* 0x0B14C4..0x0B14CC */
    d2b = (uint8_t)(rd8(m, a2 + tbl_off + 1u) + rd8(m, a1 + 5u)); /* 0x0B14C8..0x0B14D0 */
    r->a[2] = a2;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    if (d2b >= 0x0Fu || (int8_t)d2b < 0 || (int8_t)d1b < 0 || d1b >= rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 move.b #$ff, d1 */
    } else {
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        if (sub_0B4CBE(m, r) < 0) {
            return -1;
        }
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x0B14FE rts */
    return 0;
}

/* 0x0B4346 (shared tail of 0x0B4114..0x0B433E; not counted as full 0x0B4346) */
static int tail_0B4346(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t mode, val, flag;

    if ((rd8(m, a2) & 0x80u) != 0u) {               /* 0x0B4346 btst.b #$7, (a2) ; bne.b $b4346 (no capture reaches it yet, not counted) */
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
        flag = (rd8(m, 0x0041F82Bu) != 0u) ? 1u : 0u; /* 0x0B439C..0x0B43B8 */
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

int Pb_0B4158(const f3mem_t *m, f3regs_t *r)
{
    static const uint8_t dirs_nz[5] = { 0u, 2u, 5u, 3u, 4u };
    static const uint32_t rets_nz[5] = { 0x000B4168u, 0x000B4176u, 0x000B4184u, 0x000B4192u, 0x000B41A0u };
    static const uint8_t dirs_z[5] = { 2u, 0u, 3u, 5u, 4u };
    static const uint32_t rets_z[5] = { 0x000B41ACu, 0x000B41BAu, 0x000B41C8u, 0x000B41D6u, 0x000B41E4u };
    const uint8_t *dirs;
    const uint32_t *rets;
    unsigned i;

    if (rd8(m, 0x0041F82Bu) != 0u) {                /* 0x0B4158 tst.b $41f82b.l ; beq.b $b41a4 */
        dirs = dirs_nz;
        rets = rets_nz;
    } else {
        dirs = dirs_z;
        rets = rets_z;
    }

    for (i = 0u; i < 4u; i++) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dirs[i];
        push_long(m, r, rets[i]);
        if (sub_0B1494(m, r) < 0) {
            return -1;
        }
        if ((uint8_t)r->d[1] == 0u) {
            return tail_0B4346(m, r);
        }
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | dirs[4];
    push_long(m, r, rets[4]);
    if (sub_0B1494(m, r) < 0) {
        return -1;
    }
    return tail_0B4346(m, r);
}
