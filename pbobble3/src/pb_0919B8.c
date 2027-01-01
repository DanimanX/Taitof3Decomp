/* ROM 0x0919B8: stage/round background tilemap init coroutine step: select layout D4.w/slot 0 (or D7.w/slot 3 if A5+0x305A != 0), call Pb_08CDAA, set D5.w to 0x3B5 (or 0x275), save D4-D7 to (A4), and advance (A6) to 0x000919F6. */
#include "pb_auto.h"

int Pb_0919B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d4, d5, d6, d7;
    uint32_t save_sp;
    int rc;

    d4 = rd32(m, a4 + 0u);                          /* 0x0919B8 movem.l (a4), d4-d7 */
    d5 = rd32(m, a4 + 4u);
    d6 = rd32(m, a4 + 8u);
    d7 = rd32(m, a4 + 12u);

    d0 = set_word(r->d[0], (uint16_t)d4);           /* 0x0919BC move.w d4, d0 */
    d1 = set_word(r->d[1], 0u);                     /* 0x0919BE move.w #$0, d1 */
    if (rd16(m, a5 + 0x305Au) != 0u) {              /* 0x0919C2 tst.w $305a(a5) ; 0x0919C6 beq.b $919ce */
        d0 = set_word(d0, (uint16_t)d7);            /* 0x0919C8 move.w d7, d0 */
        d1 = set_word(d1, 3u);                      /* 0x0919CA move.w #$3, d1 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;

    save_sp = r->a[7] - 16u;                        /* 0x0919CE movem.l d4-d7, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, d4);
    wr32(m, save_sp + 4u, d5);
    wr32(m, save_sp + 8u, d6);
    wr32(m, save_sp + 12u, d7);
    push_long(m, r, 0x000919D8u);                   /* 0x0919D2 jsr $8cdaa.l */
    if ((rc = Pb_08CDAA(m, r)) < 0) return rc;
    d4 = rd32(m, save_sp + 0u);                     /* 0x0919D8 movem.l (a7)+, d4-d7 */
    d5 = rd32(m, save_sp + 4u);
    d6 = rd32(m, save_sp + 8u);
    d7 = rd32(m, save_sp + 12u);
    r->a[7] = save_sp + 16u;

    d5 = set_word(d5, 0x03B5u);                     /* 0x0919DC move.w #$3b5, d5 */
    if (rd16(m, a5 + 0x305Au) != 0u) {              /* 0x0919E0 tst.w $305a(a5) ; 0x0919E4 beq.b $919ea */
        d5 = set_word(d5, 0x0275u);                 /* 0x0919E6 move.w #$275, d5 */
    }
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;

    wr32(m, a4 + 0u, d4);                           /* 0x0919EA movem.l d4-d7, (a4) */
    wr32(m, a4 + 4u, d5);
    wr32(m, a4 + 8u, d6);
    wr32(m, a4 + 12u, d7);
    wr32(m, r->a[6], 0x000919F6u);                  /* 0x0919EE move.l #$919f6, (a6) */
    r->a[7] += 4u;                                  /* 0x0919F4 rts */
    return 0;
}
