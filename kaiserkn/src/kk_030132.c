/* ROM 0x030132: AI handlers 0x030132-0x030189 (bgt 03015E), ending in 0x02FDDE, 0x03018A, 0x03019A */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_030132(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030166u: goto L_030166;
    case 0x030196u: goto L_030196;
    default: goto L_030132;
    }

L_030132:
    push_long(m, r, 0x030138u);                                        /* 0x030132 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x02FDDEu);           /* 0x030138 beq.w $2fdde */
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03013C movea.l $120(a2), a7 */
    if ((int32_t)r->d[7] < 0) return leave(r, 0x0301CCu);              /* 0x030140 tst.l d7; 0x030142 bmi.w $301cc */
    if ((int16_t)r->d[2] < 0) return leave(r, 0x02FDDEu);              /* 0x030146 tst.w d2; 0x030148 bmi.w $2fdde */
    if ((uint16_t)r->d[2] > 0x54u) return leave(r, 0x02FDDEu);         /* 0x03014C cmpi.w #$54, d2; 0x030150 bhi.w $2fdde */
    push_long(m, r, 0x03015Au);                                        /* 0x030154 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x03015A cmpi.w #$a0, d0; 0x03015E bgt.b $30166 */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x02FDDEu);         /* 0x030160 tst.w d0; 0x030162 bpl.w $2fdde */
    }
L_030166:
    if ((int32_t)r->d[6] < 0) return leave(r, 0x03019Au);              /* 0x030166 tst.l d6; 0x030168 bmi.b $3019a */
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x02FDDEu);      /* 0x03016A btst.b #$1a, d6; 0x03016E bne.w $2fdde */
    if ((uint16_t)r->d[2] > 0x48u) return leave(r, 0x02FDDEu);         /* 0x030172 cmpi.w #$48, d2; 0x030176 bhi.w $2fdde */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03017A move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x03017E btst.b #$0, $c(a2); 0x030184 beq.b $3018a */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x030186 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03018A swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03018C move.w #$9, d0 */
    push_long(m, r, 0x030196u);                                        /* 0x030190 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030196:
    return leave(r, 0x02FDDEu);                                        /* 0x030196 bra.w $2fdde */
}
