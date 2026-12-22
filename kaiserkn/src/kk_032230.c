/* ROM 0x032230: AI handlers 0x032230-0x03227B (bmi 03223A), ending in 0x030FBC, 0x031B64 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_032230(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032230 clr.w $138(a2) */
    push_long(m, r, 0x03223Au);                                        /* 0x032234 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x03223A bmi.w $32248 */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x03223E move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032244 bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] >= 0x78u) {                                  /* 0x032248 cmpi.w #$78, d2; 0x03224C bcs.b $3225c */
        if ((uint16_t)r->d[2] < 0xA0u) goto L_032264;                  /* 0x03224E cmpi.w #$a0, d2; 0x032252 bcs.b $32264 */
        if ((uint16_t)r->d[2] < 0xC0u) goto L_03226C;                  /* 0x032254 cmpi.w #$c0, d2; 0x032258 bcs.b $3226c */
        goto L_032274;                                                 /* 0x03225A bra.b $32274 */
    }
    r->a[0] = 0x03227Cu;                                               /* 0x03225C lea.l $3227c(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x032260 bra.w $31b64 */
L_032264:
    r->a[0] = 0x0322E8u;                                               /* 0x032264 lea.l $322e8(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x032268 bra.w $31b64 */
L_03226C:
    r->a[0] = 0x032408u;                                               /* 0x03226C lea.l $32408(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x032270 bra.w $31b64 */
L_032274:
    r->a[0] = 0x032504u;                                               /* 0x032274 lea.l $32504(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x032278 bra.w $31b64 */
}
