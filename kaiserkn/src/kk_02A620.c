/* ROM 0x02A620: debug input toggle/command check using 0x02A5A2 (toggles A2+0x112/0x113 or branches to state-change helpers). */
#include "kk_auto.h"

int Kk_02A620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t d0;
    uint32_t d1;

    r->a[7] = sp - 16u;                                            /* 0x02A620 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    push_long(m, r, 0x0002A628u);                                  /* 0x02A624 jsr $2a5a2(pc) */
    if (Kk_02A5A2(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0002A65Au);                                  /* 0x02A628 pea.l $2a65a(pc) */
    d0 = r->d[0];
    d1 = r->d[1];
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;                        /* 0x02A62C move.w d0,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 ^ 0x0070u) & 0x0070u);/* 0x02A62E..0x02A632 eori.w #$70,d1 ; andi.w #$70,d1 */
    r->d[1] = d1;
    if ((uint16_t)d1 == 0u) {                                      /* 0x02A636 beq.w $2a6a4 */
        return -1;                                                 /* 0x02A6A4 (no capture reaches it yet, not counted) */
    }

    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;                        /* 0x02A63A move.w d0,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 ^ 0x0700u) & 0x0700u);/* 0x02A63C..0x02A640 eori.w #$700,d1 ; andi.w #$700,d1 */
    r->d[1] = d1;
    if ((uint16_t)d1 == 0u) {                                      /* 0x02A644 beq.w $2a6b4 */
        return -1;                                                 /* 0x02A6B4 (no capture reaches it yet, not counted) */
    }

    if ((d0 & (1u << 20)) != 0u) {                                 /* 0x02A648..0x02A64C btst.l #$14,d0 ; bne.w $2a660 */
        wr8(m, a2 + 0x113u, (uint8_t)~rd8(m, a2 + 0x113u));        /* 0x02A660 not.b $113(a2) */
        wr8(m, a2 + 0x112u, (uint8_t)~rd8(m, a2 + 0x112u));        /* 0x02A664 not.b $112(a2) */
    } else if ((d0 & (1u << 23)) != 0u) {                          /* 0x02A650..0x02A654 btst.l #$17,d0 ; bne.w $2a664 */
        wr8(m, a2 + 0x112u, (uint8_t)~rd8(m, a2 + 0x112u));        /* 0x02A664 not.b $112(a2) */
    }

    r->a[7] += 4u;                                                 /* 0x02A658 / 0x02A668 rts -> 0x02A65A */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x02A65A movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x02A65E rts */
    return 0;
}
