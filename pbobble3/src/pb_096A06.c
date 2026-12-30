/* ROM 0x096A06: map current stage node to 0x41F77E, set A5+0x308D, stop active BGM, clear tilemaps, and advance stage-select state A5+0x3084. */
#include "pb_auto.h"

/* ROM 0x096A60: look up stage node A5+0x3072 in table 0x096A72 and store to 0x41F77E. */
static int sub_096A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x3072u);          /* 0x096A60 move.w $3072(a5), d0 */
    uint32_t d1 = 0u;                               /* 0x096A64 moveq #$0, d1 */
    uint8_t val = rd8(m, (uint32_t)(0x00096A72 + (int32_t)(int16_t)d0w)); /* 0x096A66 move.b $96a72(pc, d0.w), d1 */

    d1 = (d1 & 0xFFFFFF00u) | val;
    wr16(m, 0x0041F77Eu, (uint16_t)d1);             /* 0x096A6A move.w d1, $41f77e.l */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x096A70 rts */
    return 0;
}

/* 0x003E00 (no capture reaches it yet, not counted) */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = (uint16_t)rd8(m, a0);                     /* 0x003E1C..0x003E1E */
    a0 += 1u;
    target_off = rd16(m, 0x00003E38u + (uint32_t)d0w * 2u); /* 0x003E20 */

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
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
            a2 = a5 - 0x1AD4u;                      /* 0x003E6A */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E72 */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
        break;
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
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

/* ROM 0x08CB22: stop active BGM if A5+0x2EDE >= 0 and reset A5+0x2EDE to 0xFFFF. */
static int sub_08CB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t d0w;
    int rc;

    push_long(m, r, r->d[0]);                       /* 0x08CB22 movem.l d0, -(a7) */
    d0w = (int16_t)rd16(m, a5 + 0x2EDEu);           /* 0x08CB26 move.w $2ede(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    if (d0w >= 0) {                                 /* 0x08CB2A bmi.b $8cb3e */
        push_word(m, r, (uint16_t)d0w);             /* 0x08CB2C move.w d0, -(a7) */
        push_long(m, r, 0x0008CB34u);               /* 0x08CB2E jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x08CB34 lea.l $2(a7), a7 */
        wr16(m, a5 + 0x2EDEu, 0xFFFFu);             /* 0x08CB38 move.w #$ffff, $2ede(a5) */
    }
    r->d[0] = rd32(m, sp - 4u);                     /* 0x08CB3E movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x08CB42 rts */
    return 0;
}

/* ROM 0x00593C: clear all tilemaps and sprite/playfield state via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_096A06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00096A0Au);                   /* 0x096A06 bsr.w $96a60 */
    if ((rc = sub_096A60(m, r)) < 0) return rc;
    wr8(m, a5 + 0x308Du, 0xFFu);                    /* 0x096A0A st.b $308d(a5) */
    push_long(m, r, 0x00096A14u);                   /* 0x096A0E jsr $8cb22.l */
    if ((rc = sub_08CB22(m, r)) < 0) return rc;
    push_long(m, r, 0x00096A1Au);                   /* 0x096A14 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096A1A addq.w #$1, $3084(a5) */
    r->a[7] += 4u;                                  /* 0x096A1E rts */
    return 0;
}
