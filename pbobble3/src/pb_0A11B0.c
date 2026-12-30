/* ROM 0x0A11B0: step end-of-round bubble scatter/score bonus (0A5C7C / 0A5BCC / 0B4774) and run playfield/object tick chain. */
#include "pb_auto.h"

/* 4-byte big-endian packed BCD addition: [a1_end-4..a1_end) += [a2_end-4..a2_end) with carry X. */
static uint8_t abcd4(const f3mem_t *m, uint32_t a2_end, uint32_t a1_end, uint8_t x)
{
    int i;
    for (i = 0; i < 4; i++) {
        uint8_t src, dst;
        uint16_t lo, res;

        a2_end -= 1u;
        a1_end -= 1u;
        src = rd8(m, a2_end);
        dst = rd8(m, a1_end);
        lo = (uint16_t)((dst & 0x0Fu) + (src & 0x0Fu) + x);
        res = (uint16_t)dst + (uint16_t)src + x;
        if (lo > 9u) {
            res += 6u;
        }
        if (res > 0x99u) {
            res += 0x60u;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, a1_end, (uint8_t)res);
    }
    return x;
}

/* 4-byte big-endian packed BCD subtraction: [dst_end-4..dst_end) -= [src_end-4..src_end) with borrow X. */
static uint8_t sbcd4(const f3mem_t *m, uint32_t src_end, uint32_t dst_end, uint8_t x)
{
    int i;
    for (i = 0; i < 4; i++) {
        uint8_t src, dst;
        int16_t lo, res;

        src_end -= 1u;
        dst_end -= 1u;
        src = rd8(m, src_end);
        dst = rd8(m, dst_end);
        lo = (int16_t)(dst & 0x0Fu) - (int16_t)(src & 0x0Fu) - (int16_t)x;
        res = (int16_t)dst - (int16_t)src - (int16_t)x;
        if (lo < 0) {
            res -= 6;
        }
        if (res < 0) {
            res -= 0x60;
            x = 1u;
        } else {
            x = 0u;
        }
        wr8(m, dst_end, (uint8_t)res);
    }
    return x;
}

/* Single-byte BCD increment (abcd.b #1, d1 with X=0). */
static uint8_t bcd_inc(uint8_t d1b)
{
    uint16_t lo = (uint16_t)((d1b & 0x0Fu) + 1u);
    uint16_t res = (uint16_t)d1b + 1u;
    if (lo > 9u) {
        res += 6u;
    }
    if (res > 0x99u) {
        res += 0x60u;
    }
    return (uint8_t)res;
}

/* ROM 0x0A5BCC: step 13 scatter entries at 0x41CDF0..0x41CEBF toward Y=0x80 via Pb_0B4E1C; return D0.w = 1 when all 13 finish. */
static int sub_0A5BCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CDF0u;                      /* 0x0A5BCC lea.l $41cdf0.l, a0 */
    uint32_t a1 = 0x000A5C48u;                      /* 0x0A5BD2 lea.l $a5c48.l, a1 */
    uint16_t d0w = 0x000Cu;                         /* 0x0A5BD8 move.w #$c, d0 */
    int rc;

    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0A5BDC clr.b $41f7ca.l */
    r->d[0] = set_word(r->d[0], d0w);
    for (;;) {
        uint32_t save_sp = r->a[7] - 12u;           /* 0x0A5BE2 movem.l d0/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, a0);
        wr32(m, save_sp + 8u, a1);

        if (rd8(m, a0 + 1u) != 0u) {                /* 0x0A5BE6..0x0A5BEA */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u)); /* 0x0A5BEC */
        } else {
            int snap = 0;
            wr8(m, a0, 1u);                         /* 0x0A5BF4 move.b #$1, (a0) */
            if (rd16(m, a0 + 0x0Eu) == 0x0080u) {   /* 0x0A5BF8 */
                snap = 1;
            } else {
                r->a[0] = a0;
                r->a[1] = a1;
                push_long(m, r, 0x000A5C06u);       /* 0x0A5C00 jsr $b4e1c.l */
                if ((rc = Pb_0B4E1C(m, r)) < 0) return rc;
                if (rd16(m, a0 + 0x0Eu) < 0x0080u) { /* 0x0A5C06..0x0A5C0C */
                    snap = 1;
                }
            }
            if (snap) {
                wr16(m, a0 + 0x0Cu, rd16(m, a1));   /* 0x0A5C0E */
                wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u)); /* 0x0A5C12 */
                wr8(m, 0x0041F7CAu, (uint8_t)(rd8(m, 0x0041F7CAu) + 1u)); /* 0x0A5C18 */
            }
        }

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A5C20 movem.l (a7)+, d0/a0-a1 */
        a0 = rd32(m, save_sp + 4u) + 0x10u;         /* 0x0A5C24 */
        a1 = rd32(m, save_sp + 8u) + 4u;            /* 0x0A5C2A */
        r->a[7] = save_sp + 12u;

        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0A5C30 dbra d0, $a5be2 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    if (rd8(m, 0x0041F7CAu) < 0x0Du) {              /* 0x0A5C34..0x0A5C3C */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x0A5C44 clr.w d0 */
    } else {
        r->d[0] = set_word(r->d[0], 1u);            /* 0x0A5C3E move.w #$1, d0 */
    }
    r->a[7] += 4u;                                  /* 0x0A5C42 / 0x0A5C46 rts */
    return 0;
}

/* ROM 0x0A81DC: dispatch Pb_0A81E8 or Pb_0A829E based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);
}

/* ROM 0x0A842A: dispatch Pb_0A8436 or Pb_0A8474 based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);
}

/* ROM 0x0B5062: clear 0x41F831/0x41F832 if 0x40AFE5==1, then dispatch Pb_0B04CA (when 0x41F772!=2). */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0B50BE */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0B50C4 */
        if (rd16(m, 0x0041F772u) == 2u) {           /* 0x0B50CA (no capture reaches it yet, not counted) */
            return -1;
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B50B8 jmp $b04ca.l */
}

/* 0x0B478A (caller path hits undecompiled 0x0A8F2C afterward, not counted): compute BCD clear time bonus at 0x41F6C4 and BCD time at 0x41F6B8 from 0x41F6C0. */
static int sub_0B478A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;                /* 0x0B478A movem.l a0-a1, -(a7) */
    uint32_t d0 = rd32(m, 0x0041F6C0u);
    uint8_t d1b, d2b;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B478E..0x0B4796 */
        if (d0 < 0x00000E11u) {                     /* 0x0B47A0..0x0B47A6 */
            wr32(m, 0x0041F6C4u, 0x00050000u);      /* 0x0B47A8 */
        } else {
            wr32(m, 0x0041F6C4u, 0u);               /* 0x0B47B6 */
            wr32(m, 0x0041F6C8u, 0x00000020u);      /* 0x0B47BC */
            if (d0 < 0x00003520u) {                 /* 0x0B47C6..0x0B47CC */
                uint16_t cnt;
                uint8_t x = 0u;
                d0 -= 0x00000E10u;                  /* 0x0B47D0 */
                d0 >>= 2;                           /* 0x0B47D8 */
                cnt = (uint16_t)d0;
                if (cnt == 0u) {                    /* 0x0B47DA..0x0B47DE */
                    d0 = set_word(d0, 0xFFFFu);
                } else {
                    cnt = (uint16_t)(cnt - 1u);
                    do {
                        x = abcd4(m, 0x0041F6CCu, 0x0041F6C8u, x); /* 0x0B47E2..0x0B47F4 */
                        r->d[1] = set_word(r->d[1], 0u);           /* 0x0B47F6 */
                        cnt = (uint16_t)(cnt - 1u);                /* 0x0B47F8 */
                    } while (cnt != 0xFFFFu);
                    d0 = set_word(d0, 0xFFFFu);
                    wr32(m, 0x0041F6C8u, 0x00050000u);             /* 0x0B47FC */
                    sbcd4(m, 0x0041F6C8u, 0x0041F6CCu, x);         /* 0x0B4806..0x0B4816 */
                    wr32(m, 0x0041F6C4u, rd32(m, 0x0041F6C8u));    /* 0x0B481A..0x0B482C */
                    if (rd32(m, 0x0041F6C4u) >= 0x00050001u) {     /* 0x0B482E..0x0B4838 */
                        wr32(m, 0x0041F6C4u, 0u);                  /* 0x0B483C */
                    }
                }
            }
        }
    } else {
        if (d0 < 0x0000012Du) {                     /* 0x0B484C..0x0B4852 */
            wr32(m, 0x0041F6C4u, 0x00050000u);      /* 0x0B4854 */
        } else {
            wr32(m, 0x0041F6C4u, 0u);               /* 0x0B4860 */
            wr32(m, 0x0041F6C8u, 0x00000020u);      /* 0x0B4866 */
            if (d0 < 0x00000AF0u) {                 /* 0x0B4870..0x0B4876 */
                uint16_t cnt;
                uint8_t x = 0u;
                d0 -= 0x0000012Cu;                  /* 0x0B4878 */
                cnt = (uint16_t)d0;
                do {
                    x = abcd4(m, 0x0041F6CCu, 0x0041F6C8u, x); /* 0x0B487E..0x0B4890 */
                    r->d[1] = set_word(r->d[1], 0u);           /* 0x0B4892 */
                    cnt = (uint16_t)(cnt - 1u);                /* 0x0B4894 */
                } while (cnt != 0xFFFFu);
                d0 = set_word(d0, 0xFFFFu);
                wr32(m, 0x0041F6C8u, 0x00050000u);             /* 0x0B4898 */
                sbcd4(m, 0x0041F6C8u, 0x0041F6CCu, x);         /* 0x0B48A2..0x0B48B2 */
                wr32(m, 0x0041F6C4u, rd32(m, 0x0041F6C8u));    /* 0x0B48B6..0x0B48C8 */
                if (rd32(m, 0x0041F6C4u) >= 0x00050001u) {     /* 0x0B48CA..0x0B48D4 */
                    wr32(m, 0x0041F6C4u, 0u);                  /* 0x0B48D8 */
                }
            }
        }
    }

    /* 0x0B48DE..0x0B4956: convert frame count at 0x41F6C0 into 4-byte BCD at 0x41F6B8 */
    d0 = rd32(m, 0x0041F6C0u);
    d1b = 0u;
    d2b = 1u;
    while (d0 >= 0x00034BC0u) {                     /* 0x0B48F0..0x0B4906 */
        d0 -= 0x00034BC0u;
        d1b = bcd_inc(d1b);
        if (d1b == 0x99u) {                         /* 0x0B4900..0x0B4904 (no capture reaches it yet, not counted) */
            wr32(m, 0x0041F6B8u, 0x99595959u);
            goto done_478A;
        }
    }
    wr8(m, 0x0041F6B8u, d1b);                       /* 0x0B4908 */
    d1b = 0u;
    while (d0 >= 0x00000E10u) {                     /* 0x0B4910..0x0B4920 */
        d0 -= 0x00000E10u;
        d1b = bcd_inc(d1b);
    }
    wr8(m, 0x0041F6B9u, d1b);                       /* 0x0B4922 */
    d1b = 0u;
    while (d0 >= 0x0000003Cu) {                     /* 0x0B492C..0x0B493C */
        d0 -= 0x0000003Cu;
        d1b = bcd_inc(d1b);
    }
    wr8(m, 0x0041F6BAu, d1b);                       /* 0x0B493E */
    d1b = 0u;
    while (d0 != 0u) {                              /* 0x0B4948..0x0B4954 */
        d0 -= 1u;
        d1b = bcd_inc(d1b);
    }
    wr8(m, 0x0041F6BBu, d1b);                       /* 0x0B4956 */

done_478A:
    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0B495A movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u + 4u;                    /* 0x0B495E rts */
    return 0;
}

/* 0x0B4774 (caller path hits undecompiled 0x0A8F2C afterward, not counted): compute clear bonus at 0x41F6C4 via 0x0B478A and add it into player score A0+0x78 via Pb_0B4752. */
static int sub_0B4774(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;               /* 0x0B4774 movem.l a0-a2, -(a7) */
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    push_long(m, r, 0x000B477Cu);                   /* 0x0B4778 bsr.w $b478a */
    if ((rc = sub_0B478A(m, r)) < 0) return rc;

    r->a[2] = 0x0041F6C4u;                          /* 0x0B477C lea.l $41f6c4.l, a2 */
    r->sr &= (uint16_t)~0x0010u;                    /* X=0 after sub_0B478A */
    push_long(m, r, 0x000B4784u);                   /* 0x0B4782 bsr.b $b4752 */
    if ((rc = Pb_0B4752(m, r)) < 0) return rc;

    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0B4784 movem.l (a7)+, a0-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u + 4u;                   /* 0x0B4788 rts */
    return 0;
}

int Pb_0A11B0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd16(m, 0x0041F774u) == 0u) {               /* 0x0A11B0..0x0A11B8 */
        push_long(m, r, 0x000A11D0u);               /* 0x0A11CA jsr $a5c7c.l */
        if ((rc = Pb_0A5C7C(m, r)) < 0) return rc;
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A11D0 */
    } else {
        push_long(m, r, 0x000A11C2u);               /* 0x0A11BC jsr $a5bcc.l */
        if ((rc = sub_0A5BCC(m, r)) < 0) return rc;
        if ((uint16_t)r->d[0] != 0u) {              /* 0x0A11C2..0x0A11C4 */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A11DC clr.w $41f774.l */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A11E2 clr.w $41f7da.l */
            wr16(m, 0x0041F772u, 5u);               /* 0x0A11E8 move.w #$5, $41f772.l */

            push_long(m, r, 0x000A11F6u);           /* 0x0A11F0 jsr $a81dc.l */
            if ((rc = sub_0A81DC(m, r)) < 0) return rc;
            push_long(m, r, 0x000A11FCu);           /* 0x0A11F6 jsr $b4774.l */
            if ((rc = sub_0B4774(m, r)) < 0) return rc;
            push_long(m, r, 0x000A1202u);           /* 0x0A11FC jsr $a842a.l */
            if ((rc = sub_0A842A(m, r)) < 0) return rc;
        }
    }

    push_long(m, r, 0x000A1208u);                   /* 0x0A1202 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A120Eu);                   /* 0x0A1208 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1214u);                   /* 0x0A120E jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;
    push_long(m, r, 0x000A121Au);                   /* 0x0A1214 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1220u);                   /* 0x0A121A jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1226u);                   /* 0x0A1220 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;
    push_long(m, r, 0x000A122Cu);                   /* 0x0A1226 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1232u);                   /* 0x0A122C jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A1238u);                   /* 0x0A1232 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A123Cu);                   /* 0x0A1238 bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A123C rts */
    return 0;
}
