/* ROM 0x003F06: pop one object slot off the free ring that A5-0x60D2 points
 * into (0x401F50..0x401F90). The slot's long is the object block, which is
 * zeroed by 0x3F26 (0x80 words), the ring cursor advances by 4 and the
 * pointer is returned in D0/A4. When the cursor has run past 0x401F90 the
 * routine returns 0 and A4 is left alone.
 *
 *   003F06  movea.l -$60d2(a5),a0
 *   003F0A  cmpa.l #$401f90,a0 ; bcc.b 003F22
 *   003F12  movea.l (a0),a4 ; move.l a4,d0 ; clr.l (a0)+
 *   003F18  move.l a0,-$60d2(a5) ; bsr.w 003F26
 *   003F22  moveq #$0,d0 ; 003F24 rts
 *
 *   003F26  a0 = a4 ; d2 = 0x7F ; d1 = 0 ; do move.w d1,(a0)+ while dbra d2 */
#include "ea_auto.h"

/* 0x003F26: clear 0x80 words from A4, leaving A0 = A4+0x100 and D2 = 0xFFFF. */
static void S_3F26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[4];                       /* 0x003F26 movea.l a4,a0 */
    uint16_t d2 = 0x007Fu;                       /* 0x003F28 move.w #$7f,d2 */

    r->d[1] = 0u;                                /* 0x003F2C moveq #$0,d1 */
    r->d[2] = set_word(r->d[2], d2);
    for (;;) {
        wr16(m, a0, (uint16_t)r->d[1]);          /* 0x003F2E move.w d1,(a0)+ */
        a0 += 2u;
        if ((uint16_t)(d2 - 1u) == 0xFFFFu)      /* 0x003F30 dbra d2 */
            break;
        d2 = (uint16_t)(d2 - 1u);
    }
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->a[7] = sp + 4u;                           /* 0x003F34 rts */
}

int Ea_003F06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60D2u);         /* 0x003F06 movea.l -$60d2(a5),a0 */

    if (a0 >= 0x00401F90u) {                     /* 0x003F0A cmpa.l/bcc */
        r->d[0] = 0u;                            /* 0x003F22 moveq #$0,d0 */
        r->a[7] += 4u;                           /* 0x003F24 rts */
        return 0;
    }

    r->a[4] = rd32(m, a0);                       /* 0x003F12 movea.l (a0),a4 */
    r->d[0] = r->a[4];                           /* 0x003F14 move.l a4,d0 */
    a0 += 4u;                                    /* 0x003F16 clr.l (a0)+ */
    wr32(m, a0 - 4u, 0u);
    r->a[0] = a0;
    wr32(m, a5 - 0x60D2u, a0);                   /* 0x003F18 move.l a0,-$60d2(a5) */

    push_long(m, r, 0x00003F20u);                /* 0x003F1C bsr.w $3f26 */
    S_3F26(m, r);

    r->a[7] += 4u;                               /* 0x003F24 rts */
    return 0;
}
