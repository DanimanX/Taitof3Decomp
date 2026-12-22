/* ROM 0x04395E: unpack title/HUD RLE tilemap block(s) via Kk_003FBE (and Kk_003F94 when ROM 0x1FFFFE == 2). */
#include "kk_auto.h"

static int run(const f3mem_t *m, f3regs_t *r)
{

    if (r->pc == 0x00043982u) goto L_043982;
    if (rd16(m, 0x001FFFFEu) == 2u) {                             /* 0x04395E..0x043966 cmpi.w #$2, $1ffffe.l ; beq.b $43982 */
L_043982:
        push_word(m, r, 0xC422u);                                  /* 0x043982 move.w #$c422, -(a7) */
        push_long(m, r, 0x006127A8u);                              /* 0x043986 pea.l $6127a8.l */
        push_long(m, r, 0x0010685Eu);                              /* 0x04398C pea.l $10685e.l */
        push_long(m, r, 0x00043996u);                              /* 0x043992 jsr $3f94.w */
        if (Kk_003F94(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                                            /* 0x043996 lea.l $a(a7), a7 */

        push_word(m, r, 0xC422u);                                  /* 0x04399A move.w #$c422, -(a7) */
        push_long(m, r, 0x006127D0u);                              /* 0x04399E pea.l $6127d0.l */
        push_long(m, r, 0x0010685Eu);                              /* 0x0439A4 pea.l $10685e.l */
        push_long(m, r, 0x000439AEu);                              /* 0x0439AA jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
        r->a[7] += 10u;                                            /* 0x0439AE lea.l $a(a7), a7 */

        push_word(m, r, 0xC424u);                                  /* 0x0439B2 move.w #$c424, -(a7) */
        push_long(m, r, 0x006117C0u);                              /* 0x0439B6 pea.l $6117c0.l */
        push_long(m, r, 0x0010686Au);                              /* 0x0439BC pea.l $10686a.l */
        push_long(m, r, 0x000439C6u);                              /* 0x0439C2 jsr $3fbe.w */
        if (Kk_003FBE(m, r) < 0) {
            return -1;
        }
        r->a[7] += 14u;                                            /* 0x0439C6..0x0439CA lea.l $a(a7), a7 ; rts */
        return 0;
    }

    push_word(m, r, 0xC474u);                                      /* 0x043968 move.w #$c474, -(a7) */
    push_long(m, r, 0x00612750u);                                  /* 0x04396C pea.l $612750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x043972 pea.l $10a472.l */
    push_long(m, r, 0x0004397Cu);                                  /* 0x043978 jsr $3fbe.w */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                                /* 0x04397C..0x043980 lea.l $a(a7), a7 ; rts */
    return 0;
}

/* Region 2 only; the ROM region word 0x1FFFFE is 3, so the game never gets there: 0x043982 is entered directly, and pc is then where the rts returned to. */
int Kk_04395E(const f3mem_t *m, f3regs_t *r)
{
    const int direct = r->pc == 0x00043982u;
    const int rc = run(m, r);

    if (direct && rc == 0) r->pc = rd32(m, r->a[7] - 4u);
    return rc;
}
