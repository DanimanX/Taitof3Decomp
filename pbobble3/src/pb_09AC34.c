/* ROM 0x09AC34: UNVERIFIED (0x09AC34..0x09AC99 is a ROM data table before subroutine 0x09AC9A): character 7 intro setup (palette 7 via 0x08CC16, sounds 0x4B/0x4C/0x2A/0x2D via 0x003E00). */
#include "pb_auto.h"

/* ROM 0x08CC16: load 0xBA306 table and call Pb_08CC2A while preserving A0. */
static int sub_08CC16(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[0]);                       /* 0x08CC16 movem.l a0, -(a7) */
    r->a[0] = 0x000BA306u;                          /* 0x08CC1A lea.l $ba306.l, a0 */
    push_long(m, r, 0x0008CC24u);                   /* 0x08CC20 bsr.w $8cc2a */
    if ((rc = Pb_08CC2A(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, r->a[7]);                     /* 0x08CC24 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08CC28 rts */
    return 0;
}

/* ROM 0x003E00: stop/release sound resource by id at SP+4 via DPRAM 0xC00480 and Pb_003C32. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, target_off;
    uint8_t d2b;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = (uint16_t)rd8(m, a0);                     /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    target_off = rd16(m, 0x00003E38u + (uint32_t)d0w * 2u); /* 0x003E20 move.w $3e38(pc, d0.w * 2), d0 */

    r->d[0] = (uint32_t)target_off;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)target_off) {
    case 0x00003E42u:
        d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);       /* 0x003E42..0x003E46 */
        a2 = a5 - 0x1B54u;                          /* 0x003E4A */
        d2b = rd8(m, a2 + (uint32_t)d0w);           /* 0x003E4E */
        r->d[0] = (uint32_t)d0w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {                            /* 0x003E52 */
            wr8(m, a2 + (uint32_t)d0w, 0u);         /* 0x003E54 */
            a2 = a5 - 0x1AD4u;                      /* 0x003E58 */
            wr16(m, a2, 0x0486u);                   /* 0x003E5C */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E60 */
            wr8(m, a2 + 3u, 0u);                    /* 0x003E62 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
            a2 = a5 - 0x1AD4u;                      /* 0x003E6A */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E72 */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
        break;
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) {
            return rc;
        }
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

static int call_003E00(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, id);
    push_long(m, r, ret_pc);
    if ((rc = sub_003E00(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;
    return 0;
}

int Pb_09AC34(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    /* DATA 0x09AC34-0x09AC9A: eight 12-byte character/animation entries (0x09AC34..0x09AC88, referenced at 0x09ABEA+) plus 6 zero bytes. */

    r->d[0] = 7u;                                   /* 0x09AC9A moveq #$7, d0 */
    r->d[1] = 3u;                                   /* 0x09AC9C moveq #$3, d1 */
    push_long(m, r, 0x0009ACA4u);                   /* 0x09AC9E jsr $8cc16.l */
    if ((rc = sub_08CC16(m, r)) < 0) {
        return rc;
    }

    if ((rc = call_003E00(m, r, 0x004Bu, 0x0009ACAEu)) < 0) { return rc; } /* 0x09ACA4..0x09ACAE move.w #$4b, -(a7) ; jsr $3e00.l ; lea.l $2(a7), a7 */
    if ((rc = call_003E00(m, r, 0x004Cu, 0x0009ACBCu)) < 0) { return rc; } /* 0x09ACB2..0x09ACBC move.w #$4c, -(a7) ; jsr $3e00.l ; lea.l $2(a7), a7 */
    if ((rc = call_003E00(m, r, 0x002Au, 0x0009ACCAu)) < 0) { return rc; } /* 0x09ACC0..0x09ACCA move.w #$2a, -(a7) ; jsr $3e00.l ; lea.l $2(a7), a7 */
    if ((rc = call_003E00(m, r, 0x002Du, 0x0009ACD8u)) < 0) { return rc; } /* 0x09ACCE..0x09ACD8 move.w #$2d, -(a7) ; jsr $3e00.l ; lea.l $2(a7), a7 */

    r->a[7] += 4u;                                  /* 0x09ACDC rts */
    return 0;
}
