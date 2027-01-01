/* ROM 0x0A30B2: init state 0x21 via Pb_0A73C6, reset frame counter 0x41F7DA, tick to 0x41F7DA+1 and draw via 0x0AA012. */
#include "pb_auto.h"

/* partial 0x0AA012: handle 0x41F772 == 0x21 banner ("GOOD / TRY THE NEXT LEVEL.") via Pb_002A70 and Pb_0A9DAA; delegate other modes to Pb_0AA012. */
static int sub_0AA012_21(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    int rc;

    if (rd16(m, 0x0041F772u) != 0x0021u) {
        return Pb_0AA012(m, r);
    }

    save_sp = r->a[7] - 20u;                        /* 0x0AA012 movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    /* 0x0AA016..0x0AA048 cmpi.w #$21, $41f772.l ; beq.w $aa0a0 */
    push_word(m, r, 0x0000u);                       /* 0x0AA0A0 move.w #$0, -(a7) */
    push_word(m, r, 0x0199u);                       /* 0x0AA0A4 move.w #$199, -(a7) */
    push_word(m, r, 0x0028u);                       /* 0x0AA0A8 move.w #$28, -(a7) */
    push_word(m, r, 0x0060u);                       /* 0x0AA0AC move.w #$60, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0AA0B0 move.w #$0, -(a7) */
    push_long(m, r, 0x00023708u);                   /* 0x0AA0B4 move.l #$23708, -(a7) */
    push_long(m, r, 0x000AA0C0u);                   /* 0x0AA0BA jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0AA0C0 lea.l $e(a7), a7 */

    r->a[1] = 0x000AA0ECu;                          /* 0x0AA0C4 lea.l $aa0ec.l, a1 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x0AA0CA move.w #$80, d1 */
    r->d[2] = set_word(r->d[2], 0x0040u);           /* 0x0AA0CE move.w #$40, d2 */
    push_long(m, r, 0x000AA0D6u);                   /* 0x0AA0D2 bsr.w $a9daa */
    if ((rc = Pb_0A9DAA(m, r)) < 0) {
        return rc;
    }

    r->a[1] = 0x000AA0F4u;                          /* 0x0AA0D6 lea.l $aa0f4.l, a1 */
    r->d[1] = set_word(r->d[1], 0x0008u);           /* 0x0AA0DC move.w #$8, d1 */
    r->d[2] = set_word(r->d[2], 0x0070u);           /* 0x0AA0E0 move.w #$70, d2 */
    push_long(m, r, 0x000AA0E8u);                   /* 0x0AA0E4 bsr.w $a9daa */
    if ((rc = Pb_0A9DAA(m, r)) < 0) {
        return rc;
    }

    /* 0x0AA0E8 bra.w $aa00c */
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0AA00C movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 20u + 4u;                   /* 0x0AA010 rts */
    return 0;
}

int Pb_0A30B2(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t cnt;

    push_long(m, r, 0x000A30B8u);                   /* 0x0A30B2 jsr $a73c6.l */
    if ((rc = Pb_0A73C6(m, r)) < 0) {
        return rc;
    }

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A30B8 clr.w $41f7da.l */
    wr16(m, 0x0041F772u, 0x0021u);                  /* 0x0A30BE move.w #$21, $41f772.l */

    cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);    /* 0x0A30C6 addi.w #$1, $41f7da.l */
    wr16(m, 0x0041F7DAu, cnt);

    if (cnt >= 0x012Cu) {                           /* 0x0A30CE..0x0A30D6 cmpi.w #$12c, $41f7da.l ; bcs.b $a30f6 */
        /* 0x0A30D8..0x0A30F0 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A30DCu);               /* 0x0A30D8 bsr.w $a3122 */
        return -1;
    }

    push_long(m, r, 0x000A30FCu);                   /* 0x0A30F6 jsr $aa012.l */
    if ((rc = sub_0AA012_21(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 4u;                                  /* 0x0A30FC rts */
    return 0;
}
