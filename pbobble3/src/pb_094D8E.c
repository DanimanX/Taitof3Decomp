/* ROM 0x094D8E: map selected player characters to 0x41F858/0x41F859, set A5+0x303D, stop active BGM, clear tilemaps, and advance state A5-0x3F8. */
#include "pb_auto.h"

/* ROM 0x094DDA: map active P1/P2 character selections A5+0x305E/0x3060 through table 0x094E08 into 0x41F858/0x41F859. */
static int sub_094DDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t mask = rd8(m, 0x0041F85Eu);

    if ((mask & 0x01u) != 0u) {                     /* 0x094DDA..0x094DE2 btst.b #$0, $41f85e.l ; beq */
        uint16_t d0w = rd16(m, a5 + 0x305Eu);       /* 0x094DE4 move.w $305e(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F858u, rd8(m, (uint32_t)(0x00094E08 + (int32_t)(int16_t)d0w))); /* 0x094DE8 */
    }
    if ((mask & 0x02u) != 0u) {                     /* 0x094DF0..0x094DF8 btst.b #$1, $41f85e.l ; beq */
        uint16_t d0w = rd16(m, a5 + 0x3060u);       /* 0x094DFA move.w $3060(a5), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, 0x0041F859u, rd8(m, (uint32_t)(0x00094E08 + (int32_t)(int16_t)d0w))); /* 0x094DFE */
    }

    r->a[7] += 4u;                                  /* 0x094E06 rts */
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

int Pb_094D8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00094D92u);                   /* 0x094D8E bsr.w $94dda */
    if ((rc = sub_094DDA(m, r)) < 0) return rc;
    wr8(m, a5 + 0x303Du, 0xFFu);                    /* 0x094D92 st.b $303d(a5) */
    push_long(m, r, 0x00094D9Cu);                   /* 0x094D96 jsr $8cb22.l */
    if ((rc = sub_08CB22(m, r)) < 0) return rc;
    push_long(m, r, 0x00094DA2u);                   /* 0x094D9C jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x094DA2 addq.w #$1, -$3f8(a5) */
    r->a[7] += 4u;                                  /* 0x094DA6 rts */
    return 0;
}
