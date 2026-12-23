/* ROM 0x04DD8A: tick stage script object (A2) with palette/priority pair (A6+0x0E, A6+0x08) via 0x04DC7C and 0x04DBA4. */
#include "kk_auto.h"

/* ROM 0x04DC16: compute camera-relative screen (D2, D3) from object (A6+0, A6+2) with parallax or scroll layer. */
static int helper_04DC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1w, d2w, d3w;
    uint8_t idx;
    int32_t prod;

    r->d[1] &= 0xFFFF0000u;                                        /* 0x04DC16 clr.w d1 */
    idx = rd8(m, a6 + 5u);                                         /* 0x04DC18 move.b $5(a6),d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | idx;

    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6));           /* add.w (a6),d2 */
    d3w = (uint16_t)((r->d[3] & 0xFFFFu) + rd16(m, a6 + 2u));      /* add.w $2(a6),d3 */

    if ((idx & 0x80u) != 0u) {                                     /* 0x04DC1C bpl.b $4dc58 */
        uint8_t layer = rd8(m, a6 + 4u);                           /* 0x04DC1E (not run in this copy, not counted here: validated in another file) */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | layer;
        switch (layer) {
        case 0u:
        case 2u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));
            break;
        case 1u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7ED4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EDCu));
            break;
        case 3u:
            d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EB4u));
            d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7EBCu));
            break;
        default:
            return -1;
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->a[7] += 4u;
        return 0;
    }

    d2w = (uint16_t)(d2w - 0x00A0u);                               /* 0x04DC5E subi.w #$a0,d2 */
    d2w = (uint16_t)(d2w - rd16(m, a5 - 0x7EC4u));                 /* 0x04DC62 sub.w -$7ec4(a5),d2 */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    prod = (int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 + 0x5694u + (int32_t)(int16_t)d1w * 2); /* 0x04DC66 muls.w */
    prod <<= 4;                                                    /* 0x04DC6C asl.l #$4,d2 */
    r->d[2] = ((uint32_t)prod >> 16) | ((uint32_t)prod << 16);     /* 0x04DC6E swap d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) + 0x00A0u);               /* 0x04DC70 addi.w #$a0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04DC74 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x04DC78 rts */
    return 0;
}

/* ROM 0x04DBA4: transform stage object coords, check horizontal visibility, and draw frame via Kk_003E3C. */
static int helper_04DBA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint16_t d0w, d1w, d2w, d5w;
    uint32_t a0;
    int8_t w8;
    int rc;

    push_long(m, r, 0x0004DBA8u);                                  /* 0x04DBA4 jsr $4dc16(pc) */
    rc = helper_04DC16(m, r);
    if (rc < 0) {
        return rc;
    }

    d1w = rd16(m, a2 + 4u);                                        /* 0x04DBA8 move.w $4(a2),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)rd8(m, a6 + (int32_t)(int16_t)d1w);            /* 0x04DBAC..0x04DBAE moveq #0,d0 ; move.b (a6,d1.w),d0 */
    d0w = (uint16_t)(d0w + rd16(m, a6 + 6u));                      /* 0x04DBB2 add.w $6(a6),d0 */
    r->d[0] = (uint32_t)d0w;
    push_word(m, r, d0w);                                          /* 0x04DBB6 move.w d0,-(a7) */

    a0 = 0x000A3FC4u;                                              /* 0x04DBB8 lea.l $a3fc4.l,a0 */
    r->a[0] = a0;
    d1w = rd16(m, a0 + (int32_t)(int16_t)d0w * 8 + 4u);            /* 0x04DBBE move.w $4(a0,d0.w*8),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    w8 = (int8_t)rd8(m, rd32(m, a0 + (int32_t)(int16_t)d0w * 8));  /* 0x04DBC2 move.b ([a0,d0.w*8]),d0 */
    d0w = (uint16_t)((int16_t)w8 + 1);                             /* 0x04DBC6..0x04DBC8 ext.w d0 ; addq.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04DBCA beq.b $4dc02 */
        /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d5w = (uint16_t)(r->d[5] & 0xFFFFu);
    if ((d5w & 0x0100u) != 0u) {                                   /* 0x04DBCC..0x04DBD0 btst.b #8,d5 ; beq */
        d0w = (uint16_t)((d0w << 4) + d1w);                        /* 0x04DBD2..0x04DBD4 lsl.w #4,d0 ; add.w d1,d0 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04DBD6 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d2w <= (int16_t)d0w) {                        /* 0x04DBD8..0x04DBDA cmp.w d0,d2 ; ble */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        d1w = (uint16_t)(-(int16_t)d1w + 0x0140);                  /* 0x04DBDC..0x04DBDE neg.w d1 ; addi.w #$140,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d2w >= (int16_t)d1w) {                        /* 0x04DBE2..0x04DBE4 cmp.w d1,d2 ; bge */
            /* 0x04DC02 (not run in this copy, not counted here: validated in another file) */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
            r->a[7] += 6u;
            return 0;
        }
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));             /* 0x04DBE6 move.w (a7)+,d0 */
        r->a[7] += 2u;
        return Kk_003E3C(m, r);                                    /* 0x04DBE8 jmp $3e3c.w */
    }

    /* 0x04DBEC (not run in this copy, not counted here: validated in another file) */
    if ((int16_t)d2w <= (int16_t)d1w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    d0w = (uint16_t)((d0w << 4) + d1w + 0x0140u);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d2w >= (int16_t)d0w) {
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
        r->a[7] += 6u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->a[7] += 2u;
    return Kk_003E3C(m, r);
}

/* jmp (a1): the next step of the script. Kk_04DCAA contains the starts 0x04DD50, 0x04DEAC, 0x04DECA and 0x04DF2C only behind its own
 * jump, so a step without an entry of its own leaves with r->pc = its address */
static int script_step(const f3mem_t *m, f3regs_t *r, uint32_t a1)
{
    const uint32_t sp = r->a[7];
    int rc;

    r->pc = a1;
    switch (a1) {
    case 0x04DCAAu: rc = Kk_04DCAA(m, r); break;
    case 0x04DCD8u: rc = Kk_04DCD8(m, r); break;
    case 0x04DCF0u: rc = Kk_04DCF0(m, r); break;
    case 0x04DD08u: rc = Kk_04DD08(m, r); break;
    case 0x04DD2Cu: rc = Kk_04DD2C(m, r); break;
    case 0x04DD7Cu: rc = Kk_04DD7C(m, r); break;
    case 0x04DDB0u: rc = Kk_04DDB0(m, r); break;
    case 0x04DDD2u: rc = Kk_04DDD2(m, r); break;
    case 0x04DE6Au: rc = Kk_04DE6A(m, r); break;
    case 0x04DE88u: rc = Kk_04DE88(m, r); break;
    case 0x04DEACu: rc = Kk_04DEAC(m, r); break;
    case 0x04DF04u: rc = Kk_04DF04(m, r); break;
    case 0x04DF2Cu: rc = Kk_04DF2C(m, r); break;
    case 0x04DD50u: rc = Kk_04DD5E(m, r); break;
    default: return 0;
    }
    if (rc == 0 && r->pc == a1 && r->a[7] == sp + 4u) r->pc = rd32(m, sp); /* that step ended with an rts */
    return rc;
}

int Kk_04DD8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = rd32(m, a2 - 8u);                                /* 0x04DD8A movea.l -$8(a2),a6 */
    uint32_t d4;

    r->a[6] = a6;
    r->a[4] = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2)); /* 0x04DD8E..0x04DD90 movea.l a6,a4 ; adda.w (a2),a4 */

    /* 0x04DD92 jsr $4dc7c(pc) */
    if (rd8(m, a5 + 0x5EA0u) != 0u) {                              /* 0x04DC7C tst.b $5ea0(a5) ; beq */
        /* 0x04DC82 */
        uint16_t d0w = rd16(m, a2 + 2u);
        uint32_t a0 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)d0w);
        uint32_t a1 = rd32(m, a0);

        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;
        r->a[1] = a1;
        if (a1 == 1u) {
            wr16(m, a2 + 2u, (uint16_t)(d0w + 4u));
        } else {
            r->a[4] = a0;
            r->a[0] = a0 + 4u;
            wr16(m, a2, d0w);
            d0w = (uint16_t)(d0w + 4u);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 2u, d0w);
            push_long(m, r, 0x0004DD96u);                          /* 0x04DD92 jsr $4dc7c(pc): this return address ... */
            r->a[7] += 4u;                                         /* 0x04DC94 addq.l #$4, a7: ... is dropped */
            return script_step(m, r, a1);                          /* 0x04DCA2 jmp (a1) */
        }
    }

    r->d[2] = 0u;                                                  /* 0x04DD96 moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DD98 moveq #0,d3 */
    d4 = (uint32_t)rd16(m, a6 + 8u);                               /* 0x04DD9A..0x04DD9C moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DDA0 move.w $a(a6),d5 */
    d4 = ((uint32_t)rd16(m, a6 + 0x0Eu) << 16) | d4;               /* 0x04DDA4..0x04DDAA swap d4 ; move.w $e(a6),d4 ; swap d4 */
    r->d[4] = d4;
    return helper_04DBA4(m, r);                                    /* 0x04DDAC bra.w $4dba4 */
}
