/* ROM 0x095CB0: draw mode/player-count overlay when A5+0x305A < 2 and A5+0x3038 <= 0 via region jump table. */
#include "pb_auto.h"

/* ROM 0x09499C: draw sprite at world coordinates (arg2, arg3) minus camera A5+0x3040/0x3044 via Pb_002A70. */
static int sub_09499C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x09499C link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 8u;                              /* 0x0949A0 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    d0w = (uint16_t)(rd16(m, r->a[6] + 0xCu) - rd16(m, a5 + 0x3040u)); /* 0x0949A4..0x0949A8 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, r->a[6] + 0xEu) - rd16(m, a5 + 0x3044u)); /* 0x0949AC..0x0949B0 */
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, rd16(m, r->a[6] + 0x12u));  /* 0x0949B4 move.w $12(a6), -(a7) */
    push_word(m, r, rd16(m, r->a[6] + 0x14u));  /* 0x0949B8 move.w $14(a6), -(a7) */
    push_word(m, r, d1w);                       /* 0x0949BC move.w d1, -(a7) */
    push_word(m, r, d0w);                       /* 0x0949BE move.w d0, -(a7) */
    push_word(m, r, rd16(m, r->a[6] + 0x10u));  /* 0x0949C0 move.w $10(a6), -(a7) */
    push_long(m, r, rd32(m, r->a[6] + 0x08u));  /* 0x0949C4 move.l $8(a6), -(a7) */
    push_long(m, r, 0x000949CEu);               /* 0x0949C8 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x0949CE lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0949D2 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] = r->a[6];                          /* 0x0949D6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0949D8 rts */
    return 0;
}

/* ROM 0x0949DA: draw string arg0 at world (arg1, arg2) minus camera A5+0x3040/0x3044 with attr arg3 via Pb_08A8A8. */
static int sub_0949DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x0949DA link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 16u;                             /* 0x0949DE movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0w = (uint16_t)(rd16(m, r->a[6] + 0xCu) - rd16(m, a5 + 0x3040u)); /* 0x0949E2..0x0949E6 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, r->a[6] + 0xEu) - rd16(m, a5 + 0x3044u)); /* 0x0949EA..0x0949EE */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x10u)); /* 0x0949F2 move.w $10(a6), d2 */
    r->a[0] = rd32(m, r->a[6] + 0x08u);         /* 0x0949F6 movea.l $8(a6), a0 */
    push_long(m, r, 0x00094A00u);               /* 0x0949FA jsr $8a8a8.l */
    rc = Pb_08A8A8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x094A00 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] = r->a[6];                          /* 0x094A04 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x094A06 rts */
    return 0;
}

/* partial 0x095D76: draw 1P Puzzle mode overlay panel and text. */
static int sub_095D76(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B9u);                   /* 0x095D76 */
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0130u);
    push_word(m, r, 0x0070u);
    push_long(m, r, 0x0001E728u);
    push_long(m, r, 0x00095D94u);               /* 0x095D90 bsr.w $9499c */
    rc = sub_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x095D94 lea.l $e(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095D98 */
    push_word(m, r, 0x0140u);
    push_word(m, r, 0x0088u);
    push_long(m, r, 0x00096209u);
    push_long(m, r, 0x00095DAEu);               /* 0x095DAA bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x095DAE lea.l $a(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095DB2 */
    push_word(m, r, 0x0150u);
    push_word(m, r, 0x0098u);
    push_long(m, r, 0x00096212u);
    push_long(m, r, 0x00095DC8u);               /* 0x095DC4 bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x095DC8 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x095DCC rts */
    return 0;
}

/* partial 0x095DCE: draw 1P vs CPU mode overlay panel and text. */
static int sub_095DCE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x01B9u);                   /* 0x095DCE */
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x0130u);
    push_word(m, r, 0x0070u);
    push_long(m, r, 0x0001E728u);
    push_long(m, r, 0x00095DECu);               /* 0x095DE8 bsr.w $9499c */
    rc = sub_09499C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x095DEC lea.l $e(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095DF0 */
    push_word(m, r, 0x0140u);
    push_word(m, r, 0x0088u);
    push_long(m, r, 0x00096200u);
    push_long(m, r, 0x00095E06u);               /* 0x095E02 bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x095E06 lea.l $a(a7), a7 */

    push_word(m, r, 0x01B8u);                   /* 0x095E0A */
    push_word(m, r, 0x0150u);
    push_word(m, r, 0x0098u);
    push_long(m, r, 0x00096212u);
    push_long(m, r, 0x00095E20u);               /* 0x095E1C bsr.w $949da */
    rc = sub_0949DA(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x095E20 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x095E24 rts */
    return 0;
}

int Pb_095CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x305Au);       /* 0x095CB0 move.w $305a(a5), d0 */
    uint32_t target;
    int rc;

    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 2) {                    /* 0x095CB4..0x095CB8 cmpi.w #$2, d0 ; bge.b $95cd8 */
        r->a[7] += 4u;
        return 0;
    }
    if ((int16_t)rd16(m, a5 + 0x3038u) > 0) {   /* 0x095CBA..0x095CC0 cmpi.w #$0, $3038(a5) ; bgt.b $95cd8 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = 0x00095CDAu;                      /* 0x095CC2 lea.l $95cda(pc), a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {           /* 0x095CC6..0x095CCE cmpi.w #$1, $1ffffe.l ; beq.b $95cd4 */
        /* 0x095CD0 */
        r->a[0] = 0x00095CE2u;                  /* lea.l $95ce2(pc), a0 */
    }
    target = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x095CD4 jsr ([a0, d0.w * 4]) */
    push_long(m, r, 0x00095CD8u);
    if (target == 0x00095D76u) {
        rc = sub_095D76(m, r);
    } else if (target == 0x00095DCEu) {
        rc = sub_095DCE(m, r);
    } else {
        /* 0x095CEA / 0x095D30 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 4u;                              /* 0x095CD8 rts */
    return 0;
}
