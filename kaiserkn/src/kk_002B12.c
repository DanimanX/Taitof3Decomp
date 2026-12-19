/* ROM 0x002B12: sprite animation tick - rotate D2 nibble, call anim helper if changed */
#include "kk_auto.h"

static void sub_2C92(const f3mem_t *m, f3regs_t *r);

static void sub_2CCE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002CCE: push D1, call 0x2C92, if result==0 set up continuation */
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a7 = r->a[7];

    push_long(m, r, d1);                           /* 0x002CCE move.l d1,-(a7) */
    sub_2C92(m, r);                                /* 0x002CD0 bsr.b $2c92 */

    if (r->d[0] != 0) {                            /* 0x002CD2 bne.b $2cfa */
        r->a[7] = a7;                              /* rts pops pushed D1 */
        return;
    }

    r->a[1] = 0x002DE2u;                           /* 0x002CD4 lea.l $2de2(pc),a1 */
    wr32(m, a0 + 0x06u, d0);                       /* 0x002CD8 move.l d0,$6(a0) */
    wr32(m, a0 + 0x0Au, rd32(m, a7 + 8u));         /* 0x002CDC move.l $8(a7),$a(a0) */
    r->a[7] = a7;                                  /* rts pops pushed D1 */
}

static void sub_2C92(const f3mem_t *m, f3regs_t *r)
{
    /* Stub: callee not disassembled; returns 0 (success) */
    (void)m; (void)r;
    r->d[0] = 0;
}

int Kk_002B12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0, d2, d3, d4, d7;
    int32_t  v16;

    d0 = rd16(m, rd32(m, a2 + 0x10u));             /* 0x002B12 move.w ([$10,a2]),d0 */
    v16 = (int16_t)rd16(m, a2 + 0x14u);            /* 0x002B18 cmp.w $14(a2),d0 */
    if ((int16_t)d0 == (int16_t)v16) {             /* 0x002B1C beq.b $2b10 */
        /* Early exit: clear D0, set D2=0x20C0, D4=0xFFFF */
        r->d[0] = 0;
        r->d[2] = 0x20C0;
        r->d[4] = 0xFFFF;
        r->a[7] += 4u;                             /* rts pops return address */
        return 0;
    }

    wr16(m, a2 + 0x16u, 0u);                       /* 0x002B1E clr.w $16(a2) */
    d0 = rd16(m, a2 + 0x08u);                      /* 0x002B22 move.w $8(a2),d0 */
    wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) + (uint16_t)d0)); /* 0x002B26 */
    d2 = rd16(m, a2 + 0x0Eu);                      /* 0x002B2A move.w $e(a2),d2 */
    d3 = rd8(m, a2 + 0x06u);                       /* 0x002B2E move.b $6(a2),d3 */
    d4 = 3u;                                       /* 0x002B32 moveq #$3,d4 */
    d7 = 0u;                                       /* 0x002B34 moveq #$0,d7 */

    /* 0x002B36..0x002B60: DBRA loop */
    for (;;) {
        d2 = (d2 << 4) | (d2 >> 28);              /* 0x002B36 rol.w #$4,d2 */
        if ((d3 >> (d4 & 31u)) & 1u) {            /* 0x002B38 btst.l d4,d3 */
            uint8_t lo = (uint8_t)(d2 & 0xFu);    /* 0x002B3C-3E move.b d2,d0; andi.b #$f,d0 */
            if ((int8_t)d3 >= 0) {                /* 0x002B42-44 tst.b d3; bmi.b $2b4c */
                lo = (uint8_t)(lo - 1u);          /* 0x002B46 subq.b #$1,d0 */
                if (lo > 0xFu) goto next;         /* 0x002B48 bcs.b $2b60 */
            } else {
                lo = (uint8_t)(lo + 1u);          /* 0x002B4C addq.b #$1,d0 */
                if ((int8_t)lo >= 0x10) goto next;/* 0x002B4E-52 cmpi.b #$10; bcc.b $2b60 */
            }
            lo = (uint8_t)(lo & 0xFu);            /* 0x002B54 andi.b #$f,d0 */
            d2 = (d2 & 0xFFFFFFF0u) | (uint32_t)lo; /* 0x002B58-5C */
            d7 = 0xFFFFFFFFu;                     /* 0x002B5E moveq #$ff,d7 */
        }
    next:
        d4 = d4 - 1u;                             /* 0x002B60 dbra d4,$2b36 */
        if (d4 != 0xFFFFFFFFu) continue;
        break;
    }

    if ((int8_t)d7 >= 0) {                         /* 0x002B64-66 tst.b d7; bpl.w $2bd8 */
        /* No change: set D0=0, D2=0x20C0, D4=0xFFFF, D3=0, D7=0 */
        r->d[0] = 0;
        r->d[2] = 0x20C0;
        r->d[3] = 0;
        r->d[4] = 0xFFFF;
        r->d[7] = 0;
    } else {
        wr16(m, a2 + 0x0Eu, (uint16_t)d2);         /* 0x002B6A move.w d2,$e(a2) */
        wr32(m, a2, 0x002B74u);                    /* 0x002B6E move.l #$2b74,(a2) */

        d0 = 0xDFu;                                /* 0x002B74-76 moveq #$0,d0; move.w #$df,d0 */
        r->d[0] = d0;
        r->d[1] = d2;                              /* 0x002B7A move.w d2,d1 */
        r->a[1] = rd32(m, a2 + 0x0Au);             /* 0x002B7C movea.l $a(a2),a1 */
        sub_2CCE(m, r);                            /* 0x002B80 jsr $2cce.w */

        if (r->d[0] == 0) {                        /* 0x002B84 beq.b $2b94 */
            r->a[0] = rd32(m, a2 + 0x10u);         /* 0x002B94 move.l a0,$10(a2) */
            wr16(m, a2 + 0x14u, (uint16_t)rd16(m, r->a[0])); /* 0x002B98 */
            wr32(m, a2, 0x002BA4u);                /* 0x002B9C move.l #$2ba4,(a2) */
        } else {
            v16 = (int16_t)rd16(m, a2 + 0x16u);    /* 0x002B86 tst.w $16(a2) */
            if (v16 > 0)                           /* 0x002B8A ble.b $2b92 */
                wr16(m, a2 + 0x16u, (uint16_t)(v16 - 0x10)); /* 0x002B8C */
        }
    }

    r->a[7] += 4u;                                 /* rts pops return address */
    return 0;
}
